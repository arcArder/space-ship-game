#include "Enemy.h"
#include "Player.h"
#include <algorithm>
#include <cmath>

namespace {
Vector2 RotateOffset(Vector2 offset, float angleDeg) {
    const float rad = angleDeg * (3.14159265f / 180.0f);
    const float c = std::cos(rad);
    const float s = std::sin(rad);
    return Vector2{
        offset.x * c - offset.y * s,
        offset.x * s + offset.y * c
    };

}
    // Заливка треугольника с любым порядком вершин (raylib рисует только при обходе против часовой)
void FillTriangle(Vector2 a, Vector2 b, Vector2 c, Color color) {
    const float cross = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    if (cross > 0.0f) {
        DrawTriangle(a, c, b, color);
    } else {
        DrawTriangle(a, b, c, color);
    }
}

// Вражеский корабль: нос смотрит вниз, пламя двигателя сверху
void DrawEnemyShip(const Enemy& enemy, bool flashing) {
    const float r = enemy.radius;

    // Точка корабля в долях радиуса (ось Y вниз) с учётом наклона
    auto P = [&](float x, float y) {
        const Vector2 o = RotateOffset({ x * r, y * r }, enemy.rotation);
        return Vector2{ enemy.pos.x + o.x, enemy.pos.y + o.y };
    };

    const Color hull = flashing ? WHITE : Color{ 170, 30, 40, 255 };
    const Color wing = flashing ? ORANGE : Color{ 110, 20, 30, 255 };
    const Color edge = flashing ? ORANGE : RED;

    // Пламя двигателя (мерцает)
    const float flicker = 0.25f * std::sin(static_cast<float>(GetTime()) * 30.0f + enemy.phase);
    FillTriangle(P(-0.22f, -0.55f), P(0.22f, -0.55f), P(0.0f, -1.0f - flicker), ORANGE);
    FillTriangle(P(-0.1f, -0.55f), P(0.1f, -0.55f), P(0.0f, -0.8f - flicker), YELLOW);

    // Крылья
    FillTriangle(P(-0.25f, 0.25f), P(-1.0f, -0.75f), P(-0.3f, -0.6f), wing);
    FillTriangle(P(0.25f, 0.25f), P(1.0f, -0.75f), P(0.3f, -0.6f), wing);

    // Корпус и контуры
    FillTriangle(P(0.0f, 1.0f), P(-0.38f, -0.6f), P(0.38f, -0.6f), hull);
    DrawLineV(P(0.0f, 1.0f), P(-0.38f, -0.6f), edge);
    DrawLineV(P(0.0f, 1.0f), P(0.38f, -0.6f), edge);
    DrawLineV(P(-0.38f, -0.6f), P(0.38f, -0.6f), edge);
    DrawLineV(P(-0.25f, 0.25f), P(-1.0f, -0.75f), edge);
    DrawLineV(P(0.25f, 0.25f), P(1.0f, -0.75f), edge);

    // Пушки на концах крыльев
    DrawCircleV(P(-0.95f, -0.7f), r * 0.1f, ORANGE);
    DrawCircleV(P(0.95f, -0.7f), r * 0.1f, ORANGE);

    // Кабина
    DrawCircleV(P(0.0f, 0.15f), r * 0.2f, flashing ? WHITE : SKYBLUE);
}
    void DrawAsteroid(const Enemy& enemy, bool flashing) {
    const int kPoints = 9;
    Vector2 pts[kPoints];
    for (int i = 0; i < kPoints; ++i) {
        const float angle = enemy.rotation + static_cast<float>(i) * (360.0f / kPoints);
        const float rad = angle * (3.14159265f / 180.0f);
        // Неровный контур: радиус каждой вершины немного отличается
        const float r = enemy.radius * (0.82f + 0.18f * std::sin(enemy.phase * static_cast<float>(i + 2) + static_cast<float>(i) * 1.7f));
        pts[i] = { enemy.pos.x + std::cos(rad) * r, enemy.pos.y + std::sin(rad) * r };
    }

    const Color fill = flashing ? WHITE : Color{110, 100, 90, 255};
    const Color edge = flashing ? ORANGE : Color{190, 175, 160, 255};

    for (int i = 0; i < kPoints; ++i) {
        DrawTriangle(enemy.pos, pts[(i + 1) % kPoints], pts[i], fill);
    }
    for (int i = 0; i < kPoints; ++i) {
        DrawLineV(pts[i], pts[(i + 1) % kPoints], edge);
    }

    // Кратеры
    const Vector2 c1 = RotateOffset({enemy.radius * 0.3f, -enemy.radius * 0.2f}, enemy.rotation);
    DrawCircleV({enemy.pos.x + c1.x, enemy.pos.y + c1.y}, enemy.radius * 0.2f, Color{80, 72, 65, 255});
    const Vector2 c2 = RotateOffset({-enemy.radius * 0.35f, enemy.radius * 0.25f}, enemy.rotation);
    DrawCircleV({enemy.pos.x + c2.x, enemy.pos.y + c2.y}, enemy.radius * 0.14f, Color{80, 72, 65, 255});
}
} // namespace

Rectangle Enemy::GetBounds() const {
    return Rectangle{
        pos.x - radius,
        pos.y - radius,
        radius * 2.0f,
        radius * 2.0f
    };
}

EnemyManager::EnemyManager() {
    Reset();
}

void EnemyManager::Reset() {
    enemies_.clear();
    spawnTimer_ = 0.5f;
    waveElapsed_ = 0.0f;
}

int EnemyManager::ActiveCount() const {
    int count = 0;
    for (const Enemy& enemy : enemies_) {
        if (enemy.active) {
            ++count;
        }
    }
    return count;
}

void EnemyManager::CleanupInactive() {
    enemies_.erase(
        std::remove_if(enemies_.begin(), enemies_.end(), [](const Enemy& e) {
            return !e.active;
        }),
        enemies_.end()
    );
}

void EnemyManager::SpawnEnemy() {
    Enemy enemy;
    enemy.kind = (GetRandomValue(0, 1) == 0) ? EnemyKind::Asteroid : EnemyKind::Ship;
    enemy.radius = (enemy.kind == EnemyKind::Asteroid) ? 22.0f : 18.0f;

    const int minX = static_cast<int>(enemy.radius) + 8;
    const int maxX = SCREEN_WIDTH - static_cast<int>(enemy.radius) - 8;
    const float spawnX = static_cast<float>(GetRandomValue(minX, std::max(minX, maxX)));

    enemy.pos = {spawnX, -enemy.radius};
    enemy.phase = static_cast<float>(GetRandomValue(0, 628)) * 0.01f;
    enemy.rotation = 0.0f;
    enemy.hitFlashTimer = 0.0f;
    enemy.hp = (enemy.kind == EnemyKind::Asteroid) ? 2 : 1;
    enemy.vel = {
        (enemy.kind == EnemyKind::Ship) ? 75.0f : 0.0f,
        (enemy.kind == EnemyKind::Asteroid) ? 130.0f : 165.0f
    };
    enemy.scoreValue = (enemy.kind == EnemyKind::Asteroid) ? 100 : 150;
    enemy.active = true;

    enemies_.push_back(enemy);
}

int EnemyManager::DamageEnemy(std::size_t index, int damage) {
    if (index >= enemies_.size() || damage <= 0) {
        return 0;
    }

    Enemy& enemy = enemies_[index];
    if (!enemy.active) {
        return 0;
    }

    enemy.hp -= damage;
    enemy.hitFlashTimer = 0.12f;

    if (enemy.hp <= 0) {
        enemy.active = false;
        return enemy.scoreValue;
    }

    return 0;
}

void EnemyManager::Update(float dt, float difficulty) {
    if (dt <= 0.0f) {
        return;
    }

    const float safeDt = std::min(dt, 0.05f);
    const float safeDiff = std::max(0.1f, difficulty);
    waveElapsed_ += safeDt;

    spawnTimer_ -= safeDt * safeDiff;
    if (spawnTimer_ <= 0.0f) {
        SpawnEnemy();
        spawnTimer_ = std::max(0.25f, 1.0f / safeDiff);
    }

    for (Enemy& enemy : enemies_) {
        if (!enemy.active) {
            continue;
        }

        if (enemy.hitFlashTimer > 0.0f) {
            enemy.hitFlashTimer = std::max(0.0f, enemy.hitFlashTimer - safeDt);
        }

        enemy.pos.y += enemy.vel.y * safeDiff * safeDt;

        if (enemy.kind == EnemyKind::Asteroid) {
            enemy.rotation += 45.0f * safeDt;
        } else {
            const float waveVelX = std::cos(waveElapsed_ * 3.0f + enemy.phase) * enemy.vel.x;
            enemy.pos.x += waveVelX * safeDt;
            enemy.rotation = std::clamp(waveVelX * 0.15f, -20.0f, 20.0f);
        }

        enemy.pos.x = std::clamp(
            enemy.pos.x,
            enemy.radius,
            static_cast<float>(SCREEN_WIDTH) - enemy.radius
        );

        if (enemy.pos.y - enemy.radius > static_cast<float>(SCREEN_HEIGHT)) {
            enemy.active = false;
        }
    }

    CleanupInactive();
}

void EnemyManager::Draw() const {
    for (const Enemy& enemy : enemies_) {
        if (!enemy.active) {
            continue;
        }

        const bool isFlashing = enemy.hitFlashTimer > 0.0f;

        if (enemy.kind == EnemyKind::Asteroid) {
            DrawAsteroid(enemy, isFlashing);
        } else {
            DrawEnemyShip(enemy, isFlashing);
        }
        }
    }


bool EnemyManager::CheckPlayerHit(Rectangle playerBounds) {
    bool hit = false;

    for (Enemy& enemy : enemies_) {
        if (!enemy.active) {
            continue;
        }

        if (CheckCollisionRecs(enemy.GetBounds(), playerBounds)) {
            enemy.active = false;
            hit = true;
            break;
        }
    }

    if (hit) {
        CleanupInactive();
    }

    return hit;
}

int EnemyManager::CheckProjectileHits(
    const std::vector<Rectangle>& projectileBounds,
    std::vector<bool>& projectileConsumed,
    int damage
) {
    int earnedScore = 0;
    const std::size_t count = std::min(projectileBounds.size(), projectileConsumed.size());

    for (std::size_t p = 0; p < count; ++p) {
        if (projectileConsumed[p]) {
            continue;
        }

        for (std::size_t e = 0; e < enemies_.size(); ++e) {
            if (!enemies_[e].active) {
                continue;
            }

            if (CheckCollisionRecs(projectileBounds[p], enemies_[e].GetBounds())) {
                projectileConsumed[p] = true;
                earnedScore += DamageEnemy(e, damage);
                break;
            }
        }
    }

    CleanupInactive();
    return earnedScore;
}

int EnemyManager::CheckCollisions(Player& player) {
    std::vector<Bullet>& bullets = player.GetBullets();

    std::vector<Rectangle> bounds;
    std::vector<bool> consumed;
    bounds.reserve(bullets.size());
    consumed.reserve(bullets.size());
    for (const Bullet& bullet : bullets) {
        bounds.push_back(bullet.GetBounds());
        consumed.push_back(!bullet.active);  // неактивные пули пропускаем
    }

    // Пули против врагов: возвращает очки за сбитых
    const int score = CheckProjectileHits(bounds, consumed, 1);
    for (std::size_t i = 0; i < bullets.size(); ++i) {
        if (consumed[i]) {
            bullets[i].active = false;
        }
    }

    // Столкновение врага с кораблём: минус жизнь
    if (CheckPlayerHit(player.GetBounds())) {
        player.lives -= 1;
    }

    return score;
}
