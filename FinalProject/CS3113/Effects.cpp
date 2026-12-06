#include "Effects.h"
#include <cstdlib>

const char *BLOOD_DARK_HEX  = "#6E0000";
const char *BLOOD_LIGHT_HEX = "#9C0606";

Effects::Effects(
    Vector2 origin,
    float   windowWidth,
    float   windowHeight
)
    : mAlpha{ SOLID },
      mEffectSpeed{ DEFAULT_SPEED },
      mOverlayWidth{ windowWidth },
      mOverlayHeight{ windowHeight },
      mCurrentEffect{ NONE },
      mOverlayColour{ BLACK },
      mOrigin{ origin },
      mMaxWindowDimensions{ windowWidth, windowHeight },
      mBloodTime{ 0.0f },
      mStreakLengths{}, mStreakSpeeds{}, mStreakDelays{},
      mSplatCentres{}, mSplatSizes{}, mSplatDelays{}
{}

float Effects::getRandom()
{
    return static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
}

void Effects::drawOverlay()
{
    float left = mOrigin.x - mOverlayWidth  / 2.0f;
    float top  = mOrigin.y - mOverlayHeight / 2.0f;

    DrawRectangle(left,
                  top,
                  mOverlayWidth,
                  mOverlayHeight,
                  Fade(mOverlayColour, mAlpha));
}

void Effects::startBlood()
{
    mBloodTime = 0.0f;

    for (int i = 0; i < STREAK_COUNT; i++)
    {
        mStreakLengths[i] = 0.0f;
        mStreakDelays[i]  = STREAK_MIN_DELAY + getRandom() * STREAK_DELAY_RANGE;
        mStreakSpeeds[i]  = STREAK_MIN_SPEED + getRandom() * STREAK_SPEED_RANGE;
    }

    for (int i = 0; i < SPLAT_COUNT; i++)
    {
        mSplatCentres[i] = {
            getRandom() * mMaxWindowDimensions.x,
            getRandom() * mMaxWindowDimensions.y
        };
        mSplatSizes[i]  = SPLAT_MIN_SIZE + getRandom() * SPLAT_SIZE_RANGE;
        mSplatDelays[i] = getRandom() * SPLAT_MAX_DELAY;
    }

    mSplatCentres[0] = mOrigin;
    mSplatSizes[0]   = FIRST_SPLAT_SIZE;
    mSplatDelays[0]  = 0.0f;
}

void Effects::updateBlood(float deltaTime)
{
    mBloodTime += deltaTime;

    for (int i = 0; i < STREAK_COUNT; i++)
    {
        if (mBloodTime < mStreakDelays[i]) continue;

        mStreakLengths[i] += mStreakSpeeds[i] * deltaTime;
    }
}

void Effects::drawBlood()
{
    Color dark  = ColorFromHex(BLOOD_DARK_HEX);
    Color light = ColorFromHex(BLOOD_LIGHT_HEX);

    for (int i = 0; i < SPLAT_COUNT; i++)
    {
        float progress = (mBloodTime - mSplatDelays[i]) / SPLAT_GROW_TIME;

        if (progress <= 0.0f) continue;
        if (progress > 1.0f) progress = 1.0f;

        float radius = mSplatSizes[i] * (1.0f - (1.0f - progress) * (1.0f - progress));
        Color colour = (i % 2 == 0) ? dark : light;

        DrawPoly(mSplatCentres[i], CIRCLE_SIDES, radius, 0.0f, colour);

        for (int j = 0; j < DROPLET_COUNT; j++)
        {
            float angle = j * (2.0f * PI / DROPLET_COUNT) + i;

            Vector2 droplet = {
                mSplatCentres[i].x + cosf(angle) * radius * DROPLET_DISTANCE,
                mSplatCentres[i].y + sinf(angle) * radius * DROPLET_DISTANCE
            };

            DrawPoly(
                droplet, CIRCLE_SIDES, radius * DROPLET_SIZE * (1 + j % 2),
                0.0f, colour
            );
        }
    }

    float streakWidth = mMaxWindowDimensions.x / STREAK_COUNT;

    for (int i = 0; i < STREAK_COUNT; i++)
    {
        if (mStreakLengths[i] <= 0.0f) continue;

        Color colour = (i % 2 == 0) ? light : dark;
        float left   = i * streakWidth;

        DrawRectangle(left, 0, streakWidth + 1.0f, mStreakLengths[i], colour);
        DrawPoly(
            { left + streakWidth / 2.0f, mStreakLengths[i] },
            CIRCLE_SIDES, streakWidth / 2.0f + 1.0f, 0.0f, colour
        );
    }

    float cover = (mBloodTime - BLOOD_COVER_START) /
                  (BLOOD_DURATION - BLOOD_COVER_START);

    if (cover > 1.0f) cover = 1.0f;

    if (cover > 0.0f)
        DrawRectangle(
            0, 0, mMaxWindowDimensions.x, mMaxWindowDimensions.y,
            Fade(dark, cover)
        );
}

void Effects::update(float deltaTime)
{
    float diagonalRatio = mMaxWindowDimensions.y / mMaxWindowDimensions.x;

    switch (mCurrentEffect)
    {
    case FADEIN:
        mAlpha -= mEffectSpeed * deltaTime;

        if (mAlpha <= TRANSPARENT)
        {
            mAlpha         = TRANSPARENT;
            mCurrentEffect = NONE;
        }

        break;

    case FADEOUT:
        mAlpha += mEffectSpeed * deltaTime;

        if (mAlpha >= SOLID)
        {
            mAlpha         = SOLID;
            mCurrentEffect = NONE;
        }

        break;

    case SHRINK:
        mOverlayHeight -= mEffectSpeed * SIZE_SPEED_MULTIPLIER * deltaTime * diagonalRatio;
        mOverlayWidth  -= mEffectSpeed * SIZE_SPEED_MULTIPLIER * deltaTime;

        if (mOverlayHeight <= 0.0f ||
            mOverlayWidth  <= 0.0f)
        {
            mOverlayHeight = 0.0f;
            mOverlayWidth  = 0.0f;
            mCurrentEffect = NONE;
        }
        break;

    case GROW:
        mOverlayHeight += mEffectSpeed * SIZE_SPEED_MULTIPLIER * deltaTime * diagonalRatio;
        mOverlayWidth  += mEffectSpeed * SIZE_SPEED_MULTIPLIER * deltaTime;

        if (mOverlayHeight >= mMaxWindowDimensions.y ||
            mOverlayWidth  >= mMaxWindowDimensions.x)
        {
            mOverlayHeight = mMaxWindowDimensions.y;
            mOverlayWidth  = mMaxWindowDimensions.x;
            mCurrentEffect = NONE;
        }
        break;

    case BLOOD:
        updateBlood(deltaTime);
        break;

    case NONE:
    default:
        break;
    }
}

void Effects::start(EffectType effectType)
{
    bool wasBlood = mCurrentEffect == BLOOD;

    mCurrentEffect = effectType;
    mOverlayWidth  = mMaxWindowDimensions.x;
    mOverlayHeight = mMaxWindowDimensions.y;

    switch (mCurrentEffect)
    {
    case FADEIN:
        mAlpha         = SOLID;
        mOverlayColour = wasBlood ? ColorFromHex(BLOOD_DARK_HEX) : BLACK;
        break;

    case FADEOUT:
        mAlpha         = TRANSPARENT;
        mOverlayColour = BLACK;
        break;

    case SHRINK:
        mAlpha         = SOLID;
        mOverlayColour = BLACK;
        break;

    case GROW:
        mAlpha         = SOLID;
        mOverlayColour = BLACK;
        mOverlayHeight = 0.0f;
        mOverlayWidth  = 0.0f;
        break;

    case BLOOD:
        startBlood();
        break;

    case NONE:
    default:
        break;
    }
}

void Effects::render()
{
    switch (mCurrentEffect)
    {
    case FADEIN:
    case FADEOUT:
    case SHRINK:
    case GROW:
        drawOverlay();
        break;

    case BLOOD:
        drawBlood();
        break;

    case NONE:
    default:
        break;
    }
}
