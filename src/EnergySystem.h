#pragma once

// Три системы корабля, между которыми распределяется энергия
enum class EnergySystemId { Engines = 0, Weapons = 1, Shield = 2 };

class EnergySystem {
public:
    EnergySystem();
    void Reset();
    // Клавиши 1, 2, 3 выбирают усиливаемую систему, также заряжается щит
    void Update(float dt);

    EnergySystemId Focus() const;
    // Доля энергии системы: 0.6 у усиленной, 0.2 у остальных
    float Share(EnergySystemId id) const;

    float EngineFactor() const;  // множитель скорости корабля
    bool TripleShot() const;     // включён ли тройной залп
    bool ShieldReady() const;
    float ShieldCharge() const;  // заряд щита от 0 до 1
    bool TryAbsorbHit();         // щит поглощает удар, если заряжен

private:
    EnergySystemId focus_;
    float shieldCharge_;
};