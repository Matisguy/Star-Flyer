#ifndef STAR_FLYER_PLAYERSHIP_H
#define STAR_FLYER_PLAYERSHIP_H

#include "RigidBody.h"
#include "GameSettings.h"
#include <memory>
#include <string>

enum class ShipType {
    FIGHTER = 0,   // Balanced speed & agility, medium shields/health
    INTERCEPTOR,   // Fast, highly agile, lightweight
    BOMBER,        // Slower, heavy armor & high damage
    BATTLESHIP     // Massive shields/health, heavy resource consumption
};

struct ShipStats {
    std::string name;
    float shipSpeed;
    float enginePower;
    float handlingAgility;
    float boostMultiplier;
    float baseDamage;
    float chargeDamage;
    float chargeTime;
    float maxShields;
    int maxShieldCount;
    float maxHealth;
    float maxBoost;
    float boostCost;
    float dodgeCost;
};

class PlayerShip {
public:
    explicit PlayerShip(ShipType type = ShipType::FIGHTER);

    void setShipType(ShipType type);
    ShipType getShipType() const { return currentType_; }
    const ShipStats& getStats() const { return stats_; }

    void update(float dt, const Vec3 &cameraVector, const float viewMatrix[16]);
    void calibrate(const float viewMatrix[16]);

    RigidBody& getRigidBody() { return *rigidBody_; }
    const RigidBody& getRigidBody() const { return *rigidBody_; }
    const float* getWorldOrienter() const { return worldOrienter_; }

    // Public ship property fields
    int shipType = 0;
    float shipSpeed = 6.0f;
    float enginePower = 1.0f;
    float handlingAgility = 1.0f;
    float boostMultiplier = 3.0f;
    float baseDamage = 12.0f;
    float chargeDamage = 30.0f;
    float chargeTime = 1.0f;
    float maxShields = 50.0f;
    float currentShields = 50.0f;
    int maxShieldCount = 2;
    int currentShieldCount = 2;
    float maxHealth = 100.0f;
    float currentHealth = 100.0f;
    float maxBoost = 120.0f;
    float boostCost = 15.0f;
    float dodgeCost = 25.0f;

    static ShipStats getShipStatsForType(ShipType type);

private:
    ShipType currentType_ = ShipType::FIGHTER;
    ShipStats stats_;
    float currentSpeed_ = 0.0f;

    std::unique_ptr<RigidBody> rigidBody_;
    float calibSensorMatrix_[16] = {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };
    float worldOrienter_[16] = {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };
    bool initialized_ = false;
};

#endif // STAR_FLYER_PLAYERSHIP_H
