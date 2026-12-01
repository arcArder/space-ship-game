#include "Game.h"
#include "raylib.h"
#include <algorithm>

Game::Game() : state_(GameState::Menu), score_(0), playTime_(0.0f) {}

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
    score_ = 0;
    playTime_ = 0.0f;
    state_ = GameState::Playing;
}

void Game::Update(float dt) {
    background_.Update(dt);
    switch (state_) {
    case GameState::Menu:
        if (IsKeyPressed(KEY_ENTER)) StartNewGame();
        break;
    case GameState::Playing:
        playTime_ += dt;
        player_.Update(dt);
        // Сложность растёт со временем: каждые 30 секунд +1
        enemies_.Update(dt, 1.0f + playTime_ / 30.0f);
        score_ += enemies_.CheckCollisions(player_);
        if (player_.lives <= 0) state_ = GameState::GameOver;
        break;
    case GameState::GameOver:
        if (IsKeyPressed(KEY_ENTER)) StartNewGame();
        break;
    }
}

void Game::Draw() const {
    background_.Draw();
    switch (state_) {
    case GameState::Menu:
        DrawText("SPACE SHIP GAME", 200, 220, 40, RAYWHITE);
        DrawText("Press Enter to start", 270, 300, 24, GRAY);
        break;
    case GameState::Playing:
        player_.Draw();
        enemies_.Draw();
        DrawText(TextFormat("Score: %d", score_), 10, 10, 20, RAYWHITE);
        DrawText(TextFormat("Lives: %d", player_.lives), 10, 35, 20, RAYWHITE);
        DrawText(TextFormat("Energy: %d", static_cast<int>(player_.energy)), 10, 60, 20, RAYWHITE);
        break;
    case GameState::GameOver:
        DrawText("GAME OVER", 270, 220, 40, RED);
        DrawText(TextFormat("Score: %d", score_), 320, 280, 24, RAYWHITE);
        DrawText("Press Enter to restart", 255, 330, 20, GRAY);
        break;
    }
}