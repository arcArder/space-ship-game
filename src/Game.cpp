#include "Game.h"
#include "raylib.h"
#include <algorithm>
#include <vector>

Game::Game()
    : state_(GameState::Menu), score_(0), playTime_(0.0f), lastBulletY_(-1000.0f) {}

void Game::Run() {
    while (!WindowShouldClose()) {  // выход по Esc или кнопке закрытия окна
        // Ограничиваем dt, чтобы игра не "прыгала" после сворачивания окна
        float dt = std::min(GetFrameTime(), 0.05f);
        Update(dt);

        BeginDrawing();
        ClearBackground(BLACK);
        Draw();
        EndDrawing();
    }
}

void Game::StartNewGame() {
    player_.Reset();
    enemies_.Reset();
    energy_.Reset();
    score_ = 0;
    playTime_ = 0.0f;
    lastBulletY_ = -1000.0f;
    state_ = GameState::Playing;
}

// Тройной залп: к каждой новой пуле добавляем две боковые
void Game::HandleTripleShot() {
    std::vector<Bullet>& bullets = player_.GetBullets();
    if (bullets.empty()) {
        lastBulletY_ = -1000.0f;
        return;
    }

    // Новая пуля добавляется в конец списка и стоит ниже предыдущей
    const Bullet newest = bullets.back();
    const bool isNew = newest.active && newest.pos.y > lastBulletY_;

    if (isNew && energy_.TripleShot()) {
        Bullet left = newest;
        left.pos.x -= 10.0f;
        left.vel.x = -170.0f;
        Bullet right = newest;
        right.pos.x += 10.0f;
        right.vel.x = 170.0f;
        bullets.push_back(left);
        bullets.push_back(right);
    }

    lastBulletY_ = bullets.back().pos.y;
}

void Game::Update(float dt) {
    background_.Update(dt);

    switch (state_) {
    case GameState::Menu:
        if (IsKeyPressed(KEY_ENTER)) StartNewGame();
        break;
    case GameState::Playing: {
        playTime_ += dt;
        energy_.Update(dt);
        // Двигатели ускоряют корабль, его стрельбу и пули
        player_.Update(dt * energy_.EngineFactor());
        HandleTripleShot();
        // Сложность растёт со временем, но не больше чем в 3 раза
        enemies_.Update(dt, std::min(1.0f + playTime_ / 30.0f, 3.0f));

        const int livesBefore = player_.lives;
        score_ += enemies_.CheckCollisions(player_);
        if (player_.lives < livesBefore && energy_.TryAbsorbHit()) {
            player_.lives = livesBefore;  // щит поглотил удар
        }
        if (player_.lives <= 0) state_ = GameState::GameOver;
        break;
    }
    case GameState::GameOver:
        if (IsKeyPressed(KEY_ENTER)) StartNewGame();
        break;
    }
}

void Game::DrawEnergyPanel() const {
    const char* names[3] = { "1 ENGINES", "2 WEAPONS", "3 SHIELD" };
    const EnergySystemId ids[3] = { EnergySystemId::Engines, EnergySystemId::Weapons, EnergySystemId::Shield };
    const Color colors[3] = { SKYBLUE, ORANGE, GREEN };

    for (int i = 0; i < 3; ++i) {
        const int y = 70 + i * 24;
        const bool focused = (energy_.Focus() == ids[i]);
        const int barWidth = static_cast<int>(energy_.Share(ids[i]) / 0.6f * 100.0f);

        DrawText(names[i], 10, y, 16, focused ? RAYWHITE : GRAY);
        DrawRectangle(110, y + 2, 100, 12, Color{ 40, 40, 40, 255 });
        DrawRectangle(110, y + 2, barWidth, 12, colors[i]);
        DrawRectangleLines(110, y + 2, 100, 12, focused ? RAYWHITE : GRAY);
    }
    DrawText(TextFormat("Shield charge: %d%%", static_cast<int>(energy_.ShieldCharge() * 100.0f)),
             10, 70 + 3 * 24, 16, GREEN);
}

void Game::Draw() const {
    background_.Draw();

    switch (state_) {
    case GameState::Menu:
        DrawText("SPACE SHIP GAME", 200, 190, 40, RAYWHITE);
        DrawText("Press Enter to start", 270, 260, 24, GRAY);
        DrawText("Keys 1 / 2 / 3 distribute ship energy:", 200, 340, 20, RAYWHITE);
        DrawText("1 - Engines: faster ship and fire rate", 200, 372, 18, SKYBLUE);
        DrawText("2 - Weapons: triple shot", 200, 398, 18, ORANGE);
        DrawText("3 - Shield: absorbs one hit", 200, 424, 18, GREEN);
        break;
    case GameState::Playing:
        player_.Draw();
        enemies_.Draw();
        if (energy_.ShieldReady()) {
            const Rectangle b = player_.GetBounds();
            DrawCircleLines(static_cast<int>(b.x + b.width / 2.0f),
                            static_cast<int>(b.y + b.height / 2.0f), 32, GREEN);
        }
        DrawText(TextFormat("Score: %d", score_), 10, 10, 20, RAYWHITE);
        DrawText(TextFormat("Lives: %d", player_.lives), 10, 35, 20, RAYWHITE);
        DrawEnergyPanel();
        break;
    case GameState::GameOver:
        DrawText("GAME OVER", 270, 220, 40, RED);
        DrawText(TextFormat("Score: %d", score_), 320, 280, 24, RAYWHITE);
        DrawText("Press Enter to restart", 255, 330, 20, GRAY);
        break;
    }
}