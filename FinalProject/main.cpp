/**
* Author: [Your name here]
* Assignment: Achroma
* Date due: 12/07/2026, 2:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "CS3113/Menu.h"
#include "CS3113/Story.h"
#include "CS3113/LevelA.h"
#include "CS3113/LevelB.h"
#include "CS3113/LevelC.h"
#include "CS3113/EndScene.h"
#include "CS3113/Effects.h"
#include "CS3113/ShaderProgram.h"

constexpr int SCREEN_WIDTH   = 1000,
              SCREEN_HEIGHT  = 600,
              FPS            = 120,
              MAX_LIVES      = 5,
              LAMP_TOTAL     = 3,
              HUD_FONT_SIZE  = 22,
              HINT_FONT_SIZE = 18;

constexpr Vector2 ORIGIN = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };

constexpr float FIXED_TIMESTEP  = 1.0f / 60.0f,
                HEART_SIZE      = 36.0f,
                HEART_SPACING   = 40.0f,
                ICON_SIZE       = 34.0f,
                ICON_SPACING    = 36.0f,
                HUD_MARGIN      = 16.0f,
                BAR_WIDTH       = 320.0f,
                BAR_HEIGHT      = 14.0f,
                BAR_BOTTOM      = 64.0f,
                HINT_BOTTOM     = 36.0f,
                FADE_SPEED      = 1.6f,
                AIM_DEAD_ZONE   = 6.0f,
                MOUSE_THRESHOLD = 1.0f,
                POINTER_MARGIN  = 92.0f,
                POINTER_SIZE    = 40.0f,
                POINTER_PULSE   = 5.0f,
                POINTER_ICON    = 30.0f,
                POINTER_GAP     = 44.0f;

AppStatus gAppStatus       = RUNNING;
float     gPreviousTicks   = 0.0f,
          gTimeAccumulator = 0.0f;

Camera2D gCamera = {};

Scene                     *gCurrentScene   = nullptr;
SceneID                    gCurrentSceneID = NO_SCENE;
std::map<SceneID, Scene *> gLevels         = {};

Effects      *gEffects = nullptr;
ShaderProgram gShader;

int gLives    = MAX_LIVES,
    gLampsLit = 0;

bool    gWasDying      = false,
        gIsMouseAiming = true;
Vector2 gLastMouse     = { 0.0f, 0.0f };

Texture2D gHeart       = {},
          gEmptyHeart  = {},
          gLampIconOn  = {},
          gLampIconOff = {},
          gPointer     = {};

void        switchToScene(SceneID id);
Vector2     getCameraTarget();
const char *getLevelName();
const char *getObjective(const GameState &state);
void        drawIcon(Texture2D texture, float x, float y, float size);
void        setShaderValues(const GameState &state);
void        syncEffects();
void        renderLampPointer(const GameState &state);
void        renderHUD(const GameState &state);
void        initialise();
void        processInput();
void        update();
void        render();
void        shutdown();

void switchToScene(SceneID id)
{
    if (gCurrentScene) gCurrentScene->shutdown();

    gCurrentSceneID = id;
    gCurrentScene   = gLevels[id];

    gCurrentScene->initialise();
    gCurrentScene->setLives(gLives);
    gCurrentScene->setLampsLit(gLampsLit);

    gCamera.target = getCameraTarget();
    gWasDying      = false;

    gEffects->start(FADEIN);
}

Vector2 getCameraTarget()
{
    GameState state = gCurrentScene->getState();

    if (state.player == nullptr) return ORIGIN;

    Vector2 target = state.player->getPosition();

    float leftLimit   = state.map->getLeftBoundary()   + ORIGIN.x;
    float rightLimit  = state.map->getRightBoundary()  - ORIGIN.x;
    float topLimit    = state.map->getTopBoundary()    + ORIGIN.y;
    float bottomLimit = state.map->getBottomBoundary() - ORIGIN.y;

    if (target.x < leftLimit)   target.x = leftLimit;
    if (target.x > rightLimit)  target.x = rightLimit;
    if (target.y < topLimit)    target.y = topLimit;
    if (target.y > bottomLimit) target.y = bottomLimit;

    return target;
}

const char *getLevelName()
{
    switch (gCurrentSceneID)
    {
    case LEVEL_A: return "Floor 1: The Night Shift";
    case LEVEL_B: return "Floor 2: The Drain";
    case LEVEL_C: return "Floor 3: The Former Heroes";
    default:      return "";
    }
}

const char *getObjective(const GameState &state)
{
    switch (gCurrentSceneID)
    {
    case LEVEL_A:
        return "Follow the arrow to the lamp and shine your light on it. Never light up a guard.";
    case LEVEL_B:
        return TextFormat(
            "Lead the wisps to the lamp with your light:  %d / %d delivered,  %d lost",
            state.wispsDelivered, LevelB::WISPS_NEEDED, state.wispsLost
        );
    case LEVEL_C:
        return "Stand by the lamp to charge it. Mannequins freeze only while your light is on them.";
    default:
        return "";
    }
}

void drawIcon(Texture2D texture, float x, float y, float size)
{
    DrawTexturePro(
        texture,
        { 0.0f, 0.0f, static_cast<float>(texture.width),
          static_cast<float>(texture.height) },
        { x, y, size, size },
        { 0.0f, 0.0f }, 0.0f, WHITE
    );
}

void setShaderValues(const GameState &state)
{
    Vector2 lampPosition = state.lamp->getPosition();
    lampPosition.y += Level::LAMP_LIFT - Level::BULB_LIFT;

    gShader.setVector2("lightPosition", state.player->getPosition());
    gShader.setVector2("lightDirection", state.lightDirection);
    gShader.setInt("lightOn", state.lightOn ? 1 : 0);
    gShader.setFloat("lightRange", Level::LIGHT_RANGE);
    gShader.setFloat("coneCosine", Level::CONE_COSINE);
    gShader.setVector2("lampPosition", lampPosition);
    gShader.setFloat("lampCharge", state.lampCharge);
    gShader.setFloat(
        "colourLevel", state.lampsLit / static_cast<float>(LAMP_TOTAL)
    );
    gShader.setFloat("pulseRadius", state.pulseRadius);
    gShader.setFloat(
        "pulseLevel", (state.lampsLit + 1) / static_cast<float>(LAMP_TOTAL)
    );
}

void syncEffects()
{
    bool isDying = gCurrentScene->getState().isDying;

    if (isDying && !gWasDying) gEffects->start(BLOOD);
    if (!isDying && gWasDying) gEffects->start(FADEIN);

    gWasDying = isDying;
}

void renderLampPointer(const GameState &state)
{
    if (state.pulseRadius > 0.0f) return;

    Vector2 onScreen = Vector2Add(
        Vector2Subtract(state.lamp->getPosition(), gCamera.target),
        gCamera.offset
    );

    bool isLampVisible = onScreen.x > POINTER_MARGIN &&
                         onScreen.x < SCREEN_WIDTH - POINTER_MARGIN &&
                         onScreen.y > POINTER_MARGIN &&
                         onScreen.y < SCREEN_HEIGHT - POINTER_MARGIN;

    if (isLampVisible) return;

    Vector2 direction = Vector2Subtract(onScreen, ORIGIN);

    float reach = (ORIGIN.x - POINTER_MARGIN) + (ORIGIN.y - POINTER_MARGIN);

    if (direction.x != 0.0f)
        reach = fminf(reach, (ORIGIN.x - POINTER_MARGIN) / fabs(direction.x));
    if (direction.y != 0.0f)
        reach = fminf(reach, (ORIGIN.y - POINTER_MARGIN) / fabs(direction.y));

    Vector2 tip   = Vector2Add(ORIGIN, Vector2Scale(direction, reach));
    float   angle = atan2f(direction.y, direction.x) * 180.0f / PI;
    float   pulse = 0.65f + 0.35f * sinf(static_cast<float>(GetTime()) * POINTER_PULSE);

    Normalise(&direction);

    DrawTexturePro(
        gPointer,
        { 0.0f, 0.0f, static_cast<float>(gPointer.width),
          static_cast<float>(gPointer.height) },
        { tip.x, tip.y, POINTER_SIZE, POINTER_SIZE },
        { POINTER_SIZE / 2.0f, POINTER_SIZE / 2.0f },
        angle, Fade(WHITE, pulse)
    );
    drawIcon(
        gLampIconOn,
        tip.x - direction.x * POINTER_GAP - POINTER_ICON / 2.0f,
        tip.y - direction.y * POINTER_GAP - POINTER_ICON / 2.0f,
        POINTER_ICON
    );
}

void renderHUD(const GameState &state)
{
    renderLampPointer(state);

    for (int i = 0; i < MAX_LIVES; i++)
        drawIcon(
            (i < state.lives) ? gHeart : gEmptyHeart,
            HUD_MARGIN + i * HEART_SPACING, HUD_MARGIN, HEART_SIZE
        );

    for (int i = 0; i < LAMP_TOTAL; i++)
        drawIcon(
            (i < state.lampsLit) ? gLampIconOn : gLampIconOff,
            HUD_MARGIN + i * ICON_SPACING, HUD_MARGIN + HEART_SIZE + 6.0f,
            ICON_SIZE
        );

    const char *levelName = getLevelName();

    DrawText(
        levelName,
        SCREEN_WIDTH - MeasureText(levelName, HUD_FONT_SIZE) - HUD_MARGIN,
        HUD_MARGIN,
        HUD_FONT_SIZE,
        WHITE
    );

    const char *light = state.lightOn ? "Light: ON  [SPACE]" : "Light: OFF  [SPACE]";

    DrawText(
        light,
        SCREEN_WIDTH - MeasureText(light, HINT_FONT_SIZE) - HUD_MARGIN,
        HUD_MARGIN + HUD_FONT_SIZE + 8,
        HINT_FONT_SIZE,
        state.lightOn ? ColorFromHex("#FFE9A0") : ColorFromHex("#8A8F9C")
    );

    const char *objective = getObjective(state);

    DrawText(
        objective,
        ORIGIN.x - MeasureText(objective, HINT_FONT_SIZE) / 2.0f,
        SCREEN_HEIGHT - HINT_BOTTOM,
        HINT_FONT_SIZE,
        ColorFromHex("#C8CCD8")
    );

    if (state.lampCharge > 0.0f)
    {
        float charge = state.lampCharge > 1.0f ? 1.0f : state.lampCharge;
        float left   = ORIGIN.x - BAR_WIDTH / 2.0f;
        float top    = SCREEN_HEIGHT - BAR_BOTTOM;

        DrawRectangle(left, top, BAR_WIDTH, BAR_HEIGHT, ColorFromHex("#20222C"));
        DrawRectangle(
            left, top, BAR_WIDTH * charge, BAR_HEIGHT, ColorFromHex("#FFE9A0")
        );
        DrawRectangleLines(left, top, BAR_WIDTH, BAR_HEIGHT, WHITE);
    }
}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Achroma");
    InitAudioDevice();

    gShader.load("shaders/vertex.glsl", "shaders/fragment.glsl");

    gHeart       = LoadTexture("assets/heart.png");
    gEmptyHeart  = LoadTexture("assets/heart_empty.png");
    gLampIconOn  = LoadTexture("assets/lamp_icon_on.png");
    gLampIconOff = LoadTexture("assets/lamp_icon_off.png");
    gPointer     = LoadTexture("assets/pointer.png");

    gLevels[MENU]    = new Menu(ORIGIN, "#000000");
    gLevels[INTRO]   = new Story(
        ORIGIN, "#000000", LEVEL_A,
        {
            { "assets/story_colour.png",
              "The world used to be full of colour.", "" },
            { "assets/story_drain.png",
              "Then the Company built its factory",
              "and drained the colour out of everything." },
            { "assets/story_bottles.png",
              "Now it sells the colour back,", "one small bottle at a time." },
            { "assets/story_gate.png",
              "Everyone who went in to take the colour back never came out.",
              "Tonight it is your turn. Light the lamp on each of the three floors." }
        }
    );
    gLevels[INTERLUDE] = new Story(
        ORIGIN, "#000000", LEVEL_C,
        {
            { "assets/story_mannequins.png",
              "The top floor is full of mannequins, each holding a flashlight like yours.",
              "They are the heroes who came before you. Keep your light on them." }
        }
    );
    gLevels[LEVEL_A] = new LevelA(ORIGIN, "#000000");
    gLevels[LEVEL_B] = new LevelB(ORIGIN, "#000000");
    gLevels[LEVEL_C] = new LevelC(ORIGIN, "#000000");
    gLevels[WIN]     = new EndScene(
        ORIGIN, "#000000", "THE COLOUR IS BACK",
        "All three lamps are lit, and the factory has gone quiet.",
        "assets/win_background.png", "assets/win.wav"
    );
    gLevels[LOSE]    = new EndScene(
        ORIGIN, "#000000", "YOU JOINED THEM",
        "Another hero stands in the dark, waiting for the next one.",
        "assets/lose_background.png", "assets/lose.wav"
    );

    gCamera.offset   = ORIGIN;
    gCamera.rotation = 0.0f;
    gCamera.zoom     = 1.0f;

    gEffects = new Effects(ORIGIN, SCREEN_WIDTH, SCREEN_HEIGHT);
    gEffects->setEffectSpeed(FADE_SPEED);

    gLastMouse = GetMousePosition();

    switchToScene(MENU);

    SetTargetFPS(FPS);
}

void processInput()
{
    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;

    SceneID shortcut = NO_SCENE;

    if      (IsKeyPressed(KEY_ONE))   shortcut = LEVEL_A;
    else if (IsKeyPressed(KEY_TWO))   shortcut = LEVEL_B;
    else if (IsKeyPressed(KEY_THREE)) shortcut = LEVEL_C;

    if (shortcut != NO_SCENE)
    {
        gLives    = MAX_LIVES;
        gLampsLit = (shortcut == LEVEL_A) ? 0 : (shortcut == LEVEL_B) ? 1 : 2;

        switchToScene(shortcut);
    }

    if (IsKeyPressed(KEY_ENTER))
    {
        if (gCurrentSceneID == MENU)
        {
            gLives    = MAX_LIVES;
            gLampsLit = 0;

            switchToScene(INTRO);
        }
        else if (gCurrentSceneID == WIN || gCurrentSceneID == LOSE)
            switchToScene(MENU);
        else gCurrentScene->advance();
    }

    GameState state  = gCurrentScene->getState();
    Entity   *player = state.player;

    if (player == nullptr) return;

    player->resetMovement();

    if (state.isDying) return;

    if      (IsKeyDown(KEY_A)) player->moveLeft();
    else if (IsKeyDown(KEY_D)) player->moveRight();

    if      (IsKeyDown(KEY_W)) player->moveUp();
    else if (IsKeyDown(KEY_S)) player->moveDown();

    if (GetLength(player->getMovement()) > 1.0f) player->normaliseMovement();

    Vector2 aim = { 0.0f, 0.0f };

    if      (IsKeyDown(KEY_LEFT))  aim.x = -1.0f;
    else if (IsKeyDown(KEY_RIGHT)) aim.x =  1.0f;

    if      (IsKeyDown(KEY_UP))   aim.y = -1.0f;
    else if (IsKeyDown(KEY_DOWN)) aim.y =  1.0f;

    Vector2 mouse = GetMousePosition();

    if (Vector2Distance(mouse, gLastMouse) > MOUSE_THRESHOLD) gIsMouseAiming = true;
    if (GetLength(aim) > 0.0f) gIsMouseAiming = false;

    gLastMouse = mouse;

    if (gIsMouseAiming)
    {
        Vector2 worldMouse = Vector2Add(
            Vector2Subtract(mouse, gCamera.offset), gCamera.target
        );

        aim = Vector2Subtract(worldMouse, player->getPosition());

        if (GetLength(aim) < AIM_DEAD_ZONE) aim = { 0.0f, 0.0f };
    }

    if (GetLength(aim) > 0.0f)
    {
        Normalise(&aim);
        gCurrentScene->setLightDirection(aim);
        state.lightDirection = aim;
    }

    player->lookAt(state.lightDirection);

    if (IsKeyPressed(KEY_SPACE))
    {
        gCurrentScene->toggleLight();
        PlaySound(state.clickSound);
    }
}

void update()
{
    float ticks     = static_cast<float>(GetTime());
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks  = ticks;

    deltaTime += gTimeAccumulator;

    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        gCurrentScene->update(FIXED_TIMESTEP);
        gEffects->update(FIXED_TIMESTEP);

        Vector2 cameraTarget = getCameraTarget();
        panCamera(&gCamera, &cameraTarget);

        deltaTime -= FIXED_TIMESTEP;
    }

    gTimeAccumulator = deltaTime;
}

void render()
{
    GameState state   = gCurrentScene->getState();
    bool      isLevel = state.player != nullptr;

    BeginDrawing();
    ClearBackground(ColorFromHex(gCurrentScene->getBGColourHexCode()));

    if (isLevel)
    {
        BeginMode2D(gCamera);
        gShader.begin();

        setShaderValues(state);
        gCurrentScene->render();

        gShader.end();
        gCurrentScene->renderGlow();
        EndMode2D();

        renderHUD(state);
    }
    else gCurrentScene->render();

    gEffects->render();

    EndDrawing();
}

void shutdown()
{
    for (std::pair<const SceneID, Scene *> &entry : gLevels)
        delete entry.second;

    gLevels.clear();

    delete gEffects;
    gEffects = nullptr;

    gShader.unload();

    UnloadTexture(gHeart);
    UnloadTexture(gEmptyHeart);
    UnloadTexture(gLampIconOn);
    UnloadTexture(gLampIconOff);
    UnloadTexture(gPointer);

    CloseAudioDevice();
    CloseWindow();
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();

        GameState state = gCurrentScene->getState();

        gLives    = state.lives;
        gLampsLit = state.lampsLit;

        if (state.nextSceneID != NO_SCENE) switchToScene(state.nextSceneID);

        syncEffects();
        render();
    }

    shutdown();

    return 0;
}
