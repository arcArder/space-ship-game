#pragma once
#include "Player.h"
#include "Enemy.h"
#include "Starfield.h"

// Состояния игры: меню, игровой процесс, конец игры
enum class GameState { Menu, Playing, GameOver };

class Game {
public:
    Game();
    // Главный цикл. Окно должно быть создано (InitWindow) до создания Game.
    void Run();

private:
    void Update(float dt);
    void Draw() const;
    void StartNewGame();

    GameState state_;
    Player player_;
    EnemyManager enemies_;
    Starfield background_;
    int score_;
    float playTime_;
};