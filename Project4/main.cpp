/**
* Author: Kelly Chen
* Assignment: Rise of the AI
* Date due: 11/16/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "CS3113/Menu.h"
#include "CS3113/LevelA.h"
#include "CS3113/LevelB.h"
#include "CS3113/LevelC.h"
#include "CS3113/Boss.h"
#include "CS3113/EndScene.h"

constexpr int SCREEN_WIDTH  = 1000,
              SCREEN_HEIGHT = 600,
              FPS           = 120,
              MAX_LIVES     = 5,
              HUD_FONT_SIZE = 24;

constexpr Vector2 ORIGIN = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };

constexpr float FIXED_TIMESTEP = 1.0f / 60.0f,
                HEART_SIZE     = 48.0f,
                HEART_SPACING  = 56.0f,
                HUD_MARGIN     = 20.0f,
                MUSIC_VOLUME   = 0.4f;

AppStatus gAppStatus       = RUNNING;
float     gPreviousTicks   = 0.0f,
          gTimeAccumulator = 0.0f;

Camera2D gCamera = {};

Scene                     *gCurrentScene   = nullptr;
SceneID                    gCurrentSceneID = NO_SCENE;
std::map<SceneID, Scene *> gLevels         = {};

int gLives = MAX_LIVES;

Texture2D gBackground = {},
          gHeart      = {},
          gEmptyHeart = {};

Music gMusic      = {};
Sound gClearSound = {};

void        switchToScene(SceneID id);
Vector2     getCameraTarget();
const char *getLevelName();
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

    gCamera.target = getCameraTarget();
}

Vector2 getCameraTarget()
{
    GameState state = gCurrentScene->getState();

    if (state.fox == nullptr) return ORIGIN;

    float leftLimit  = state.map->getLeftBoundary()  + ORIGIN.x;
    float rightLimit = state.map->getRightBoundary() - ORIGIN.x;
    float targetX    = state.fox->getPosition().x;

    if (targetX < leftLimit)  targetX = leftLimit;
    if (targetX > rightLimit) targetX = rightLimit;

    return { targetX, ORIGIN.y };
}

const char *getLevelName()
{
    switch (gCurrentSceneID)
    {
    case LEVEL_A: return "Level 1: Forest Edge";
    case LEVEL_B: return "Level 2: Deep Woods";
    case LEVEL_C: return "Level 3: Bat Hollow";
    case BOSS:    return "Boss: The Shadow Tree";
    default:      return "";
    }
}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Lantern Forest");
    InitAudioDevice();

    gBackground = LoadTexture("assets/background.png");
    gHeart      = LoadTexture("assets/heart.png");
    gEmptyHeart = LoadTexture("assets/heart_empty.png");

    gMusic = LoadMusicStream("assets/forest_theme.wav");
    SetMusicVolume(gMusic, MUSIC_VOLUME);
    PlayMusicStream(gMusic);

    gClearSound = LoadSound("assets/level_clear.wav");

    gLevels[MENU]    = new Menu(ORIGIN, "#141A3C");
    gLevels[LEVEL_A] = new LevelA(ORIGIN, "#141A3C");
    gLevels[LEVEL_B] = new LevelB(ORIGIN, "#141A3C");
    gLevels[LEVEL_C] = new LevelC(ORIGIN, "#141A3C");
    gLevels[BOSS]    = new Boss(ORIGIN, "#141A3C");
    gLevels[WIN]     = new EndScene(
        ORIGIN, "#1E5A46", "YOU WIN!", "assets/win.wav"
    );
    gLevels[LOSE]    = new EndScene(
        ORIGIN, "#3C1420", "YOU LOSE", "assets/lose.wav"
    );

    gCamera.offset   = ORIGIN;
    gCamera.rotation = 0.0f;
    gCamera.zoom     = 1.0f;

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
    else if (IsKeyPressed(KEY_FOUR))  shortcut = BOSS;

    if (shortcut != NO_SCENE)
    {
        if (gLives <= 0) gLives = MAX_LIVES;

        switchToScene(shortcut);
    }

    if (IsKeyPressed(KEY_ENTER))
    {
        if (gCurrentSceneID == MENU)
        {
            gLives = MAX_LIVES;
            switchToScene(LEVEL_A);
        }
        else if (gCurrentSceneID == WIN || gCurrentSceneID == LOSE)
            switchToScene(MENU);
    }

    Entity *fox = gCurrentScene->getState().fox;

    if (fox == nullptr) return;

    fox->resetMovement();

    if      (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  fox->moveLeft();
    else if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) fox->moveRight();

    if ((IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP) ||
         IsKeyPressed(KEY_SPACE)) && fox->isCollidingBottom())
    {
        fox->jump();
        PlaySound(gCurrentScene->getState().jumpSound);
    }

    if (GetLength(fox->getMovement()) > 1.0f) fox->normaliseMovement();
}

void update()
{
    UpdateMusicStream(gMusic);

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
        deltaTime -= FIXED_TIMESTEP;

        Vector2 cameraTarget = getCameraTarget();
        panCamera(&gCamera, &cameraTarget);
    }

    gTimeAccumulator = deltaTime;
}

void render()
{
    GameState state   = gCurrentScene->getState();
    bool      isLevel = state.fox != nullptr;

    BeginDrawing();
    ClearBackground(ColorFromHex(gCurrentScene->getBGColourHexCode()));

    if (isLevel)
        DrawTexturePro(
            gBackground,
            { 0.0f, 0.0f, static_cast<float>(gBackground.width),
              static_cast<float>(gBackground.height) },
            { 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT },
            { 0.0f, 0.0f }, 0.0f, WHITE
        );

    BeginMode2D(gCamera);
    gCurrentScene->render();
    EndMode2D();

    if (isLevel)
    {
        for (int i = 0; i < MAX_LIVES; i++)
        {
            Texture2D heart = (i < state.lives) ? gHeart : gEmptyHeart;

            DrawTexturePro(
                heart,
                { 0.0f, 0.0f, static_cast<float>(heart.width),
                  static_cast<float>(heart.height) },
                { HUD_MARGIN + i * HEART_SPACING, HUD_MARGIN, HEART_SIZE,
                  HEART_SIZE },
                { 0.0f, 0.0f }, 0.0f, WHITE
            );
        }

        const char *levelName = getLevelName();

        DrawText(
            levelName,
            SCREEN_WIDTH - MeasureText(levelName, HUD_FONT_SIZE) - HUD_MARGIN,
            HUD_MARGIN,
            HUD_FONT_SIZE,
            WHITE
        );

        if (gCurrentSceneID == BOSS)
        {
            const char *lanterns = TextFormat(
                "Light the lanterns: %d / %d", state.lanternsLit,
                Boss::LANTERN_COUNT
            );

            DrawText(
                lanterns,
                SCREEN_WIDTH - MeasureText(lanterns, HUD_FONT_SIZE) - HUD_MARGIN,
                HUD_MARGIN + HUD_FONT_SIZE + 8,
                HUD_FONT_SIZE,
                ColorFromHex("#FFDE6E")
            );
        }
    }

    EndDrawing();
}

void shutdown()
{
    for (std::pair<const SceneID, Scene *> &entry : gLevels)
        delete entry.second;

    gLevels.clear();

    UnloadTexture(gBackground);
    UnloadTexture(gHeart);
    UnloadTexture(gEmptyHeart);

    UnloadMusicStream(gMusic);
    UnloadSound(gClearSound);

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

        gLives = gCurrentScene->getState().lives;

        SceneID nextSceneID = gCurrentScene->getState().nextSceneID;

        if (nextSceneID != NO_SCENE)
        {
            if (nextSceneID != WIN && nextSceneID != LOSE)
                PlaySound(gClearSound);

            switchToScene(nextSceneID);
        }

        render();
    }

    shutdown();

    return 0;
}
