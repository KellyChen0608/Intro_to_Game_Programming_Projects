#ifndef LEVELC_H
#define LEVELC_H

#include "Level.h"

class LevelC : public Level
{
private:
    static constexpr int LEVEL_WIDTH  = 25,
                         LEVEL_HEIGHT = 17;

    unsigned int mLevelData[LEVEL_WIDTH * LEVEL_HEIGHT] = {
        13,  7,  7,  7,  7,  7,  7,  7,  8,  7,  7,  9,  7,  8,  7,  7,  7,  7,  8,  7,  8,  7,  7,  8, 13,
        13,  1,  1,  1,  2,  1,  2,  2,  2,  5,  1,  2,  1,  5,  2,  1,  1,  1,  3,  1,  1,  1,  1,  1, 13,
        13,  1,  1,  1,  2,  1,  5,  2,  3,  1,  1,  2,  3,  2,  1,  2,  1,  2,  1,  1,  1,  2,  3,  1, 13,
        13,  2,  1,  1, 10, 10,  1,  2,  2,  1,  1,  1,  2,  1,  2,  3,  1,  3,  1, 10, 10,  1,  1,  1, 13,
        13,  1,  1,  1, 10, 10,  1,  1,  2,  1,  5,  2,  1,  1,  1,  1,  1,  1,  1, 10, 10,  5,  1,  1, 13,
        13,  2,  1,  1,  3,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  1,  1,  1,  3, 13,
        13,  1,  1,  1,  1,  1,  1,  1,  1,  1,  6,  1,  2,  1,  1,  2,  1,  1,  2,  1,  1,  1,  1,  1, 13,
        13,  1,  1,  2,  1,  2,  1,  1,  1,  2,  1,  1,  1,  1,  1,  2,  2,  1,  1,  2,  1,  2,  1,  1, 13,
        13,  1,  2,  1,  1,  1,  1,  1,  5,  1,  1,  5, 12,  2,  3,  1,  5,  5,  1,  2,  2,  1,  1,  1, 13,
        13,  1,  1,  1,  1,  1,  2,  1,  2,  1,  5,  2,  2,  1,  1,  2,  1,  1,  1,  1,  1,  5,  1,  1, 13,
        13,  1,  2,  1,  2,  1,  1,  1,  2,  1,  2,  5,  2,  2,  6,  1,  1,  2,  1,  1,  1,  1,  1,  1, 13,
        13,  2,  1,  1,  1,  1,  1,  3,  2,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  2,  1,  1, 13,
        13,  1,  1,  1, 10, 10,  2,  1,  2,  1,  1,  1,  1,  2,  1,  1,  1,  1,  1, 10, 10,  1,  1,  1, 13,
        13,  1,  2,  5, 10, 10,  1,  2,  2,  1,  1,  1,  2,  1,  2,  2,  1,  2,  1, 10, 10,  1,  1,  1, 13,
        13,  1,  2,  1,  1,  1,  2,  1,  1,  2,  1,  2,  1,  2,  5,  1,  2,  1,  2,  1,  2,  1,  2,  5, 13,
        13,  1,  1,  1,  2,  1,  1,  1,  1,  2,  1,  1,  1,  1,  1,  1,  1,  3,  1,  2,  1,  1,  2,  1, 13,
        13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13
    };

    Sound     mCreakSound;
    Sound     mHeartbeatSound;
    Texture2D mEyes;

    float mSpawnTimer;
    float mCreakTimer;
    float mHeartbeatTimer;

    void spawnMannequin();

public:
    static constexpr int MAX_MANNEQUINS = 8,
                         SPAWN_COUNT    = 8;

    static constexpr float CHARGE_RANGE     = 135.0f,
                           CHARGE_TIME      = 34.0f,
                           SPAWN_INTERVAL   = 9.0f,
                           MANNEQUIN_SPEED  = 54.0f,
                           SPEED_BONUS      = 30.0f,
                           CREAK_INTERVAL   = 1.3f,
                           HEARTBEAT_RANGE  = 380.0f,
                           HEARTBEAT_FAST   = 0.42f,
                           HEARTBEAT_SLOW   = 1.3f;

    LevelC();
    LevelC(Vector2 origin, const char *bgHexCode);
    ~LevelC();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void renderGlow() override;
    void shutdown() override;
};

#endif // LEVELC_H
