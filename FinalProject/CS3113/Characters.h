#ifndef CHARACTERS_H
#define CHARACTERS_H

#include "Entity.h"

Entity *createHero(Vector2 position);
Entity *createGuard(Vector2 position, std::vector<Vector2> waypoints);
Entity *createDrainer(Vector2 position, std::vector<Vector2> waypoints);
Entity *createWisp(Vector2 position, int colourIndex);
Entity *createMannequin(Vector2 position);

#endif
