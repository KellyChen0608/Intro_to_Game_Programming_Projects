#include "LevelB.h"

LevelB::LevelB()
    : Scene{ { 0.0f, 0.0f }, "#000000" }
{}

LevelB::LevelB(Vector2 origin, const char *bgHexCode)
    : Scene{ origin, bgHexCode }
{}

LevelB::~LevelB() { shutdown(); }

void LevelB::loseLife()
{
    mGameState.lives--;

    if (mGameState.lives <= 0)
    {
        mGameState.nextSceneID = LOSE;
        return;
    }

    shutdown();
    initialise();
    PlaySound(mGameState.hurtSound);
}

void LevelB::initialise()
{
    mGameState.nextSceneID = NO_SCENE;
    mGameState.lanternsLit = 0;

    mGameState.jumpSound  = LoadSound("assets/jump.wav");
    mGameState.stompSound = LoadSound("assets/stomp.wav");
    mGameState.hurtSound  = LoadSound("assets/hurt.wav");

    mGameState.map = new Map(
        LEVEL_WIDTH, LEVEL_HEIGHT,
        mLevelData,
        "assets/tileset.png",
        TILE_DIMENSION,
        6, 1,
        mOrigin
    );

    mGameState.fox = createFox(tileCentre(2, 7));

    mGameState.gate = new Entity(
        { tileCentre(47, 7).x, tileCentre(47, 7).y - 30.0f },
        { 80.0f, 120.0f },
        "assets/gate.png",
        BLOCK
    );

    mGameState.enemies.push_back(createMushroom(
        tileCentre(19, 7), tileCentre(13, 7).x, tileCentre(19, 7).x
    ));
    mGameState.enemies.push_back(createWolf(tileCentre(31, 7)));
    mGameState.enemies.push_back(createMushroom(
        tileCentre(42, 7), tileCentre(37, 7).x, tileCentre(42, 7).x
    ));
    mGameState.enemies.push_back(createWolf(tileCentre(44, 7)));
}

void LevelB::update(float deltaTime)
{
    if (mGameState.nextSceneID != NO_SCENE) return;

    mGameState.fox->update(deltaTime, nullptr, mGameState.map, nullptr, 0);

    for (Entity *enemy : mGameState.enemies)
    {
        enemy->update(deltaTime, mGameState.fox, mGameState.map, nullptr, 0);

        if (enemy->getPosition().y > FALL_THRESHOLD) enemy->deactivate();
    }

    for (Entity *enemy : mGameState.enemies)
    {
        if (!mGameState.fox->isColliding(enemy)) continue;

        bool isFalling = mGameState.fox->getVelocity().y > 0.0f;
        bool isAbove   = mGameState.fox->getPosition().y <
                         enemy->getPosition().y -
                         enemy->getColliderDimensions().y / 4.0f;

        if (isFalling && isAbove)
        {
            enemy->deactivate();
            mGameState.fox->setVelocity({ 0.0f, -STOMP_BOUNCE });
            PlaySound(mGameState.stompSound);
        }
        else
        {
            loseLife();
            return;
        }
    }

    if (mGameState.fox->getPosition().y > FALL_THRESHOLD)
    {
        loseLife();
        return;
    }

    if (mGameState.fox->isColliding(mGameState.gate))
        mGameState.nextSceneID = LEVEL_C;
}

void LevelB::render()
{
    mGameState.map->render();
    mGameState.gate->render();

    for (Entity *enemy : mGameState.enemies) enemy->render();

    mGameState.fox->render();
}

void LevelB::shutdown()
{
    delete mGameState.fox;
    mGameState.fox = nullptr;
    delete mGameState.map;
    mGameState.map = nullptr;
    delete mGameState.gate;
    mGameState.gate = nullptr;

    for (Entity *enemy : mGameState.enemies) delete enemy;
    mGameState.enemies.clear();

    UnloadSound(mGameState.jumpSound);
    mGameState.jumpSound = {};
    UnloadSound(mGameState.stompSound);
    mGameState.stompSound = {};
    UnloadSound(mGameState.hurtSound);
    mGameState.hurtSound = {};
}
