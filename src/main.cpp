#include "raylib.h"
#include "Game.h"

int main() {
    const int kScreenWidth = 800;
    const int kScreenHeight = 600;

    // Окно фиксированного размера: его нельзя растянуть, поэтому вёрстка не сломается
    InitWindow(kScreenWidth, kScreenHeight, "Space Ship Game");
    SetTargetFPS(60);

    {
        // Game создаётся уже после окна, чтобы Player и враги могли загружать картинки.
        // Фигурные скобки нужны, чтобы Game удалился до закрытия окна.
        Game game;
        game.Run();
    }

    CloseWindow();
    return 0;
}