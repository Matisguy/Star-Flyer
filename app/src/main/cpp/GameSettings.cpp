#include "GameSettings.h"
#include "HudLayout.h"

#if defined(__ANDROID__)
extern "C" void triggerAndroidSetGameState(int state);
#endif

GameSettings gGameSettings;
HudLayout gHudLayout;

void applyGameState(GameState state) {
    GameState oldState = gGameSettings.gameState;
    gGameSettings.gameState = state;

    if (state == GameState::PAUSED) {
        gGameSettings.isPaused = true;
    } else if (state == GameState::PLAYING) {
        gGameSettings.isPaused = false;
        // Initialize Player State when entering a level (NOT when unpausing)
        if (oldState != GameState::PAUSED) {
            gGameSettings.currentHealth = 100.0f;
            gGameSettings.currentShields = 50.0f;
            gGameSettings.currentShieldCount = 2;
            gGameSettings.currentBoost = 60.0f; // Half of maxBoost (120)
            gGameSettings.laserAmmo = 20;
            gGameSettings.bombAmmo = 10;
            gGameSettings.rocketAmmo = 15;
            gGameSettings.plasmaReady = true;
            gGameSettings.laserReady = false;
            gGameSettings.bombReady = false;
            gGameSettings.rocketReady = false;
        }
    }

#if defined(__ANDROID__)
    triggerAndroidSetGameState(static_cast<int>(state));
#endif
}
