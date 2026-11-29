#ifndef ANDROIDGLINVESTIGATIONS_RENDERER_H
#define ANDROIDGLINVESTIGATIONS_RENDERER_H

#include <SDL3/SDL.h>
#include <memory>
#include <vector>

#include "Model.h"
#include "Shader.h"
#include "OrientationTracker.h"
#include "TimeStep.h"
#include "RigidBody.h"
#include "PlayerShip.h"
#include "GameSettings.h"
#include "TapInputHandler.h"
#include "HudLayout.h"

class Renderer {
public:
    explicit Renderer(SDL_Window *window) : window_(window) {}

    virtual ~Renderer();

    /*!
     * Creates the GPU device and scene.
     * @return false if this device can't run the game's graphics; see SDL_GetError
     */
    bool init();

    void handleEvent(const SDL_Event &event);
    void render();

private:
    bool ensureDepthTexture(Uint32 width, Uint32 height);
    bool ensureMirrorTextures();
    void createModels();
    void updateSkybox(const std::string &textureName);

    void drawHudLine(float x1, float y1, float x2, float y2, float thickness, float r, float g, float b, float a = 1.0f);
    void drawHudQuad(float centerX, float centerY, float w, float h, std::shared_ptr<TextureAsset> texture, float r = 1.0f, float g = 1.0f, float b = 1.0f, float a = 1.0f, int rotationDegrees = 0);
    void drawHudQuad(const HudQuadRect &rect, std::shared_ptr<TextureAsset> texture, float r = 1.0f, float g = 1.0f, float b = 1.0f, float a = 1.0f, int rotationDegrees = 0);
    void drawHudDigit(int digit, float centerX, float centerY, float w, float h, float thickness, float r, float g, float b, float a = 1.0f);
    void drawHudNumber(int number, float centerX, float centerY, float digitW, float digitH, float spacing, float thickness, float r, float g, float b, float a = 1.0f);

    SDL_Window *window_;
    SDL_GPUDevice *device_ = nullptr;
    bool windowClaimed_ = false;
    SDL_GPUTexture *depthTexture_ = nullptr;
    SDL_GPUTextureFormat depthFormat_ = SDL_GPU_TEXTUREFORMAT_INVALID;

    // Rear View Mirror Render Target
    SDL_GPUTexture *mirrorColorTexture_ = nullptr;
    SDL_GPUTexture *mirrorDepthTexture_ = nullptr;
    std::shared_ptr<TextureAsset> mirrorTextureAsset_;

    Uint32 width_ = 0;
    Uint32 height_ = 0;

    std::unique_ptr<Shader> shader_;

    OrientationTracker orientationTracker_;
    TimeStep timeStep_;
    TapInputHandler tapInputHandler_;

    // Models & Player Ship
    std::string currentSkyboxName_;
    std::shared_ptr<TextureAsset> hitmarkerTexture_;

    // Cached HUD Textures
    std::shared_ptr<TextureAsset> hudSolidTexture_;
    std::shared_ptr<TextureAsset> shootButtonCharged_;
    std::shared_ptr<TextureAsset> shootButtonDown_;
    std::shared_ptr<TextureAsset> shootButtonUp_;
    std::shared_ptr<TextureAsset> plasmaButtonDown_;
    std::shared_ptr<TextureAsset> plasmaButtonUp_;
    std::shared_ptr<TextureAsset> laserButtonDown_;
    std::shared_ptr<TextureAsset> laserButtonUp_;
    std::shared_ptr<TextureAsset> bombButtonDown_;
    std::shared_ptr<TextureAsset> bombButtonUp_;
    std::shared_ptr<TextureAsset> rocketButtonDown_;
    std::shared_ptr<TextureAsset> rocketButtonUp_;
    std::shared_ptr<TextureAsset> boostButtonDown_;
    std::shared_ptr<TextureAsset> boostButtonUp_;
    std::shared_ptr<TextureAsset> brakeButtonDown_;
    std::shared_ptr<TextureAsset> brakeButtonUp_;
    std::shared_ptr<TextureAsset> dodgeSWbuttonDown_;
    std::shared_ptr<TextureAsset> dodgeSWbuttonUp_;
    std::shared_ptr<TextureAsset> calibrateButtonDown_;
    std::shared_ptr<TextureAsset> calibrateButtonUp_;
    std::shared_ptr<TextureAsset> pauseButton_;
    std::shared_ptr<TextureAsset> upButtonDown_;
    std::shared_ptr<TextureAsset> upButtonUp_;
    std::shared_ptr<TextureAsset> rocketAmmoReadout_;
    std::shared_ptr<TextureAsset> rocketAmmoSelected_;
    std::shared_ptr<TextureAsset> laserAmmoReadout_;
    std::shared_ptr<TextureAsset> laserAmmoSelected_;
    std::shared_ptr<TextureAsset> bombAmmoReadout_;
    std::shared_ptr<TextureAsset> bombAmmoSelected_;

    std::unique_ptr<Model> skyboxModel_;
    std::unique_ptr<Model> teapotModel_;
    std::unique_ptr<Model> crosshair1Model_;
    std::unique_ptr<Model> crosshair2Model_;

    // Polyhedra Models
    std::unique_ptr<Model> icosahedronModel_;
    std::unique_ptr<Model> rhombicDodecahedronModel_;
    std::unique_ptr<Model> rhombicuboctahedronModel_;
    std::unique_ptr<Model> rhombicTriacontahedronModel_;

    std::unique_ptr<PlayerShip> playerShip_;
    std::vector<std::unique_ptr<RigidBody>> gameObjects_;
};

#endif //ANDROIDGLINVESTIGATIONS_RENDERER_H
