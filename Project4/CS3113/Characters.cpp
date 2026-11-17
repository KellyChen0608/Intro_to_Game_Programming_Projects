#include "Characters.h"

Entity *createFox(Vector2 position)
{
    std::map<Direction, std::vector<int>> animationAtlas = {
        { RIGHT, { 0, 1, 2, 3,  4,  5 } },
        { LEFT,  { 6, 7, 8, 9, 10, 11 } },
    };

    Entity *fox = new Entity(
        position, { 72.0f, 72.0f }, "assets/fox.png", ATLAS, { 2, 6 },
        animationAtlas, PLAYER
    );

    fox->setJumpingPower(560.0f);
    fox->setSpeed(220);
    fox->setColliderDimensions({ 30.0f, 54.0f });
    fox->setAcceleration({ 0.0f, ACCELERATION_OF_GRAVITY });

    return fox;
}

Entity *createMushroom(Vector2 position, float patrolMinX, float patrolMaxX)
{
    std::map<Direction, std::vector<int>> animationAtlas = {
        { RIGHT, { 0, 1, 2, 3 } },
        { LEFT,  { 4, 5, 6, 7 } },
    };

    Entity *mushroom = new Entity(
        position, { 72.0f, 72.0f }, "assets/mushroom.png", ATLAS, { 2, 4 },
        animationAtlas, NPC
    );

    mushroom->setAIType(WANDERER);
    mushroom->setSpeed(80);
    mushroom->setFrameSpeed(6);
    mushroom->setColliderDimensions({ 44.0f, 52.0f });
    mushroom->setAcceleration({ 0.0f, ACCELERATION_OF_GRAVITY });
    mushroom->setPatrolBounds(patrolMinX, patrolMaxX);

    return mushroom;
}

Entity *createWolf(Vector2 position)
{
    std::map<Direction, std::vector<int>> animationAtlas = {
        { RIGHT, { 0, 1, 2, 3 } },
        { LEFT,  { 4, 5, 6, 7 } },
    };

    Entity *wolf = new Entity(
        position, { 76.0f, 76.0f }, "assets/wolf.png", ATLAS, { 2, 4 },
        animationAtlas, NPC
    );

    wolf->setAIType(FOLLOWER);
    wolf->setAIState(IDLE);
    wolf->setDirection(LEFT);
    wolf->setSpeed(140);
    wolf->setFrameSpeed(8);
    wolf->setColliderDimensions({ 52.0f, 57.0f });
    wolf->setAcceleration({ 0.0f, ACCELERATION_OF_GRAVITY });

    return wolf;
}

Entity *createBat(Vector2 position, float patrolMinX, float patrolMaxX)
{
    std::map<Direction, std::vector<int>> animationAtlas = {
        { RIGHT, { 0, 1, 2, 3 } },
        { LEFT,  { 4, 5, 6, 7 } },
    };

    Entity *bat = new Entity(
        position, { 72.0f, 72.0f }, "assets/bat.png", ATLAS, { 2, 4 },
        animationAtlas, NPC
    );

    bat->setAIType(FLYER);
    bat->setSpeed(110);
    bat->setFrameSpeed(8);
    bat->setColliderDimensions({ 36.0f, 36.0f });
    bat->setPatrolBounds(patrolMinX, patrolMaxX);

    return bat;
}

Entity *createWisp(Vector2 position)
{
    std::map<Direction, std::vector<int>> animationAtlas = {
        { RIGHT, { 0, 1, 2, 3 } },
        { LEFT,  { 4, 5, 6, 7 } },
    };

    Entity *wisp = new Entity(
        position, { 64.0f, 64.0f }, "assets/wisp.png", ATLAS, { 2, 4 },
        animationAtlas, NPC
    );

    wisp->setAIType(LERPER);
    wisp->setAIState(IDLE);
    wisp->setFrameSpeed(8);
    wisp->setColliderDimensions({ 26.0f, 40.0f });

    return wisp;
}
