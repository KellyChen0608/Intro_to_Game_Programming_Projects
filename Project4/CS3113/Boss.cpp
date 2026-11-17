#include "Boss.h"

Boss::Boss()
    : Scene{ { 0.0f, 0.0f }, "#000000" }
{}

Boss::Boss(Vector2 origin, const char *bgHexCode)
    : Scene{ origin, bgHexCode }
{}

Boss::~Boss() { shutdown(); }

void Boss::resetWisps()
{
    for (int i = 0; i < WISP_COUNT; i++)
    {
        mGameState.enemies[i]->setPosition(mWispHomes[i]);
        mGameState.enemies[i]->setAIState(IDLE);
    }
}

void Boss::loseLife()
{
    mGameState.lives--;

    if (mGameState.lives <= 0)
    {
        mGameState.nextSceneID = LOSE;
        return;
    }

    PlaySound(mGameState.hurtSound);

    mGameState.fox->setPosition(tileCentre(2, 7));
    mGameState.fox->setVelocity({ 0.0f, 0.0f });

    resetWisps();
}

void Boss::initialise()
{
    mGameState.nextSceneID = NO_SCENE;
    mGameState.lanternsLit = 0;
    mVictoryTimer          = 0.0f;

    mGameState.jumpSound  = LoadSound("assets/jump.wav");
    mGameState.stompSound = LoadSound("assets/stomp.wav");
    mGameState.hurtSound  = LoadSound("assets/hurt.wav");
    mLanternSound         = LoadSound("assets/lantern.wav");

    mGameState.map = new Map(
        LEVEL_WIDTH, LEVEL_HEIGHT,
        mLevelData,
        "assets/tileset.png",
        TILE_DIMENSION,
        6, 1,
        mOrigin
    );

    mGameState.fox  = createFox(tileCentre(2, 7));
    mGameState.gate = nullptr;

    mTree = new Entity(
        tileCentre(43, 5), { 240.0f, 300.0f }, "assets/shadow_tree.png", BLOCK
    );
    mTree->setColliderDimensions({ 120.0f, 290.0f });

    Vector2 lanternPositions[LANTERN_COUNT] = {
        { tileCentre(9, 7).x,  tileCentre(9, 7).y  - 18.0f },
        { tileCentre(23, 3).x, tileCentre(23, 3).y - 18.0f },
        { tileCentre(39, 7).x, tileCentre(39, 7).y - 18.0f }
    };

    for (int i = 0; i < LANTERN_COUNT; i++)
    {
        mLanterns[i] = new Entity(
            lanternPositions[i], { 72.0f, 96.0f }, "assets/lantern_off.png",
            BLOCK
        );

        mLitLanterns[i] = new Entity(
            lanternPositions[i], { 72.0f, 96.0f }, "assets/lantern_on.png",
            BLOCK
        );
        mLitLanterns[i]->deactivate();
    }

    mWispHomes[0] = tileCentre(4, 1);
    mWispHomes[1] = tileCentre(44, 1);

    for (int i = 0; i < WISP_COUNT; i++)
    {
        Entity *wisp = createWisp(mWispHomes[i]);
        wisp->setLerpFactor(BASE_LERP_FACTOR);

        mGameState.enemies.push_back(wisp);
    }
}

void Boss::update(float deltaTime)
{
    if (mGameState.nextSceneID != NO_SCENE) return;

    mGameState.fox->update(deltaTime, nullptr, mGameState.map, nullptr, 0);

    if (mGameState.lanternsLit == LANTERN_COUNT)
    {
        mVictoryTimer += deltaTime;

        if (mVictoryTimer >= VICTORY_DELAY) mGameState.nextSceneID = WIN;

        return;
    }

    for (Entity *wisp : mGameState.enemies)
        wisp->update(deltaTime, mGameState.fox, nullptr, nullptr, 0);

    for (int i = 0; i < LANTERN_COUNT; i++)
    {
        if (!mGameState.fox->isColliding(mLanterns[i])) continue;

        mLanterns[i]->deactivate();
        mLitLanterns[i]->activate();
        mGameState.lanternsLit++;
        PlaySound(mLanternSound);

        for (Entity *wisp : mGameState.enemies)
            wisp->setLerpFactor(
                BASE_LERP_FACTOR + LERP_FACTOR_STEP * mGameState.lanternsLit
            );
    }

    if (mGameState.lanternsLit == LANTERN_COUNT)
    {
        mTree->deactivate();

        for (Entity *wisp : mGameState.enemies) wisp->deactivate();

        return;
    }

    if (mGameState.fox->isColliding(mTree) ||
        mGameState.fox->getPosition().y > FALL_THRESHOLD)
    {
        loseLife();
        return;
    }

    for (Entity *wisp : mGameState.enemies)
    {
        if (mGameState.fox->isColliding(wisp))
        {
            loseLife();
            return;
        }
    }
}

void Boss::render()
{
    mGameState.map->render();
    mTree->render();

    for (int i = 0; i < LANTERN_COUNT; i++)
    {
        mLanterns[i]->render();
        mLitLanterns[i]->render();
    }

    for (Entity *wisp : mGameState.enemies) wisp->render();

    mGameState.fox->render();
}

void Boss::shutdown()
{
    delete mGameState.fox;
    mGameState.fox = nullptr;
    delete mGameState.map;
    mGameState.map = nullptr;
    delete mTree;
    mTree = nullptr;

    for (int i = 0; i < LANTERN_COUNT; i++)
    {
        delete mLanterns[i];
        mLanterns[i] = nullptr;
        delete mLitLanterns[i];
        mLitLanterns[i] = nullptr;
    }

    for (Entity *wisp : mGameState.enemies) delete wisp;
    mGameState.enemies.clear();

    UnloadSound(mGameState.jumpSound);
    mGameState.jumpSound = {};
    UnloadSound(mGameState.stompSound);
    mGameState.stompSound = {};
    UnloadSound(mGameState.hurtSound);
    mGameState.hurtSound = {};
    UnloadSound(mLanternSound);
    mLanternSound = {};
}
