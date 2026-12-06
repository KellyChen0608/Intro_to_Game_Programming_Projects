#include "LevelC.h"

const int SPAWN_TILES[LevelC::SPAWN_COUNT][2] = {
    {  2,  2 }, { 22,  2 }, {  2, 14 }, { 22, 14 },
    { 12,  1 }, {  1,  8 }, { 23,  8 }, { 12, 15 }
};

constexpr int STARTING_MANNEQUINS = 4,
              EYE_FRAMES          = 4;

LevelC::LevelC()
    : Level{ { 0.0f, 0.0f }, "#000000" }, mCreakSound{}, mHeartbeatSound{},
      mEyes{}, mSpawnTimer{ 0.0f }, mCreakTimer{ 0.0f },
      mHeartbeatTimer{ 0.0f }
{}

LevelC::LevelC(Vector2 origin, const char *bgHexCode)
    : Level{ origin, bgHexCode }, mCreakSound{}, mHeartbeatSound{}, mEyes{},
      mSpawnTimer{ 0.0f }, mCreakTimer{ 0.0f }, mHeartbeatTimer{ 0.0f }
{}

LevelC::~LevelC() { shutdown(); }

void LevelC::spawnMannequin()
{
    Vector2 playerPosition = mGameState.player->getPosition();
    Vector2 spawnPosition  = tileCentre(SPAWN_TILES[0][0], SPAWN_TILES[0][1]);
    float   farthest       = 0.0f;

    for (int i = 0; i < SPAWN_COUNT; i++)
    {
        Vector2 candidate = tileCentre(SPAWN_TILES[i][0], SPAWN_TILES[i][1]);
        float   distance  = Vector2Distance(candidate, playerPosition);

        if (distance > farthest)
        {
            farthest      = distance;
            spawnPosition = candidate;
        }
    }

    mGameState.enemies.push_back(createMannequin(spawnPosition));
}

void LevelC::initialise()
{
    loadLevel(
        "assets/bgm_level3.wav", mLevelData, LEVEL_WIDTH, LEVEL_HEIGHT,
        12, 12, 12, 8
    );

    mFollowingSceneID = WIN;

    mCreakSound     = LoadSound("assets/creak.wav");
    mHeartbeatSound = LoadSound("assets/heartbeat.wav");
    mEyes           = LoadTexture("assets/eyes.png");

    mSpawnTimer     = 0.0f;
    mCreakTimer     = 0.0f;
    mHeartbeatTimer = 0.0f;

    for (int i = 0; i < STARTING_MANNEQUINS; i++)
        mGameState.enemies.push_back(createMannequin(
            tileCentre(SPAWN_TILES[i][0], SPAWN_TILES[i][1])
        ));
}

void LevelC::update(float deltaTime)
{
    UpdateMusicStream(mGameState.bgm);

    if (mGameState.nextSceneID != NO_SCENE) return;
    if (updateDeath(deltaTime)) return;

    updatePlayer(deltaTime);

    if (updatePulse(deltaTime)) return;

    Entity *player = mGameState.player;

    int   speed       = static_cast<int>(
        MANNEQUIN_SPEED + SPEED_BONUS * mGameState.lampCharge
    );
    bool  isAnyMoving = false;
    float nearest     = HEARTBEAT_RANGE;

    for (Entity *mannequin : mGameState.enemies)
    {
        mannequin->setSpeeds(speed, speed);
        mannequin->setLit(isInLight(mannequin->getPosition()));
        mannequin->update(deltaTime, player, mGameState.map);

        if (mannequin->getAIState() == FOLLOWING) isAnyMoving = true;

        float distance = Vector2Distance(
            mannequin->getPosition(), player->getPosition()
        );

        if (distance < nearest) nearest = distance;

        if (player->isColliding(mannequin))
        {
            startDeath();
            return;
        }
    }

    mCreakTimer += deltaTime;

    if (isAnyMoving && mCreakTimer >= CREAK_INTERVAL)
    {
        mCreakTimer = 0.0f;
        PlaySound(mCreakSound);
    }

    mHeartbeatTimer += deltaTime;

    if (nearest < HEARTBEAT_RANGE)
    {
        float interval = HEARTBEAT_FAST + (HEARTBEAT_SLOW - HEARTBEAT_FAST) *
                         (nearest / HEARTBEAT_RANGE);

        if (mHeartbeatTimer >= interval)
        {
            mHeartbeatTimer = 0.0f;
            PlaySound(mHeartbeatSound);
        }
    }

    mSpawnTimer += deltaTime;

    if (mSpawnTimer >= SPAWN_INTERVAL &&
        static_cast<int>(mGameState.enemies.size()) < MAX_MANNEQUINS)
    {
        mSpawnTimer = 0.0f;
        spawnMannequin();
    }

    if (Vector2Distance(player->getPosition(), getLampBase()) < CHARGE_RANGE)
        mGameState.lampCharge += deltaTime / CHARGE_TIME;

    if (mGameState.lampCharge >= 1.0f) lightLamp();
}

void LevelC::render()
{
    renderLevel();
}

void LevelC::renderGlow()
{
    if (!mIsLampLit)
    {
        for (Entity *mannequin : mGameState.enemies)
        {
            if (mannequin->getAIState() == FROZEN) continue;

            Vector2 position = mannequin->getPosition();
            Vector2 scale    = mannequin->getScale();

            DrawTexturePro(
                mEyes,
                getUVRectangle(&mEyes, mannequin->getDirection(), 1, EYE_FRAMES),
                { position.x, position.y, scale.x, scale.y },
                { scale.x / 2.0f, scale.y / 2.0f },
                0.0f, WHITE
            );
        }
    }

    renderLampGlow();
}

void LevelC::shutdown()
{
    unloadLevel();

    UnloadSound(mCreakSound);
    mCreakSound = {};
    UnloadSound(mHeartbeatSound);
    mHeartbeatSound = {};
    UnloadTexture(mEyes);
    mEyes = {};
}
