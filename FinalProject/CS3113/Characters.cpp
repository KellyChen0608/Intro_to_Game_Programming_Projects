#include "Characters.h"

const std::map<Direction, std::vector<int>> WALK_ATLAS = {
    { DOWN,  {  0,  1,  2,  3 } },
    { LEFT,  {  4,  5,  6,  7 } },
    { RIGHT, {  8,  9, 10, 11 } },
    { UP,    { 12, 13, 14, 15 } },
};

const std::map<Direction, std::vector<int>> COLOUR_ATLAS = {
    { LEFT,  {  0,  1,  2,  3 } },
    { UP,    {  4,  5,  6,  7 } },
    { RIGHT, {  8,  9, 10, 11 } },
    { DOWN,  { 12, 13, 14, 15 } },
};

constexpr int COLOUR_COUNT = 4;

Entity *createHero(Vector2 position)
{
    Entity *hero = new Entity(
        position, { 48.0f, 48.0f }, "assets/hero.png", ATLAS, { 4, 4 },
        WALK_ATLAS, PLAYER
    );

    hero->setSpeed(170);
    hero->setFrameSpeed(9);
    hero->setColliderDimensions({ 22.0f, 26.0f });

    return hero;
}

Entity *createGuard(Vector2 position, std::vector<Vector2> waypoints)
{
    Entity *guard = new Entity(
        position, { 48.0f, 48.0f }, "assets/guard.png", ATLAS, { 4, 4 },
        WALK_ATLAS, NPC
    );

    guard->setAIType(PATROLLER);
    guard->setAIState(WALKING);
    guard->setSpeeds(62, 135);
    guard->setFrameSpeed(6);
    guard->setColliderDimensions({ 26.0f, 30.0f });
    guard->setWaypoints(waypoints);

    return guard;
}

Entity *createDrainer(Vector2 position, std::vector<Vector2> waypoints)
{
    Entity *drainer = new Entity(
        position, { 48.0f, 48.0f }, "assets/drainer.png", ATLAS, { 4, 4 },
        WALK_ATLAS, NPC
    );

    drainer->setAIType(DRAINER);
    drainer->setAIState(WALKING);
    drainer->setSpeeds(58, 88);
    drainer->setFrameSpeed(10);
    drainer->setColliderDimensions({ 30.0f, 30.0f });
    drainer->setWaypoints(waypoints);

    return drainer;
}

Entity *createWisp(Vector2 position, int colourIndex)
{
    Entity *wisp = new Entity(
        position, { 48.0f, 48.0f }, "assets/wisp.png", ATLAS, { 4, 4 },
        COLOUR_ATLAS, NPC
    );

    wisp->setAIType(WISP);
    wisp->setAIState(IDLE);
    wisp->setDirection(static_cast<Direction>(colourIndex % COLOUR_COUNT));
    wisp->setFrameSpeed(7);
    wisp->setLerpFactor(2.4f);
    wisp->setHome(position);
    wisp->setColliderDimensions({ 20.0f, 20.0f });

    return wisp;
}

Entity *createMannequin(Vector2 position)
{
    Entity *mannequin = new Entity(
        position, { 48.0f, 48.0f }, "assets/mannequin.png", ATLAS, { 4, 4 },
        WALK_ATLAS, NPC
    );

    mannequin->setAIType(MANNEQUIN);
    mannequin->setAIState(FOLLOWING);
    mannequin->setSpeeds(56, 56);
    mannequin->setFrameSpeed(5);
    mannequin->setColliderDimensions({ 22.0f, 28.0f });

    return mannequin;
}
