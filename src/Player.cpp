
#include "Player.h"

#include <algorithm>

namespace {
    constexpr float kScreenWidth = 800.0f;
    constexpr float kScreenHeight = 600.0f;

    constexpr float kPlayerWidth = 40.0f;
    constexpr float kPlayerHeight = 30.0f;
    constexpr float kPlayerSpeed = 300.0f;

    constexpr float kBulletSpeed = 500.0f;
    constexpr float kBulletWidth = 6.0f;
    constexpr float kBulletHeight = 12.0f;

    constexpr float kShootDelay = 0.25f;
}

Player::Player()
    : pos_{ kScreenWidth / 2.0f, kScreenHeight - 60.0f },
    lives(3),
    energy(100.0f),
    shoot_cooldown(0.0f) {
}

void Player::Update(float dt) {
    Vector2 movement = { 0.0f, 0.0f };

    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
        movement.x += 1.0f;
    }

    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
        movement.x -= 1.0f;
    }

    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) {
        movement.y -= 1.0f;
    }

    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) {
        movement.y += 1.0f;
    }

    if (movement.x != 0.0f || movement.y != 0.0f) {
        movement = Vector2Normalize(movement);
    }

    pos_.x += movement.x * kPlayerSpeed * dt;
    pos_.y += movement.y * kPlayerSpeed * dt;

    Rectangle bounds = GetBounds();

    if (bounds.x < 0.0f) {
        pos_.x = kPlayerWidth / 2.0f;
    }

    if (bounds.x + bounds.width > kScreenWidth) {
        pos_.x = kScreenWidth - kPlayerWidth / 2.0f;
    }

    if (bounds.y < 0.0f) {
        pos_.y = kPlayerHeight / 2.0f;
    }

    if (bounds.y + bounds.height > kScreenHeight) {
        pos_.y = kScreenHeight - kPlayerHeight / 2.0f;
    }

    if (shoot_cooldown > 0.0f) {
        shoot_cooldown -= dt;
    }

    if (IsKeyDown(KEY_SPACE) && shoot_cooldown <= 0.0f) {
        Bullet bullet;

        bullet.pos = {
            pos_.x,
            pos_.y - kPlayerHeight / 2.0f
        };

        bullet.vel = { 0.0f, -kBulletSpeed };
        bullet.active = true;

        bullets.push_back(bullet);
        shoot_cooldown = kShootDelay;
    }

    for (Bullet& bullet : bullets) {
        if (!bullet.active) {
            continue;
        }

        bullet.pos.x += bullet.vel.x * dt;
        bullet.pos.y += bullet.vel.y * dt;

        if (bullet.pos.y + kBulletHeight < 0.0f) {
            bullet.active = false;
        }
    }

    bullets.erase(
        std::remove_if(
            bullets.begin(),
            bullets.end(),
            [](const Bullet& bullet) {
                return !bullet.active;
            }
        ),
        bullets.end()
    );
}

void Player::Draw() const {
    Vector2 top = {
        pos_.x,
        pos_.y - kPlayerHeight / 2.0f
    };

    Vector2 left = {
        pos_.x - kPlayerWidth / 2.0f,
        pos_.y + kPlayerHeight / 2.0f
    };

    Vector2 right = {
        pos_.x + kPlayerWidth / 2.0f,
        pos_.y + kPlayerHeight / 2.0f
    };

    DrawTriangle(top, left, right, SKYBLUE);

    for (const Bullet& bullet : bullets) {
        DrawRectangle(
            static_cast<int>(bullet.pos.x - kBulletWidth / 2.0f),
            static_cast<int>(bullet.pos.y - kBulletHeight / 2.0f),
            static_cast<int>(kBulletWidth),
            static_cast<int>(kBulletHeight),
            YELLOW
        );
    }
}

Rectangle Player::GetBounds() const {
    return {
        pos_.x - kPlayerWidth / 2.0f,
        pos_.y - kPlayerHeight / 2.0f,
        kPlayerWidth,
        kPlayerHeight
    };
}

std::vector<Bullet>& Player::GetBullets() {
    return bullets;
}

void Player::Reset() {
    pos_ = {
        kScreenWidth / 2.0f,
        kScreenHeight - 60.0f
    };

    lives = 3;
    energy = 100.0f;
    shoot_cooldown = 0.0f;
    bullets.clear();
}

Rectangle Bullet::GetBounds() const {
    return {
        pos.x - kBulletWidth / 2.0f,
        pos.y - kBulletHeight / 2.0f,
        kBulletWidth,
        kBulletHeight
    };
}
