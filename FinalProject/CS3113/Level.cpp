#include "Level.h"

Level::Level()
    : Scene{ { 0.0f, 0.0f }, "#000000" }, mLitLamp{ nullptr }, mLampGlow{},
      mRedLight{}, mDeathTimer{ 0.0f }, mStepTimer{ 0.0f },
      mBeaconTimer{ 0.0f }, mIsLampLit{ false },
      mFollowingSceneID{ NO_SCENE }
{}

Level::Level(Vector2 origin, const char *bgHexCode)
    : Scene{ origin, bgHexCode }, mLitLamp{ nullptr }, mLampGlow{},
      mRedLight{}, mDeathTimer{ 0.0f }, mStepTimer{ 0.0f },
      mBeaconTimer{ 0.0f }, mIsLampLit{ false },
      mFollowingSceneID{ NO_SCENE }
{}

Vector2 Level::tileCentre(int column, int row) const
{
    return mGameState.map->getTileCentre(column, row);
}

Vector2 Level::getLampBase() const
{
    Vector2 position = mGameState.lamp->getPosition();

    return { position.x, position.y + LAMP_LIFT };
}

Vector2 Level::getLampBulb() const
{
    Vector2 position = mGameState.lamp->getPosition();

    return { position.x, position.y + LAMP_LIFT - BULB_LIFT };
}

void Level::loadLevel(
    const char   *musicFilepath,
    unsigned int *levelData,
    int           columns,
    int           rows,
    int           heroColumn,
    int           heroRow,
    int           lampColumn,
    int           lampRow
)
{
    mGameState.nextSceneID    = NO_SCENE;
    mGameState.lampCharge     = 0.0f;
    mGameState.pulseRadius    = 0.0f;
    mGameState.isDying        = false;
    mGameState.lightOn        = true;
    mGameState.lightDirection = { 0.0f, -1.0f };
    mGameState.wispsDelivered = 0;
    mGameState.wispsLost      = 0;

    mDeathTimer  = 0.0f;
    mStepTimer   = 0.0f;
    mBeaconTimer = 0.0f;
    mIsLampLit   = false;

    mGameState.bgm = LoadMusicStream(musicFilepath);
    SetMusicVolume(mGameState.bgm, MUSIC_VOLUME);
    PlayMusicStream(mGameState.bgm);

    mGameState.stepSound  = LoadSound("assets/step.wav");
    mGameState.clickSound = LoadSound("assets/click.wav");
    mGameState.deathSound = LoadSound("assets/death.wav");
    mGameState.lampSound  = LoadSound("assets/lamp.wav");

    mGameState.map = new Map(
        columns, rows,
        levelData,
        "assets/tileset.png",
        TILE_DIMENSION,
        TILESET_COLUMNS, TILESET_ROWS,
        FIRST_SOLID_TILE,
        mOrigin
    );

    mGameState.player = createHero(tileCentre(heroColumn, heroRow));

    Vector2 lampPosition = tileCentre(lampColumn, lampRow);
    lampPosition.y -= LAMP_LIFT;

    mGameState.lamp = new Entity(
        lampPosition, { 48.0f, 96.0f }, "assets/lamp_off.png", PROP
    );
    mLitLamp = new Entity(
        lampPosition, { 48.0f, 96.0f }, "assets/lamp_on.png", PROP
    );

    mLampGlow = LoadTexture("assets/lamp_glow.png");
    mRedLight = LoadTexture("assets/red_light.png");
}

void Level::unloadLevel()
{
    delete mGameState.player;
    mGameState.player = nullptr;
    delete mGameState.map;
    mGameState.map = nullptr;
    delete mGameState.lamp;
    mGameState.lamp = nullptr;
    delete mLitLamp;
    mLitLamp = nullptr;

    for (Entity *enemy : mGameState.enemies) delete enemy;
    mGameState.enemies.clear();

    for (Entity *wisp : mGameState.wisps) delete wisp;
    mGameState.wisps.clear();

    UnloadTexture(mLampGlow);
    mLampGlow = {};
    UnloadTexture(mRedLight);
    mRedLight = {};

    UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = {};
    UnloadSound(mGameState.stepSound);
    mGameState.stepSound = {};
    UnloadSound(mGameState.clickSound);
    mGameState.clickSound = {};
    UnloadSound(mGameState.deathSound);
    mGameState.deathSound = {};
    UnloadSound(mGameState.lampSound);
    mGameState.lampSound = {};
}

bool Level::isInCone(Vector2 point) const
{
    if (!mGameState.lightOn) return false;

    Vector2 toPoint  = Vector2Subtract(point, mGameState.player->getPosition());
    float   distance = GetLength(toPoint);

    if (distance > LIGHT_RANGE) return false;
    if (distance == 0.0f) return true;

    Normalise(&toPoint);

    float alignment = toPoint.x * mGameState.lightDirection.x +
                      toPoint.y * mGameState.lightDirection.y;

    return alignment > CONE_COSINE;
}

bool Level::isInLight(Vector2 point) const
{
    return isInCone(point) &&
           mGameState.map->hasLineOfSight(
               mGameState.player->getPosition(), point
           );
}

void Level::updatePlayer(float deltaTime)
{
    Entity *player = mGameState.player;

    player->update(deltaTime, nullptr, mGameState.map);
    player->lookAt(mGameState.lightDirection);

    mBeaconTimer += deltaTime;

    if (GetLength(player->getMovement()) > 0.0f)
    {
        mStepTimer += deltaTime;

        if (mStepTimer >= STEP_INTERVAL)
        {
            mStepTimer = 0.0f;
            PlaySound(mGameState.stepSound);
        }
    }
    else mStepTimer = STEP_INTERVAL;
}

void Level::startDeath()
{
    if (mGameState.isDying) return;

    mGameState.isDying = true;
    mDeathTimer        = 0.0f;

    mGameState.player->resetMovement();
    PlaySound(mGameState.deathSound);
}

bool Level::updateDeath(float deltaTime)
{
    if (!mGameState.isDying) return false;

    mDeathTimer += deltaTime;

    if (mDeathTimer < DEATH_DURATION) return true;

    mGameState.lives--;

    if (mGameState.lives <= 0)
    {
        mGameState.nextSceneID = LOSE;
        return true;
    }

    shutdown();
    initialise();

    return true;
}

void Level::lightLamp()
{
    if (mIsLampLit) return;

    mIsLampLit             = true;
    mGameState.lampCharge  = 1.0f;
    mGameState.pulseRadius = 1.0f;

    PlaySound(mGameState.lampSound);
}

bool Level::updatePulse(float deltaTime)
{
    if (!mIsLampLit) return false;

    mGameState.pulseRadius += PULSE_SPEED * deltaTime;

    if (mGameState.pulseRadius >= PULSE_LIMIT)
    {
        mGameState.lampsLit++;
        mGameState.nextSceneID = mFollowingSceneID;
    }

    return true;
}

void Level::renderLevel()
{
    mGameState.map->render();

    for (Entity *enemy : mGameState.enemies) enemy->render();

    mGameState.player->render();

    if (!mIsLampLit) mGameState.lamp->render();
}

void Level::drawGlow(Texture2D texture, Vector2 centre, float size, Color tint)
{
    DrawTexturePro(
        texture,
        { 0.0f, 0.0f, static_cast<float>(texture.width),
          static_cast<float>(texture.height) },
        { centre.x, centre.y, size, size },
        { size / 2.0f, size / 2.0f },
        0.0f, tint
    );
}

void Level::renderLampGlow()
{
    float glow = mIsLampLit ? 1.0f : mGameState.lampCharge * 0.7f;

    if (!mIsLampLit)
    {
        float pulse = 0.5f + 0.5f * sinf(mBeaconTimer * BEACON_SPEED);

        drawGlow(
            mLampGlow, getLampBulb(), BEACON_SIZE,
            Fade(WHITE, BEACON_DIMMEST + BEACON_RANGE * pulse)
        );
    }

    if (glow > 0.0f)
        drawGlow(
            mLampGlow, getLampBulb(), LAMP_GLOW_SIZE * (0.5f + 0.5f * glow),
            Fade(WHITE, glow)
        );

    if (mIsLampLit) mLitLamp->render();
}
