#include "Scene.h"

Scene::Scene() : mGameState{}, mOrigin{} {}

Scene::Scene(Vector2 origin, const char *bgHexCode)
    : mGameState{}, mOrigin{ origin }, mBGColourHexCode{ bgHexCode }
{}

Vector2 Scene::tileCentre(int column, int row) const
{
    float tileSize = mGameState.map->getTileSize();

    return {
        mGameState.map->getLeftBoundary() + (column + 0.5f) * tileSize,
        mGameState.map->getTopBoundary()  + (row    + 0.5f) * tileSize
    };
}
