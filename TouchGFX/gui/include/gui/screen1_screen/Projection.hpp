#ifndef PROJECTION_HPP
#define PROJECTION_HPP

/* Simplified perspective of the road. Must match tools/make_sprites.py, which draws
 * the ground bitmaps and the pre-scaled sprites with the same numbers. */
namespace Projection
{
constexpr int HORIZON = 96;
constexpr int CENTER_X = 120;
constexpr float NEAR_Y = 270.0f; // screen row of an object that reaches the car
constexpr int SCALE_LEVELS = 8;
constexpr float SCALES[SCALE_LEVELS] = {0.17f, 0.25f, 0.35f, 0.46f, 0.58f, 0.72f, 0.86f, 1.0f};
constexpr int FLOWER_LEVELS = 4;
constexpr int GROUND_FRAMES = 6;
constexpr int GROUND_STEP = 10; // road units between two ground frames

/* Screen row for a depth along the road (0 = horizon, 240 = next to the car). */
inline float screenY(float depth)
{
    const float t = depth / 240.0f;
    return 100.0f + 170.0f * (0.3f * t + 0.7f * t * t);
}

inline float halfWidth(float y)
{
    return 12.0f + (y - HORIZON) * 100.0f / 224.0f;
}

/* Size at a screen row, relative to an object next to the car. */
inline float scaleAt(float y)
{
    return halfWidth(y) / halfWidth(NEAR_Y);
}

inline int scaleLevel(float scale)
{
    int level = 0;
    while (level < SCALE_LEVELS - 1 && scale > (SCALES[level] + SCALES[level + 1]) * 0.5f)
    {
        ++level;
    }
    return level;
}
} // namespace Projection

#endif
