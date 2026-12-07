#include "EnergySystem.h"
#include "raylib.h"
#include <algorithm>

namespace {
    constexpr float kFocusShare = 0.6f;
    constexpr float kNormalShare = 0.2f;
    constexpr float kShieldChargeRate = 0.5f;  // скорость зарядки на единицу доли энергии
}

EnergySystem::EnergySystem()
    : focus_(EnergySystemId::Engines), shieldCharge_(1.0f) {}

void EnergySystem::Reset() {
    focus_ = EnergySystemId::Engines;
    shieldCharge_ = 1.0f;
}

void EnergySystem::Update(float dt) {
    if (IsKeyPressed(KEY_ONE)) focus_ = EnergySystemId::Engines;
    if (IsKeyPressed(KEY_TWO)) focus_ = EnergySystemId::Weapons;
    if (IsKeyPressed(KEY_THREE)) focus_ = EnergySystemId::Shield;

    shieldCharge_ += Share(EnergySystemId::Shield) * kShieldChargeRate * dt;
    shieldCharge_ = std::min(shieldCharge_, 1.0f);
}

EnergySystemId EnergySystem::Focus() const {
    return focus_;
}

float EnergySystem::Share(EnergySystemId id) const {
    return (id == focus_) ? kFocusShare : kNormalShare;
}

float EnergySystem::EngineFactor() const {
    return 0.75f + Share(EnergySystemId::Engines);
}

bool EnergySystem::TripleShot() const {
    return focus_ == EnergySystemId::Weapons;
}

bool EnergySystem::ShieldReady() const {
    return shieldCharge_ >= 1.0f;
}

float EnergySystem::ShieldCharge() const {
    return shieldCharge_;
}

bool EnergySystem::TryAbsorbHit() {
    if (!ShieldReady()) {
        return false;
    }
    shieldCharge_ = 0.0f;
    return true;
}