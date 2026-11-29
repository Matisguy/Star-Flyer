#ifndef STARFLYER_HUD_LAYOUT_H
#define STARFLYER_HUD_LAYOUT_H

#include <cmath>

struct Rect {
    float xmin = 0.0f;
    float ymin = 0.0f;
    float xmax = 0.0f;
    float ymax = 0.0f;

    bool contains(float x, float y) const {
        return (x >= xmin && x <= xmax && y >= ymin && y <= ymax);
    }
};

struct HudQuadRect {
    float centerX = 0.0f;
    float centerY = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
};

struct HudLayout {
    float screenWidth = 0.0f;
    float screenHeight = 0.0f;
    float margin = 0.0f;
    float bottomY = 0.0f;
    float topY = 0.0f;

    // Quads for rendering
    HudQuadRect backdropLeft;
    HudQuadRect backdropRight;
    HudQuadRect alertScreen;
    HudQuadRect mirrorScreen;

    HudQuadRect shootBtn;
    HudQuadRect plasmaBtn;
    HudQuadRect laserBtn;
    HudQuadRect bombBtn;
    HudQuadRect rocketBtn;

    HudQuadRect laserAmmoReadout;
    HudQuadRect bombAmmoReadout;
    HudQuadRect rocketAmmoReadout;

    HudQuadRect boostBtn;
    HudQuadRect brakeBtn;

    HudQuadRect dodgeSW;
    HudQuadRect dodgeNW;
    HudQuadRect dodgeSE;
    HudQuadRect dodgeNE;

    HudQuadRect calibrateBtn;
    HudQuadRect pauseBtn;

    HudQuadRect lookUpBtn;
    HudQuadRect lookLeftBtn;
    HudQuadRect lookRightBtn;
    HudQuadRect lookDownBtn;

    // Touch Detection Hitboxes
    Rect shootHitbox;
    Rect laserHitbox;
    Rect bombHitbox;
    Rect rocketHitbox;
    Rect plasmaHitbox;
    Rect boostHitbox;
    Rect brakeHitbox;
    Rect dodgeHitbox;
    Rect mirrorHitbox;
    Rect lookUpHitbox;
    Rect lookLeftHitbox;
    Rect lookRightHitbox;
    Rect lookDownHitbox;
    Rect calibrateHitbox;
    Rect pauseHitbox;
    Rect alertScreenHitbox;

    void update(float sw, float sh) {
        if (sw <= 0.0f || sh <= 0.0f) return;
        if (screenWidth == sw && screenHeight == sh) return;

        screenWidth = sw;
        screenHeight = sh;
        margin = 0.5f * (screenWidth - screenHeight);
        bottomY = screenHeight - 0.1875f * screenHeight;
        topY = 0.1875f * screenHeight;

        // Backdrop & Sub-screens
        backdropLeft = {0.5f * margin, 0.5f * screenHeight, margin, screenHeight};
        backdropRight = {screenWidth - 0.5f * margin, 0.5f * screenHeight, margin, screenHeight};
        alertScreen = {0.5f * margin, 0.5f * screenHeight, 0.5f * margin, 0.5f * margin};
        mirrorScreen = {screenWidth - 0.5f * margin, 0.5f * screenHeight, 0.5f * margin, 0.5f * margin};

        // Buttons
        shootBtn = {margin / 3.6f, bottomY, margin / 3.0f, margin / 3.0f};

        plasmaBtn = {margin - margin / 3.6f - margin / 12.0f, bottomY - margin / 12.0f, margin / 6.0f, margin / 6.0f};
        laserBtn = {margin - margin / 3.6f - margin / 12.0f, bottomY + margin / 12.0f, margin / 6.0f, margin / 6.0f};
        bombBtn = {margin - margin / 3.6f + margin / 12.0f, bottomY - margin / 12.0f, margin / 6.0f, margin / 6.0f};
        rocketBtn = {margin - margin / 3.6f + margin / 12.0f, bottomY + margin / 12.0f, margin / 6.0f, margin / 6.0f};

        laserAmmoReadout = {0.875f * margin, 0.5f * screenHeight, 0.1875f * margin, 0.125f * margin};
        bombAmmoReadout = {0.875f * margin, 0.5f * screenHeight + 0.1875f * margin, 0.1875f * margin, 0.125f * margin};
        rocketAmmoReadout = {0.875f * margin, 0.5f * screenHeight - 0.1875f * margin, 0.1875f * margin, 0.125f * margin};

        boostBtn = {screenWidth - 0.5f * margin, bottomY, 0.25f * margin, 0.25f * margin};
        brakeBtn = {screenWidth - 0.1875f * margin, bottomY, 0.25f * margin, 0.25f * margin};

        dodgeSW = {screenWidth - 0.8125f * margin - 0.0625f * margin, bottomY + 0.0625f * margin, 0.125f * margin, 0.125f * margin};
        dodgeNW = {screenWidth - 0.8125f * margin - 0.0625f * margin, bottomY - 0.0625f * margin, 0.125f * margin, 0.125f * margin};
        dodgeSE = {screenWidth - 0.8125f * margin + 0.0625f * margin, bottomY + 0.0625f * margin, 0.125f * margin, 0.125f * margin};
        dodgeNE = {screenWidth - 0.8125f * margin + 0.0625f * margin, bottomY - 0.0625f * margin, 0.125f * margin, 0.125f * margin};

        calibrateBtn = {screenWidth - 0.8125f * margin, topY, 0.25f * margin, 0.25f * margin};
        pauseBtn = {0.8125f * margin, topY, 0.25f * margin, 0.25f * margin};

        lookUpBtn = {screenWidth - 0.875f * margin, 0.5f * screenHeight - 0.1875f * margin, 0.125f * margin, 0.125f * margin};
        lookLeftBtn = {screenWidth - 0.875f * margin, 0.5f * screenHeight - 0.0625f * margin, 0.125f * margin, 0.125f * margin};
        lookRightBtn = {screenWidth - 0.875f * margin, 0.5f * screenHeight + 0.0625f * margin, 0.125f * margin, 0.125f * margin};
        lookDownBtn = {screenWidth - 0.875f * margin, 0.5f * screenHeight + 0.1875f * margin, 0.125f * margin, 0.125f * margin};

        // Hitboxes
        alertScreenHitbox = {0.25f * margin, 0.5f * screenHeight - 0.25f * margin, 0.75f * margin, 0.5f * screenHeight + 0.25f * margin};
        shootHitbox = {margin / 9.0f, bottomY - margin / 6.0f, margin / 2.25f, bottomY + margin / 6.0f};

        plasmaHitbox = {margin / 1.8f, bottomY - margin / 6.0f, margin * 1.3f / 1.8f, bottomY};
        laserHitbox = {margin / 1.8f, bottomY, margin * 1.3f / 1.8f, bottomY + margin / 6.0f};
        bombHitbox = {margin * 1.3f / 1.8f, bottomY - margin / 6.0f, margin / 1.125f, bottomY};
        rocketHitbox = {margin * 1.3f / 1.8f, bottomY, margin / 1.125f, bottomY + margin / 6.0f};

        boostHitbox = {screenWidth - 0.625f * margin, bottomY - 0.125f * margin, screenWidth - 0.375f * margin, bottomY + 0.125f * margin};
        brakeHitbox = {screenWidth - 0.3125f * margin, bottomY - 0.125f * margin, screenWidth - 0.0625f * margin, bottomY + 0.125f * margin};
        dodgeHitbox = {screenWidth - 0.9375f * margin, bottomY - 0.125f * margin, screenWidth - 0.6875f * margin, bottomY + 0.125f * margin};

        mirrorHitbox = {screenWidth - 0.75f * margin, 0.5f * screenHeight - 0.25f * margin, screenWidth - 0.25f * margin, 0.5f * screenHeight + 0.25f * margin};

        lookUpHitbox = {screenWidth - 0.9375f * margin, 0.5f * screenHeight - 0.25f * margin, screenWidth - 0.8125f * margin, 0.5f * screenHeight - 0.125f * margin};
        lookLeftHitbox = {screenWidth - 0.9375f * margin, 0.5f * screenHeight - 0.125f * margin, screenWidth - 0.8125f * margin, 0.5f * screenHeight};
        lookRightHitbox = {screenWidth - 0.9375f * margin, 0.5f * screenHeight, screenWidth - 0.8125f * margin, 0.5f * screenHeight + 0.125f * margin};
        lookDownHitbox = {screenWidth - 0.9375f * margin, 0.5f * screenHeight + 0.125f * margin, screenWidth - 0.8125f * margin, 0.5f * screenHeight + 0.25f * margin};

        calibrateHitbox = {screenWidth - 0.9375f * margin, topY - 0.125f * margin, screenWidth - 0.6875f * margin, topY + 0.125f * margin};
        pauseHitbox = {0.6875f * margin, topY - 0.125f * margin, 0.9375f * margin, topY + 0.125f * margin};
    }
};

extern HudLayout gHudLayout;

#endif // STARFLYER_HUD_LAYOUT_H
