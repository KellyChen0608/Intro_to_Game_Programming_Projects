#include "Entity.h"

Entity::Entity() :
    mPosition{ 0.0f, 0.0f }, mMovement{ 0.0f, 0.0f },
    mVelocity{ 0.0f, 0.0f }, mScale{ DEFAULT_SIZE, DEFAULT_SIZE },
    mColliderDimensions{ DEFAULT_SIZE, DEFAULT_SIZE },
    mTexture{}, mTextureType{ SINGLE }, mSpriteSheetDimensions{},
    mAnimationAtlas{}, mAnimationIndices{}, mDirection{ DOWN },
    mFrameSpeed{ 0 }, mSpeed{ DEFAULT_SPEED }, mAngle{ 0.0f },
    mEntityType{ EMPTY }, mAIType{ PATROLLER }, mAIState{ IDLE } {}

Entity::Entity(
    Vector2     position,
    Vector2     scale,
    const char *textureFilepath,
    EntityType  entityType
) :
    mPosition{ position }, mMovement{ 0.0f, 0.0f },
    mVelocity{ 0.0f, 0.0f }, mScale{ scale }, mColliderDimensions{ scale },
    mTexture{ LoadTexture(textureFilepath) }, mTextureType{ SINGLE },
    mSpriteSheetDimensions{}, mAnimationAtlas{}, mAnimationIndices{},
    mDirection{ DOWN }, mFrameSpeed{ 0 }, mSpeed{ DEFAULT_SPEED },
    mAngle{ 0.0f }, mEntityType{ entityType }, mAIType{ PATROLLER },
    mAIState{ IDLE } {}

Entity::Entity(
    Vector2                               position,
    Vector2                               scale,
    const char                           *textureFilepath,
    TextureType                           textureType,
    Vector2                               spriteSheetDimensions,
    std::map<Direction, std::vector<int>> animationAtlas,
    EntityType                            entityType
) :
    mPosition{ position }, mMovement{ 0.0f, 0.0f },
    mVelocity{ 0.0f, 0.0f }, mScale{ scale }, mColliderDimensions{ scale },
    mTexture{ LoadTexture(textureFilepath) }, mTextureType{ textureType },
    mSpriteSheetDimensions{ spriteSheetDimensions },
    mAnimationAtlas{ animationAtlas },
    mAnimationIndices{ animationAtlas.at(DOWN) }, mDirection{ DOWN },
    mFrameSpeed{ DEFAULT_FRAME_SPEED }, mSpeed{ DEFAULT_SPEED },
    mAngle{ 0.0f }, mEntityType{ entityType }, mAIType{ PATROLLER },
    mAIState{ IDLE } {}

Entity::~Entity() { UnloadTexture(mTexture); }

void Entity::checkCollisionY(Map *map)
{
    if (map == nullptr) return;

    float halfWidth  = mColliderDimensions.x / 2.0f - PROBE_INSET;
    float halfHeight = mColliderDimensions.y / 2.0f;

    Vector2 topCentreProbe    = { mPosition.x,             mPosition.y - halfHeight };
    Vector2 topLeftProbe      = { mPosition.x - halfWidth, mPosition.y - halfHeight };
    Vector2 topRightProbe     = { mPosition.x + halfWidth, mPosition.y - halfHeight };
    Vector2 bottomCentreProbe = { mPosition.x,             mPosition.y + halfHeight };
    Vector2 bottomLeftProbe   = { mPosition.x - halfWidth, mPosition.y + halfHeight };
    Vector2 bottomRightProbe  = { mPosition.x + halfWidth, mPosition.y + halfHeight };

    float xOverlap = 0.0f;
    float yOverlap = 0.0f;

    if (mVelocity.y < 0.0f &&
        (map->isSolidTileAt(topCentreProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(topLeftProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(topRightProbe, &xOverlap, &yOverlap)))
    {
        mPosition.y     += yOverlap + 0.01f;
        mVelocity.y      = 0.0f;
        mIsCollidingTop  = true;
    }

    if (mVelocity.y > 0.0f &&
        (map->isSolidTileAt(bottomCentreProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(bottomLeftProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(bottomRightProbe, &xOverlap, &yOverlap)))
    {
        mPosition.y        -= yOverlap + 0.01f;
        mVelocity.y         = 0.0f;
        mIsCollidingBottom  = true;
    }
}

void Entity::checkCollisionX(Map *map)
{
    if (map == nullptr) return;

    float halfWidth  = mColliderDimensions.x / 2.0f;
    float halfHeight = mColliderDimensions.y / 2.0f - PROBE_INSET;

    Vector2 leftCentreProbe  = { mPosition.x - halfWidth, mPosition.y              };
    Vector2 leftTopProbe     = { mPosition.x - halfWidth, mPosition.y - halfHeight };
    Vector2 leftBottomProbe  = { mPosition.x - halfWidth, mPosition.y + halfHeight };
    Vector2 rightCentreProbe = { mPosition.x + halfWidth, mPosition.y              };
    Vector2 rightTopProbe    = { mPosition.x + halfWidth, mPosition.y - halfHeight };
    Vector2 rightBottomProbe = { mPosition.x + halfWidth, mPosition.y + halfHeight };

    float xOverlap = 0.0f;
    float yOverlap = 0.0f;

    if (mVelocity.x > 0.0f &&
        (map->isSolidTileAt(rightCentreProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(rightTopProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(rightBottomProbe, &xOverlap, &yOverlap)))
    {
        mPosition.x       -= xOverlap + 0.01f;
        mVelocity.x        = 0.0f;
        mIsCollidingRight  = true;
    }

    if (mVelocity.x < 0.0f &&
        (map->isSolidTileAt(leftCentreProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(leftTopProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(leftBottomProbe, &xOverlap, &yOverlap)))
    {
        mPosition.x      += xOverlap + 0.01f;
        mVelocity.x       = 0.0f;
        mIsCollidingLeft  = true;
    }
}

bool Entity::isColliding(Entity *other) const
{
    if (!other->isActive() || other == this) return false;

    float xDistance = fabs(mPosition.x - other->getPosition().x) -
        ((mColliderDimensions.x + other->getColliderDimensions().x) / 2.0f);
    float yDistance = fabs(mPosition.y - other->getPosition().y) -
        ((mColliderDimensions.y + other->getColliderDimensions().y) / 2.0f);

    return xDistance < 0.0f && yDistance < 0.0f;
}

void Entity::animate(float deltaTime)
{
    mAnimationIndices = mAnimationAtlas.at(mDirection);

    mAnimationTime += deltaTime;
    float secondsPerFrame = 1.0f / mFrameSpeed;

    if (mAnimationTime >= secondsPerFrame)
    {
        mAnimationTime = 0.0f;

        mCurrentFrameIndex++;
        mCurrentFrameIndex %= mAnimationIndices.size();
    }
}

void Entity::displayCollider()
{
    Rectangle colliderBox = {
        mPosition.x - mColliderDimensions.x / 2.0f,
        mPosition.y - mColliderDimensions.y / 2.0f,
        mColliderDimensions.x,
        mColliderDimensions.y
    };

    DrawRectangleLines(
        colliderBox.x,
        colliderBox.y,
        colliderBox.width,
        colliderBox.height,
        GREEN
    );
}

void Entity::lookAt(Vector2 direction)
{
    if (fabs(direction.x) > fabs(direction.y))
        setDirection(direction.x < 0.0f ? LEFT : RIGHT);
    else
        setDirection(direction.y < 0.0f ? UP : DOWN);
}

void Entity::moveTowards(Vector2 target, Map *map)
{
    Vector2 step = target;

    if (map != nullptr)
    {
        Vector2 toTarget = Vector2Subtract(target, mPosition);
        float   distance = GetLength(toTarget);
        bool    isDirect = false;

        if (distance > 0.0f)
        {
            Vector2 side = Vector2Scale(
                { -toTarget.y / distance, toTarget.x / distance },
                mColliderDimensions.x / 2.0f
            );

            isDirect =
                map->hasLineOfSight(mPosition, target) &&
                map->hasLineOfSight(
                    Vector2Add(mPosition, side), Vector2Add(target, side)
                ) &&
                map->hasLineOfSight(
                    Vector2Subtract(mPosition, side),
                    Vector2Subtract(target, side)
                );
        }

        if (!isDirect) step = map->getNextStep(mPosition, target);
    }

    Vector2 direction = Vector2Subtract(step, mPosition);

    if (GetLength(direction) < ARRIVE_DISTANCE)
    {
        resetMovement();
        return;
    }

    Normalise(&direction);

    mMovement = direction;
    lookAt(direction);
}

void Entity::AIPatrol(Map *map)
{
    if (mWaypoints.empty())
    {
        resetMovement();
        return;
    }

    if (Vector2Distance(mPosition, mWaypoints[mWaypointIndex]) < WAYPOINT_RADIUS)
        mWaypointIndex = (mWaypointIndex + 1) % mWaypoints.size();

    moveTowards(mWaypoints[mWaypointIndex], map);
}

void Entity::AIGuard(Entity *target, Map *map, float deltaTime)
{
    Vector2 targetPosition = target->getPosition();
    float   distance       = Vector2Distance(mPosition, targetPosition);
    bool    canSee         = map->hasLineOfSight(mPosition, targetPosition);
    bool    hasNoticed     = mIsLit || (canSee && distance < NOTICE_RANGE);

    switch (mAIState)
    {
    case IDLE:
    case WALKING:
        mSpeed = mWalkSpeed;
        AIPatrol(map);

        if (hasNoticed)
        {
            mAIState       = FOLLOWING;
            mAlertTimer    = 0.0f;
            mReactionTimer = REACTION_TIME;
            resetMovement();
        }
        break;
    case FOLLOWING:
        mSpeed = mChaseSpeed;

        if (mReactionTimer > 0.0f)
        {
            mReactionTimer -= deltaTime;
            resetMovement();
            lookAt(Vector2Subtract(targetPosition, mPosition));
        }
        else moveTowards(targetPosition, map);

        if (hasNoticed || (canSee && distance < SIGHT_RANGE)) mAlertTimer = 0.0f;
        else mAlertTimer += deltaTime;

        if (mAlertTimer > GIVE_UP_TIME) mAIState = WALKING;
        break;
    default:
        break;
    }
}

void Entity::AIDrain(Map *map)
{
    if (mHasTarget)
    {
        mAIState = FOLLOWING;
        mSpeed   = mChaseSpeed;
        moveTowards(mTarget, map);
    }
    else
    {
        mAIState = WALKING;
        mSpeed   = mWalkSpeed;
        AIPatrol(map);
    }
}

void Entity::AIFloat(float deltaTime)
{
    mHoverTimer += deltaTime;

    switch (mAIState)
    {
    case IDLE:
        mPosition = {
            mHome.x,
            mHome.y + HOVER_HEIGHT * sinf(mHoverTimer * HOVER_FREQUENCY)
        };

        if (mIsLit) mAIState = FOLLOWING;
        break;
    case FOLLOWING:
        if (mHasTarget)
        {
            mPosition.x += (mTarget.x - mPosition.x) * mLerpFactor * deltaTime;
            mPosition.y += (mTarget.y - mPosition.y) * mLerpFactor * deltaTime;
        }
        break;
    default:
        break;
    }
}

void Entity::AIStalk(Entity *target, Map *map)
{
    if (mIsLit)
    {
        mAIState = FROZEN;
        resetMovement();
        return;
    }

    mAIState = FOLLOWING;
    mSpeed   = mChaseSpeed;
    moveTowards(target->getPosition(), map);
}

void Entity::AIActivate(Entity *target, Map *map, float deltaTime)
{
    switch (mAIType)
    {
    case PATROLLER:
        AIGuard(target, map, deltaTime);
        break;
    case DRAINER:
        AIDrain(map);
        break;
    case WISP:
        AIFloat(deltaTime);
        break;
    case MANNEQUIN:
        AIStalk(target, map);
        break;
    default:
        break;
    }
}

void Entity::update(float deltaTime, Entity *player, Map *map)
{
    if (mEntityStatus == INACTIVE) return;

    if (mEntityType == NPC) AIActivate(player, map, deltaTime);

    resetColliderFlags();

    if (mEntityType == NPC && mAIType == WISP)
    {
        animate(deltaTime);
        return;
    }

    mVelocity = Vector2Scale(mMovement, static_cast<float>(mSpeed));

    mPosition.x += mVelocity.x * deltaTime;
    checkCollisionX(map);

    mPosition.y += mVelocity.y * deltaTime;
    checkCollisionY(map);

    if (mTextureType == ATLAS)
    {
        mAnimationIndices = mAnimationAtlas.at(mDirection);

        if (GetLength(mMovement) != 0.0f) animate(deltaTime);
        else                              mCurrentFrameIndex = 0;
    }
}

void Entity::render()
{
    if (mEntityStatus == INACTIVE) return;

    Rectangle textureArea;

    switch (mTextureType)
    {
    case SINGLE:
        textureArea = {
            0.0f, 0.0f,
            static_cast<float>(mTexture.width),
            static_cast<float>(mTexture.height)
        };
        break;
    case ATLAS:
        textureArea = getUVRectangle(
            &mTexture,
            mAnimationIndices[mCurrentFrameIndex],
            mSpriteSheetDimensions.x,
            mSpriteSheetDimensions.y
        );
        break;
    default:
        break;
    }

    Rectangle destinationArea = {
        mPosition.x,
        mPosition.y,
        static_cast<float>(mScale.x),
        static_cast<float>(mScale.y)
    };

    Vector2 originOffset = {
        static_cast<float>(mScale.x) / 2.0f,
        static_cast<float>(mScale.y) / 2.0f
    };

    DrawTexturePro(
        mTexture,
        textureArea, destinationArea, originOffset,
        mAngle, mTint
    );
}
