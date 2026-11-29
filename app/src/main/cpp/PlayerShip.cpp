#include "PlayerShip.h"
#include "Utility.h"
#include <cmath>

ShipStats PlayerShip::getShipStatsForType(ShipType type) {
    ShipStats s;
    switch (type) {
        case ShipType::INTERCEPTOR:
            s.name = "Interceptor";
            s.shipSpeed = 10.0f;
            s.enginePower = 1.5f;
            s.handlingAgility = 1.8f;
            s.boostMultiplier = 3.5f;
            s.baseDamage = 10.0f;
            s.chargeDamage = 25.0f;
            s.chargeTime = 0.8f;
            s.maxShields = 35.0f;
            s.maxShieldCount = 1;
            s.maxHealth = 70.0f;
            s.maxBoost = 100.0f;
            s.boostCost = 10.0f;
            s.dodgeCost = 15.0f;
            break;
        case ShipType::BOMBER:
            s.name = "Bomber";
            s.shipSpeed = 4.5f;
            s.enginePower = 0.8f;
            s.handlingAgility = 0.7f;
            s.boostMultiplier = 2.2f;
            s.baseDamage = 25.0f;
            s.chargeDamage = 60.0f;
            s.chargeTime = 1.5f;
            s.maxShields = 80.0f;
            s.maxShieldCount = 3;
            s.maxHealth = 150.0f;
            s.maxBoost = 150.0f;
            s.boostCost = 25.0f;
            s.dodgeCost = 35.0f;
            break;
        case ShipType::BATTLESHIP:
            s.name = "Battleship";
            s.shipSpeed = 3.5f;
            s.enginePower = 2.0f;
            s.handlingAgility = 0.5f;
            s.boostMultiplier = 2.0f;
            s.baseDamage = 40.0f;
            s.chargeDamage = 100.0f;
            s.chargeTime = 2.0f;
            s.maxShields = 120.0f;
            s.maxShieldCount = 4;
            s.maxHealth = 250.0f;
            s.maxBoost = 200.0f;
            s.boostCost = 35.0f;
            s.dodgeCost = 50.0f;
            break;
        case ShipType::FIGHTER:
        default:
            s.name = "Fighter";
            s.shipSpeed = 6.0f;
            s.enginePower = 1.0f;
            s.handlingAgility = 1.0f;
            s.boostMultiplier = 3.0f;
            s.baseDamage = 12.0f;
            s.chargeDamage = 30.0f;
            s.chargeTime = 1.0f;
            s.maxShields = 50.0f;
            s.maxShieldCount = 2;
            s.maxHealth = 100.0f;
            s.maxBoost = 120.0f;
            s.boostCost = 15.0f;
            s.dodgeCost = 25.0f;
            break;
    }
    return s;
}

PlayerShip::PlayerShip(ShipType type) {
    rigidBody_ = std::make_unique<RigidBody>(
        1.0f,
        1.0f,
        Vec3(0.0f, 0.0f, 0.0f),
        Vec3(0.0f, 0.8f, 1.0f) // Cyan hull accent
    );
    rigidBody_->scale = 1.0f;
    initialized_ = false;

    setShipType(type);
}

void PlayerShip::setShipType(ShipType type) {
    currentType_ = type;
    stats_ = getShipStatsForType(type);

    shipType = static_cast<int>(type);
    shipSpeed = stats_.shipSpeed;
    enginePower = stats_.enginePower;
    handlingAgility = stats_.handlingAgility;
    boostMultiplier = stats_.boostMultiplier;
    baseDamage = stats_.baseDamage;
    chargeDamage = stats_.chargeDamage;
    chargeTime = stats_.chargeTime;
    maxShields = stats_.maxShields;
    currentShields = stats_.maxShields;
    maxShieldCount = stats_.maxShieldCount;
    currentShieldCount = stats_.maxShieldCount;
    maxHealth = stats_.maxHealth;
    currentHealth = stats_.maxHealth;
    maxBoost = stats_.maxBoost;
    boostCost = stats_.boostCost;
    dodgeCost = stats_.dodgeCost;
}

void PlayerShip::calibrate(const float viewSensorMatrix[16]) {
    // 1. V_calib_transpose = V_sensor^T
    float vCalibT[16];
    vCalibT[0] = viewSensorMatrix[0]; vCalibT[1] = viewSensorMatrix[4]; vCalibT[2] = viewSensorMatrix[8];  vCalibT[3] = 0.0f;
    vCalibT[4] = viewSensorMatrix[1]; vCalibT[5] = viewSensorMatrix[5]; vCalibT[6] = viewSensorMatrix[9];  vCalibT[7] = 0.0f;
    vCalibT[8] = viewSensorMatrix[2]; vCalibT[9] = viewSensorMatrix[6]; vCalibT[10] = viewSensorMatrix[10]; vCalibT[11] = 0.0f;
    vCalibT[12] = 0.0f; vCalibT[13] = 0.0f; vCalibT[14] = 0.0f; vCalibT[15] = 1.0f;

    // 2. R_ship_transpose = R_ship^T
    float shipMatrix[16];
    rigidBody_->orientation.toMatrix(shipMatrix);

    float rShipT[16];
    rShipT[0] = shipMatrix[0]; rShipT[1] = shipMatrix[4]; rShipT[2] = shipMatrix[8];  rShipT[3] = 0.0f;
    rShipT[4] = shipMatrix[1]; rShipT[5] = shipMatrix[5]; rShipT[6] = shipMatrix[9];  rShipT[7] = 0.0f;
    rShipT[8] = shipMatrix[2]; rShipT[9] = shipMatrix[6]; rShipT[10] = shipMatrix[10]; rShipT[11] = 0.0f;
    rShipT[12] = 0.0f; rShipT[13] = 0.0f; rShipT[14] = 0.0f; rShipT[15] = 1.0f;

    for (int i = 0; i < 16; ++i) {
        worldOrienter_[i] = vCalibT[i];
    }
    // Save calibration phone matrix
    for (int i = 0; i < 16; ++i) {
        calibSensorMatrix_[i] = viewSensorMatrix[i];
    }
}

void PlayerShip::update(float dt, const Vec3 &cameraVector, const float viewSensorMatrix[16]) {
    if (!initialized_) {
        calibrate(viewSensorMatrix);
        initialized_ = true;
        currentSpeed_ = 0.0f;
    }

    if (gGameSettings.calibrationRequested) {
        calibrate(viewSensorMatrix);
        gGameSettings.calibrationRequested = false;
    }

    // Relative phone tilt matrix: DeltaV = V_sensor * V_calib^T
    float vCalibT[16];
    vCalibT[0] = calibSensorMatrix_[0];
    vCalibT[1] = calibSensorMatrix_[4];
    vCalibT[2] = calibSensorMatrix_[8];
    vCalibT[3] = 0.0f;
    vCalibT[4] = calibSensorMatrix_[1];
    vCalibT[5] = calibSensorMatrix_[5];
    vCalibT[6] = calibSensorMatrix_[9];
    vCalibT[7] = 0.0f;
    vCalibT[8] = calibSensorMatrix_[2];
    vCalibT[9] = calibSensorMatrix_[6];
    vCalibT[10] = calibSensorMatrix_[10];
    vCalibT[11] = 0.0f;
    vCalibT[12] = 0.0f;
    vCalibT[13] = 0.0f;
    vCalibT[14] = 0.0f;
    vCalibT[15] = 1.0f;

    float deltaV[16];
    Utility::multiplyMatrix4x4(viewSensorMatrix, vCalibT, deltaV);

    // Tilt look direction in local camera space
    float dx = deltaV[8];
    float dy = deltaV[9];

    // camera roll in camera space?
    float roll = deltaV[4] - deltaV[1];

    // Local steering torque: (dy * sensitivity, -dx * sensitivity, 0)
    Vec3 localTorque(
            dy * (gGameSettings.turnSensitivity),
            -dx * (gGameSettings.turnSensitivity),
            0.0f
    );

    // Transform local torque into world space using ship's orientation matrix
    float shipMatrix[16];
    rigidBody_->orientation.toMatrix(shipMatrix);

    Vec3 worldTorque(
            shipMatrix[0] * localTorque.x + shipMatrix[4] * localTorque.y +
            shipMatrix[8] * localTorque.z,
            shipMatrix[1] * localTorque.x + shipMatrix[5] * localTorque.y +
            shipMatrix[9] * localTorque.z,
            shipMatrix[2] * localTorque.x + shipMatrix[6] * localTorque.y +
            shipMatrix[10] * localTorque.z
    );

    rigidBody_->angularVelocity = worldTorque;

    if(!gGameSettings.dodging) {
        // Set ship forward flight velocity (along ship's -Z look axis)
        Vec3 shipForward(-shipMatrix[8], -shipMatrix[9], -shipMatrix[10]);
        float adjSpeed = shipSpeed + 0.01f * enginePower * gGameSettings.currentBoost; //increase speed with collected boost
        if (gGameSettings.boosting) {
            adjSpeed *= boostMultiplier;
        }
        if (gGameSettings.braking) {
            adjSpeed = 0.0f;
        }
        if (std::abs(currentSpeed_ - adjSpeed) > 0.001f) {
            currentSpeed_ += (adjSpeed - currentSpeed_) * handlingAgility * dt;   //exponential decay to target speed
        } else {
            currentSpeed_ = adjSpeed;
        }
        rigidBody_->velocity = shipForward * currentSpeed_;
    } else {
        float dodgeSpeed = 64.0f;
        Vec3 shipRight(shipMatrix[0], shipMatrix[1], shipMatrix[2]);
        Vec3 shipUp(shipMatrix[4], shipMatrix[5], shipMatrix[6]);
        rigidBody_->velocity = shipRight * gGameSettings.dodgeX * dodgeSpeed + shipUp * gGameSettings.dodgeY * dodgeSpeed;
        gGameSettings.dodgeTimer += dt;
        if (gGameSettings.dodgeTimer >= 0.125) {
            gGameSettings.dodgeTimer = 0.0f;
            gGameSettings.dodging = false;
            gGameSettings.dodgingSW = false;
            gGameSettings.dodgingNW = false;
            gGameSettings.dodgingSE = false;
            gGameSettings.dodgingNE = false;
        }
    }

    // Update ship physics state
    rigidBody_->update(dt);
}
