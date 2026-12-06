#include "LevelB.h"

LevelB::LevelB()
    : Level{ { 0.0f, 0.0f }, "#000000" }, mChimeSound{}, mJoinSound{},
      mSuckSound{}
{}

LevelB::LevelB(Vector2 origin, const char *bgHexCode)
    : Level{ origin, bgHexCode }, mChimeSound{}, mJoinSound{}, mSuckSound{}
{}

LevelB::~LevelB() { shutdown(); }

void LevelB::initialise()
{
    loadLevel(
        "assets/bgm_level2.wav", mLevelData, LEVEL_WIDTH, LEVEL_HEIGHT,
        14, 10, 16, 9
    );

    mFollowingSceneID = INTERLUDE;

    mChimeSound = LoadSound("assets/chime.wav");
    mJoinSound  = LoadSound("assets/join.wav");
    mSuckSound  = LoadSound("assets/suck.wav");

    Vector2 wispTiles[WISP_COUNT] = {
        tileCentre(3, 2),  tileCentre(28, 2),  tileCentre(3, 16),
        tileCentre(28, 16), tileCentre(5, 10), tileCentre(26, 10)
    };

    for (int i = 0; i < WISP_COUNT; i++)
    {
        Entity *wisp = createWisp(wispTiles[i], i);

        wisp->setTint(Fade(WHITE, DORMANT_ALPHA));
        mGameState.wisps.push_back(wisp);
    }

    mGameState.enemies.push_back(createDrainer(
        tileCentre(21, 4),
        { tileCentre(21, 14), tileCentre(10, 14), tileCentre(10, 4),
          tileCentre(21, 4) }
    ));
    mGameState.enemies.push_back(createDrainer(
        tileCentre(29, 10),
        { tileCentre(2, 10), tileCentre(29, 10) }
    ));
    mGameState.enemies.push_back(createDrainer(
        tileCentre(9, 17),
        { tileCentre(9, 1), tileCentre(22, 1), tileCentre(22, 17),
          tileCentre(9, 17) }
    ));
}

void LevelB::update(float deltaTime)
{
    UpdateMusicStream(mGameState.bgm);

    if (mGameState.nextSceneID != NO_SCENE) return;
    if (updateDeath(deltaTime)) return;

    updatePlayer(deltaTime);

    if (updatePulse(deltaTime)) return;

    Entity *player = mGameState.player;

    Vector2 lightPoint = Vector2Add(
        player->getPosition(),
        Vector2Scale(mGameState.lightDirection, LEAD_DISTANCE)
    );

    for (size_t i = 0; i < mGameState.wisps.size(); i++)
    {
        Entity *wisp = mGameState.wisps[i];

        if (!wisp->isActive()) continue;

        AIState previousState = wisp->getAIState();

        wisp->setLit(isInLight(wisp->getPosition()));

        if (mGameState.lightOn)
            wisp->setTarget({
                lightPoint.x + WISP_SPREAD * cosf(i * WISP_ANGLE),
                lightPoint.y + WISP_SPREAD * sinf(i * WISP_ANGLE)
            });
        else wisp->clearTarget();

        wisp->update(deltaTime, player, mGameState.map);

        if (previousState == IDLE && wisp->getAIState() == FOLLOWING)
        {
            wisp->setTint(WHITE);
            PlaySound(mJoinSound);
        }

        if (wisp->getAIState() == FOLLOWING &&
            Vector2Distance(wisp->getPosition(), getLampBase()) < DELIVER_RANGE)
        {
            wisp->deactivate();
            mGameState.wispsDelivered++;
            PlaySound(mChimeSound);
        }
    }

    for (Entity *drainer : mGameState.enemies)
    {
        Entity *prey    = nullptr;
        float   closest = SUCTION_RANGE;

        for (Entity *wisp : mGameState.wisps)
        {
            if (!wisp->isActive() || wisp->getAIState() != FOLLOWING) continue;

            float distance = Vector2Distance(
                drainer->getPosition(), wisp->getPosition()
            );

            if (distance < closest &&
                mGameState.map->hasLineOfSight(
                    drainer->getPosition(), wisp->getPosition()
                ))
            {
                closest = distance;
                prey    = wisp;
            }
        }

        if (prey != nullptr) drainer->setTarget(prey->getPosition());
        else                 drainer->clearTarget();

        drainer->update(deltaTime, player, mGameState.map);

        if (prey != nullptr &&
            Vector2Distance(drainer->getPosition(), prey->getPosition()) <
                SWALLOW_RANGE)
        {
            prey->deactivate();
            mGameState.wispsLost++;
            PlaySound(mSuckSound);
        }
    }

    mGameState.lampCharge =
        mGameState.wispsDelivered / static_cast<float>(WISPS_NEEDED);

    if (mGameState.wispsDelivered >= WISPS_NEEDED) lightLamp();
    else if (WISP_COUNT - mGameState.wispsLost < WISPS_NEEDED) startDeath();
}

void LevelB::render()
{
    renderLevel();
}

void LevelB::renderGlow()
{
    for (Entity *drainer : mGameState.enemies)
    {
        Vector2 position = drainer->getPosition();

        drawGlow(
            mRedLight, { position.x, position.y - HEAD_OFFSET },
            RED_LIGHT_SIZE, WHITE
        );
    }

    for (Entity *wisp : mGameState.wisps) wisp->render();

    renderLampGlow();
}

void LevelB::shutdown()
{
    unloadLevel();

    UnloadSound(mChimeSound);
    mChimeSound = {};
    UnloadSound(mJoinSound);
    mJoinSound = {};
    UnloadSound(mSuckSound);
    mSuckSound = {};
}
