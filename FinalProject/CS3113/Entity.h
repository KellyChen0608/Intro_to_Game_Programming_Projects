#ifndef ENTITY_H
#define ENTITY_H

#include "Map.h"

enum Direction    { LEFT, UP, RIGHT, DOWN               }; // For walking
enum EntityStatus { ACTIVE, INACTIVE                    };
enum EntityType   { PLAYER, NPC, PROP, EMPTY            };
enum AIType       { PATROLLER, DRAINER, WISP, MANNEQUIN };
enum AIState      { IDLE, WALKING, FOLLOWING, FROZEN    };

class Entity
{
private:
    Vector2 mPosition;
    Vector2 mMovement;
    Vector2 mVelocity;

    Vector2 mScale;
    Vector2 mColliderDimensions;

    Texture2D   mTexture;
    TextureType mTextureType;
    Vector2     mSpriteSheetDimensions;

    std::map<Direction, std::vector<int>> mAnimationAtlas;
    std::vector<int>                      mAnimationIndices;
    Direction                             mDirection;
    int                                   mFrameSpeed;

    int   mCurrentFrameIndex = 0;
    float mAnimationTime     = 0.0f;

    int   mSpeed;
    float mAngle;
    Color mTint = WHITE;

    bool mIsCollidingTop    = false;
    bool mIsCollidingBottom = false;
    bool mIsCollidingRight  = false;
    bool mIsCollidingLeft   = false;

    EntityStatus mEntityStatus = ACTIVE;
    EntityType   mEntityType;

    AIType  mAIType;
    AIState mAIState;

    std::vector<Vector2> mWaypoints;
    int                  mWaypointIndex = 0;

    Vector2 mTarget     = { 0.0f, 0.0f };
    Vector2 mHome       = { 0.0f, 0.0f };
    bool    mHasTarget  = false;
    bool    mIsLit      = false;
    int     mWalkSpeed  = DEFAULT_SPEED;
    int     mChaseSpeed = DEFAULT_SPEED;
    float   mLerpFactor = 1.0f;
    float   mAlertTimer = 0.0f;
    float   mReactionTimer = 0.0f;
    float   mHoverTimer = 0.0f;

    void checkCollisionY(Map *map);
    void checkCollisionX(Map *map);

    void resetColliderFlags()
    {
        mIsCollidingTop    = false;
        mIsCollidingBottom = false;
        mIsCollidingRight  = false;
        mIsCollidingLeft   = false;
    }

    void animate(float deltaTime);
    void moveTowards(Vector2 target, Map *map);

    void AIActivate(Entity *target, Map *map, float deltaTime);
    void AIPatrol(Map *map);
    void AIGuard(Entity *target, Map *map, float deltaTime);
    void AIDrain(Map *map);
    void AIFloat(float deltaTime);
    void AIStalk(Entity *target, Map *map);

public:
    static constexpr int   DEFAULT_SIZE        = 48;
    static constexpr int   DEFAULT_SPEED       = 200;
    static constexpr int   DEFAULT_FRAME_SPEED = 8;
    static constexpr float PROBE_INSET         = 3.0f;
    static constexpr float ARRIVE_DISTANCE     = 4.0f;
    static constexpr float WAYPOINT_RADIUS     = 10.0f;
    static constexpr float NOTICE_RANGE        = 80.0f;
    static constexpr float SIGHT_RANGE         = 250.0f;
    static constexpr float GIVE_UP_TIME        = 2.0f;
    static constexpr float REACTION_TIME       = 0.45f;
    static constexpr float HOVER_HEIGHT        = 4.0f;
    static constexpr float HOVER_FREQUENCY     = 3.0f;

    Entity();
    Entity(
        Vector2     position,
        Vector2     scale,
        const char *textureFilepath,
        EntityType  entityType
    );
    Entity(
        Vector2                               position,
        Vector2                               scale,
        const char                           *textureFilepath,
        TextureType                           textureType,
        Vector2                               spriteSheetDimensions,
        std::map<Direction, std::vector<int>> animationAtlas,
        EntityType                            entityType
    );
    ~Entity();

    void update(float deltaTime, Entity *player, Map *map);
    void render();
    bool isColliding(Entity *other) const;
    void normaliseMovement() { Normalise(&mMovement); }
    void lookAt(Vector2 direction);

    void activate()   { mEntityStatus = ACTIVE;   }
    void deactivate() { mEntityStatus = INACTIVE; }
    void displayCollider();

    bool isActive() { return mEntityStatus == ACTIVE; }

    void moveUp()    { mMovement.y = -1; mDirection = UP;    }
    void moveDown()  { mMovement.y =  1; mDirection = DOWN;  }
    void moveLeft()  { mMovement.x = -1; mDirection = LEFT;  }
    void moveRight() { mMovement.x =  1; mDirection = RIGHT; }

    void resetMovement() { mMovement = { 0.0f, 0.0f }; }

    Vector2     getPosition()              const { return mPosition;              }
    Vector2     getMovement()              const { return mMovement;              }
    Vector2     getVelocity()              const { return mVelocity;              }
    Vector2     getScale()                 const { return mScale;                 }
    Vector2     getColliderDimensions()    const { return mColliderDimensions;    }
    Vector2     getSpriteSheetDimensions() const { return mSpriteSheetDimensions; }
    Texture2D   getTexture()               const { return mTexture;               }
    TextureType getTextureType()           const { return mTextureType;           }
    Direction   getDirection()             const { return mDirection;             }
    int         getFrameSpeed()            const { return mFrameSpeed;            }
    int         getSpeed()                 const { return mSpeed;                 }
    float       getAngle()                 const { return mAngle;                 }
    EntityType  getEntityType()            const { return mEntityType;            }
    AIType      getAIType()                const { return mAIType;                }
    AIState     getAIState()               const { return mAIState;               }
    bool        isLit()                    const { return mIsLit;                 }

    bool isCollidingTop()    const { return mIsCollidingTop;    }
    bool isCollidingBottom() const { return mIsCollidingBottom; }
    bool isCollidingLeft()   const { return mIsCollidingLeft;   }
    bool isCollidingRight()  const { return mIsCollidingRight;  }

    std::map<Direction, std::vector<int>> getAnimationAtlas() const { return mAnimationAtlas; }

    void setPosition(Vector2 newPosition)
        { mPosition = newPosition;                 }
    void setMovement(Vector2 newMovement)
        { mMovement = newMovement;                 }
    void setScale(Vector2 newScale)
        { mScale = newScale;                       }
    void setColliderDimensions(Vector2 newDimensions)
        { mColliderDimensions = newDimensions;     }
    void setSpriteSheetDimensions(Vector2 newDimensions)
        { mSpriteSheetDimensions = newDimensions;  }
    void setSpeed(int newSpeed)
        { mSpeed = newSpeed;                       }
    void setFrameSpeed(int newSpeed)
        { mFrameSpeed = newSpeed;                  }
    void setAngle(float newAngle)
        { mAngle = newAngle;                       }
    void setTint(Color newTint)
        { mTint = newTint;                         }
    void setEntityType(EntityType entityType)
        { mEntityType = entityType;                }
    void setAIState(AIState newState)
        { mAIState = newState;                     }
    void setAIType(AIType newType)
        { mAIType = newType;                       }
    void setLit(bool isLit)
        { mIsLit = isLit;                          }
    void setLerpFactor(float newLerpFactor)
        { mLerpFactor = newLerpFactor;             }
    void setHome(Vector2 newHome)
        { mHome = newHome;                         }
    void setWaypoints(std::vector<Vector2> newWaypoints)
        { mWaypoints = newWaypoints;               }
    void setSpeeds(int walkSpeed, int chaseSpeed)
        { mWalkSpeed = walkSpeed; mChaseSpeed = chaseSpeed; mSpeed = walkSpeed; }
    void setTarget(Vector2 newTarget)
        { mTarget = newTarget; mHasTarget = true;  }
    void clearTarget()
        { mHasTarget = false;                      }
    void setDirection(Direction newDirection)
    {
        mDirection = newDirection;

        if (mTextureType == ATLAS)
            mAnimationIndices = mAnimationAtlas.at(mDirection);
    }
};

#endif // ENTITY_H
