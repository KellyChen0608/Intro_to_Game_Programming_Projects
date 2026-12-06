#include "LevelA.h"

LevelA::LevelA()
    : Level{ { 0.0f, 0.0f }, "#000000" }, mAlertSound{}, mAlertIcon{}
{}

LevelA::LevelA(Vector2 origin, const char *bgHexCode)
    : Level{ origin, bgHexCode }, mAlertSound{}, mAlertIcon{}
{}

LevelA::~LevelA() { shutdown(); }

void LevelA::initialise()
{
    loadLevel(
        "assets/bgm_level1.wav", mLevelData, LEVEL_WIDTH, LEVEL_HEIGHT,
        3, 17, 26, 3
    );

    mFollowingSceneID = LEVEL_B;

    mAlertSound = LoadSound("assets/alert.wav");
    mAlertIcon  = LoadTexture("assets/alert.png");

    mGameState.enemies.push_back(createGuard(
        tileCentre(13, 12),
        { tileCentre(13, 12), tileCentre(20, 12), tileCentre(20, 15),
          tileCentre(13, 15) }
    ));
    mGameState.enemies.push_back(createGuard(
        tileCentre(29, 9),
        { tileCentre(9, 9), tileCentre(29, 9) }
    ));
    mGameState.enemies.push_back(createGuard(
        tileCentre(29, 2),
        { tileCentre(29, 6), tileCentre(19, 6), tileCentre(19, 2),
          tileCentre(29, 2) }
    ));
    mGameState.enemies.push_back(createGuard(
        tileCentre(15, 2),
        { tileCentre(15, 6), tileCentre(9, 5), tileCentre(5, 5),
          tileCentre(2, 2), tileCentre(5, 5), tileCentre(9, 5),
          tileCentre(15, 2) }
    ));
}

void LevelA::update(float deltaTime)
{
    UpdateMusicStream(mGameState.bgm);

    if (mGameState.nextSceneID != NO_SCENE) return;
    if (updateDeath(deltaTime)) return;

    updatePlayer(deltaTime);

    if (updatePulse(deltaTime)) return;

    Entity *player = mGameState.player;

    for (Entity *guard : mGameState.enemies)
    {
        AIState previousState = guard->getAIState();

        guard->setLit(isInLight(guard->getPosition()));
        guard->update(deltaTime, player, mGameState.map);

        if (previousState != FOLLOWING && guard->getAIState() == FOLLOWING)
            PlaySound(mAlertSound);

        if (player->isColliding(guard))
        {
            startDeath();
            return;
        }
    }

    bool isCharging =
        Vector2Distance(player->getPosition(), getLampBase()) < CHARGE_RANGE &&
        (isInCone(getLampBase()) || isInCone(getLampBulb()));

    if (isCharging) mGameState.lampCharge += deltaTime / CHARGE_TIME;
    else
        mGameState.lampCharge = fmaxf(
            0.0f, mGameState.lampCharge - CHARGE_DECAY * deltaTime
        );

    if (mGameState.lampCharge >= 1.0f) lightLamp();
}

void LevelA::render()
{
    renderLevel();
}

void LevelA::renderGlow()
{
    for (Entity *guard : mGameState.enemies)
    {
        Vector2 position = guard->getPosition();

        drawGlow(
            mRedLight, { position.x, position.y - HEAD_OFFSET },
            RED_LIGHT_SIZE, WHITE
        );

        if (guard->getAIState() == FOLLOWING && !mIsLampLit)
            drawGlow(
                mAlertIcon, { position.x, position.y - ALERT_ICON_LIFT },
                ALERT_ICON_SIZE, WHITE
            );
    }

    renderLampGlow();
}

void LevelA::shutdown()
{
    unloadLevel();

    UnloadSound(mAlertSound);
    mAlertSound = {};
    UnloadTexture(mAlertIcon);
    mAlertIcon = {};
}
