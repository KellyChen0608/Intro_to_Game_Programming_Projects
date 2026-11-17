#include "LevelA.h"

LevelA::LevelA()
    : Scene{ { 0.0f, 0.0f }, "#000000" }
{}

LevelA::LevelA(Vector2 origin, const char *bgHexCode)
    : Scene{ origin, bgHexCode }
{}

LevelA::~LevelA() { shutdown(); }

void LevelA::loseLife()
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

void LevelA::initialise()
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
        { tileCentre(46, 7).x, tileCentre(46, 7).y - 30.0f },
        { 80.0f, 120.0f },
        "assets/gate.png",
        BLOCK
    );

    mGameState.enemies.push_back(createMushroom(
        tileCentre(12, 7), tileCentre(6, 7).x, tileCentre(12, 7).x
    ));
    mGameState.enemies.push_back(createMushroom(
        tileCentre(25, 7), tileCentre(17, 7).x, tileCentre(25, 7).x
    ));
    mGameState.enemies.push_back(createMushroom(
        tileCentre(44, 7), tileCentre(38, 7).x, tileCentre(44, 7).x
    ));
}

void LevelA::update(float deltaTime)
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
        mGameState.nextSceneID = LEVEL_B;
}

void LevelA::render()
{
    mGameState.map->render();
    mGameState.gate->render();

    for (Entity *enemy : mGameState.enemies) enemy->render();

    mGameState.fox->render();
}

void LevelA::shutdown()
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
