#ifndef EFFECTS_H
#define EFFECTS_H

#include "cs3113.h"

enum EffectType { NONE, FADEIN, FADEOUT, SHRINK, GROW, BLOOD };

class Effects
{
public:
    static constexpr int STREAK_COUNT  = 34,
                         SPLAT_COUNT   = 14,
                         DROPLET_COUNT = 6,
                         CIRCLE_SIDES  = 28;

    static constexpr float SOLID                 = 1.0f,
                           TRANSPARENT           = 0.0f,
                           DEFAULT_SPEED         = 0.25f,
                           SIZE_SPEED_MULTIPLIER = 100.0f,
                           BLOOD_DURATION        = 1.6f,
                           BLOOD_COVER_START     = 0.95f,
                           SPLAT_GROW_TIME       = 0.14f,
                           SPLAT_MIN_SIZE        = 45.0f,
                           SPLAT_SIZE_RANGE      = 120.0f,
                           SPLAT_MAX_DELAY       = 0.25f,
                           FIRST_SPLAT_SIZE      = 200.0f,
                           DROPLET_DISTANCE      = 1.35f,
                           DROPLET_SIZE          = 0.16f,
                           STREAK_MIN_DELAY      = 0.12f,
                           STREAK_DELAY_RANGE    = 0.5f,
                           STREAK_MIN_SPEED      = 420.0f,
                           STREAK_SPEED_RANGE    = 520.0f;

private:
    float      mAlpha;
    float      mEffectSpeed;
    float      mOverlayWidth;
    float      mOverlayHeight;
    EffectType mCurrentEffect;
    Color      mOverlayColour;
    Vector2    mOrigin;
    Vector2    mMaxWindowDimensions;

    float   mBloodTime;
    float   mStreakLengths[STREAK_COUNT];
    float   mStreakSpeeds[STREAK_COUNT];
    float   mStreakDelays[STREAK_COUNT];
    Vector2 mSplatCentres[SPLAT_COUNT];
    float   mSplatSizes[SPLAT_COUNT];
    float   mSplatDelays[SPLAT_COUNT];

    float getRandom();
    void  drawOverlay();
    void  startBlood();
    void  updateBlood(float deltaTime);
    void  drawBlood();

public:
    Effects(Vector2 origin, float windowWidth, float windowHeight);

    void start(EffectType effectType);
    void update(float deltaTime);
    void render();

    float      getAlpha()               const { return mAlpha;               }
    float      getEffectSpeed()         const { return mEffectSpeed;         }
    float      getOverlayWidth()        const { return mOverlayWidth;        }
    float      getOverlayHeight()       const { return mOverlayHeight;       }
    EffectType getCurrentEffect()       const { return mCurrentEffect;       }
    Vector2    getOrigin()              const { return mOrigin;              }
    Vector2    getMaxWindowDimensions() const { return mMaxWindowDimensions; }

    void setAlpha(float alpha)                 { mAlpha = alpha;                 }
    void setEffectSpeed(float effectSpeed)     { mEffectSpeed = effectSpeed;     }
    void setOverlayWidth(float overlayWidth)   { mOverlayWidth = overlayWidth;   }
    void setOverlayHeight(float overlayHeight) { mOverlayHeight = overlayHeight; }
    void setCurrentEffect(EffectType effect)   { mCurrentEffect = effect;        }
    void setOrigin(Vector2 origin)             { mOrigin = origin;               }
};

#endif // EFFECTS_H
