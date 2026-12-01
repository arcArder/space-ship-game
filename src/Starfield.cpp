#include "Starfield.h"
#include "raylib.h"

Starfield::Starfield() {
    const int kStarCount = 90;
    for (int i = 0; i < kStarCount; ++i) {
        int layer = i % 3;  // 0 - дальний слой, 2 - ближний
        Star s;
        s.x = static_cast<float>(GetRandomValue(0, 799));
        s.y = static_cast<float>(GetRandomValue(0, 599));
        s.speed = 20.0f + 40.0f * layer;
        s.size = 1 + layer;
        s.brightness = static_cast<unsigned char>(90 + 60 * layer);
        stars_.push_back(s);
    }
}

void Starfield::Update(float dt) {
    for (Star& s : stars_) {
        s.y += s.speed * dt;
        if (s.y > 600.0f) {  // звезда ушла вниз: возвращаем наверх в случайное место
            s.y = 0.0f;
            s.x = static_cast<float>(GetRandomValue(0, 799));
        }
    }
}

void Starfield::Draw() const {
    for (const Star& s : stars_) {
        Color c{s.brightness, s.brightness, s.brightness, 255};
        DrawRectangle(static_cast<int>(s.x), static_cast<int>(s.y), s.size, s.size, c);
    }
}