#ifndef CHARACTERS_H
#define CHARACTERS_H

#include "Entity.h"

constexpr float ACCELERATION_OF_GRAVITY = 981.0f;

Entity *createFox(Vector2 position);
Entity *createMushroom(Vector2 position, float patrolMinX, float patrolMaxX);
Entity *createWolf(Vector2 position);
Entity *createBat(Vector2 position, float patrolMinX, float patrolMaxX);
Entity *createWisp(Vector2 position);

#endif
