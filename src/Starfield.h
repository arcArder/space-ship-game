#pragma once
#include <vector>

// Фон: прокручивающееся звёздное небо в трёх слоях (дальние звёзды медленнее)
class Starfield {
public:
    Starfield();
    void Update(float dt);
    void Draw() const;

private:
    struct Star {
        float x;
        float y;
        float speed;
        int size;
        unsigned char brightness;
    };
    std::vector<Star> stars_;
};