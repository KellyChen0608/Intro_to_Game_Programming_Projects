#ifndef LEVEL_H
#define LEVEL_H

#include "Characters.h"
#include "Scene.h"

class Level : public Scene
{
protected:
    Entity   *mLitLamp;
    Texture2D mLampGlow;
    Texture2D mRedLight;

    float   mDeathTimer;
    float   mStepTimer;
    float   mBeaconTimer;
    bool    mIsLampLit;
    SceneID mFollowingSceneID;

    Vector2 tileCentre(int column, int row) const;
    Vector2 getLampBase() const;
    Vector2 getLampBulb() const;

    void loadLevel(
        const char   *musicFilepath,
        unsigned int *levelData,
        int           columns,
        int           rows,
        int           heroColumn,
        int           heroRow,
        int           lampColumn,
        int           lampRow
    );
    void unloadLevel();

    bool isInCone(Vector2 point) const;
    bool isInLight(Vector2 point) const;

    void updatePlayer(float deltaTime);
    void startDeath();
    bool updateDeath(float deltaTime);
    void lightLamp();
    bool updatePulse(float deltaTime);

    void renderLevel();
    void renderLampGlow();
    void drawGlow(Texture2D texture, Vector2 centre, float size, Color tint);

public:
    static constexpr int TILESET_COLUMNS  = 8,
                         TILESET_ROWS     = 2,
                         FIRST_SOLID_TILE = 7;

    static constexpr float TILE_DIMENSION  = 48.0f,
                           LIGHT_RANGE     = 340.0f,
                           CONE_COSINE     = 0.82f,
                           MUSIC_VOLUME    = 0.5f,
                           STEP_INTERVAL   = 0.32f,
                           DEATH_DURATION  = 1.7f,
                           PULSE_SPEED     = 520.0f,
                           PULSE_LIMIT     = 1900.0f,
                           LAMP_LIFT       = 30.0f,
                           BULB_LIFT       = 56.0f,
                           LAMP_GLOW_SIZE  = 288.0f,
                           RED_LIGHT_SIZE  = 26.0f,
                           HEAD_OFFSET     = 19.0f,
                           BEACON_SIZE     = 130.0f,
                           BEACON_SPEED    = 3.0f,
                           BEACON_DIMMEST  = 0.22f,
                           BEACON_RANGE    = 0.38f;

    Level();
    Level(Vector2 origin, const char *bgHexCode);
};

#endif // LEVEL_H
