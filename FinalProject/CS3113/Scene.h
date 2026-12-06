#ifndef SCENE_H
#define SCENE_H

#include "Entity.h"

struct GameState
{
    Entity *player;
    Map    *map;
    Entity *lamp;

    std::vector<Entity *> enemies;
    std::vector<Entity *> wisps;

    Music bgm;
    Sound stepSound;
    Sound clickSound;
    Sound deathSound;
    Sound lampSound;

    Vector2 lightDirection;
    bool    lightOn;

    int   lives;
    int   lampsLit;
    float lampCharge;
    float pulseRadius;
    bool  isDying;

    int wispsDelivered;
    int wispsLost;

    SceneID nextSceneID;
};

class Scene
{
protected:
    GameState   mGameState;
    Vector2     mOrigin;
    const char *mBGColourHexCode = "#000000";

public:
    Scene();
    Scene(Vector2 origin, const char *bgHexCode);
    virtual ~Scene() {}

    virtual void initialise() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    virtual void renderGlow() {}
    virtual void advance() {}
    virtual void shutdown() = 0;

    GameState   getState()           const { return mGameState;       }
    Vector2     getOrigin()          const { return mOrigin;          }
    const char *getBGColourHexCode() const { return mBGColourHexCode; }

    void setLives(int lives)                  { mGameState.lives = lives;              }
    void setLampsLit(int lampsLit)            { mGameState.lampsLit = lampsLit;        }
    void setLightDirection(Vector2 direction) { mGameState.lightDirection = direction; }
    void toggleLight()                        { mGameState.lightOn = !mGameState.lightOn; }
};

#endif // SCENE_H
