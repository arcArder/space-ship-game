#pragma once

#include <cstddef>
#include <vector>
#include "raylib.h"

struct Player;

enum class EnemyKind {
    Asteroid,
    Ship
};

struct Enemy {
    Vector2 pos{0.0f, 0.0f};
    Vector2 vel{0.0f, 130.0f};
    float radius = 20.0f;
    float rotation = 0.0f;
    float phase = 0.0f;
    float hitFlashTimer = 0.0f;
    int hp = 1;
    int scoreValue = 100;
    bool active = true;
    EnemyKind kind = EnemyKind::Asteroid;

    Rectangle GetBounds() const;
};

class EnemyManager {
public:
    static constexpr int SCREEN_WIDTH = 800;
    static constexpr int SCREEN_HEIGHT = 600;

    EnemyManager();
    ~EnemyManager() = default;

    void Update(float dt, float difficulty);
    void Draw() const;

    bool CheckPlayerHit(Rectangle playerBounds);
    int CheckProjectileHits(
        const std::vector<Rectangle>& projectileBounds,
        std::vector<bool>& projectileConsumed,
        int damage = 1
    );
    int CheckCollisions(Player& player);

    int DamageEnemy(std::size_t index, int damage);
    void Reset();

    const std::vector<Enemy>& GetEnemies() const { return enemies_; }
    int ActiveCount() const;

private:
    void SpawnEnemy();
    void CleanupInactive();

    std::vector<Enemy> enemies_;
    float spawnTimer_ = 0.0f;
    float waveElapsed_ = 0.0f;
};
