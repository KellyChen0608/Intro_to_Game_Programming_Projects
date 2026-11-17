#ifndef SCENE_H
#define SCENE_H

#include "Entity.h"

struct GameState
{
    Entity *fox;
    Map    *map;
    Entity *gate;

    std::vector<Entity *> enemies;

    Sound jumpSound;
    Sound stompSound;
    Sound hurtSound;

    int lives;
    int lanternsLit;

    SceneID nextSceneID;
};

class Scene
{
protected:
    GameState   mGameState;
    Vector2     mOrigin;
    const char *mBGColourHexCode = "#000000";

    Vector2 tileCentre(int column, int row) const;

public:
    Scene();
    Scene(Vector2 origin, const char *bgHexCode);
    virtual ~Scene() {}

    virtual void initialise() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    virtual void shutdown() = 0;

    GameState   getState()           const { return mGameState;        }
    Vector2     getOrigin()          const { return mOrigin;           }
    const char *getBGColourHexCode() const { return mBGColourHexCode; }

    void setLives(int lives) { mGameState.lives = lives; }
};

#endif // SCENE_H
