#ifndef STARFLYER_GAME_SETTINGS_H
#define STARFLYER_GAME_SETTINGS_H

enum class GameState {
    MAIN_MENU = 0,
    LEVEL_SELECT = 1,
    PLAYING = 2,
    PAUSED = 3,
    WORKSHOP = 4
};

struct GameSettings {
    GameState gameState = GameState::MAIN_MENU;
    float musicVolume = 0.8f;
    float sfxVolume = 1.0f;
    float turnSensitivity = 3.0f;
    float rollSensitivity = 1.0f;
    float chargeTime = 0.5f; // Threshold for charged shot in seconds
    bool isPaused = false;

    // Transient States
    bool calibrationRequested = false;
    bool boosting = false;
    bool braking = false;
    bool dodging = false, dodgingSW = false, dodgingSE = false, dodgingNW = false, dodgingNE = false;
    float dodgeTimer = 0.0f;
    float dodgeX = 1.0f;
    float dodgeY = 0.0f;
    bool armingShot = false;
    float armTimer = 0.0f;
    bool plasmaReady = true;
    bool laserReady = false;
    bool bombReady = false;
    bool rocketReady = false;
    bool lookingBack = false;
    bool lookingUpward = false;
    bool lookingRight = false;
    bool lookingLeft = false;
    bool lookingDown = false;

    // Player State
    float currentShields = 0.0f;
    int currentShieldCount = 0;
    float currentHealth = 1.0f;
    float currentBoost = 0.0f;
    int laserAmmo = 0;
    int bombAmmo = 0;
    int rocketAmmo = 0;

};

extern GameSettings gGameSettings;

/** Sets the game state and keeps isPaused in step with it. Used by each platform's menus. */
void applyGameState(GameState state);

#endif // STARFLYER_GAME_SETTINGS_H
