#ifndef TYPES_HPP
#define TYPES_HPP

#include <stdint.h>

/* Plain data passed by value through the queues. Fields are added in later steps. */

class ICommand; // game/commands.hpp

/* Road coordinates used by the game logic. They are depths along the road, not screen pixels;
 * the view projects them (see gui/screen1_screen/Projection.hpp). */
namespace Layout
{
constexpr int LANE_COUNT = 3;
constexpr int PLAYER_Y = 240;     // far end of the player car
constexpr int PLAYER_HEIGHT = 30; // depth of the player car
constexpr int OBSTACLE_SIZE = 20; // depth of an obstacle
constexpr int DESPAWN_Y = 300;    // obstacle is off the screen beyond this
constexpr int MAX_OBSTACLES = 8;
constexpr int MAX_ITEMS = 4;
} // namespace Layout

struct InputEvent
{
    enum class Type : uint8_t
    {
        Left,
        Right
    };
    Type type;
    uint32_t detectedAt; // cycle counter, for the latency measurement
};

enum class LightState : uint8_t
{
    Day,
    Night
};

struct GameEvent
{
    enum class Type : uint8_t
    {
        GameStarted,
        ItemCollected,
        ItemMissed,
        ComboStarted,
        GameOver,
        LaneLeft,
        LaneRight,
        SpeedUp
    };
    Type type;
    uint32_t tick;
    uint32_t sequence;
};

enum class GameState : uint8_t
{
    Ready,
    Running,
    Over
};

struct Obstacle
{
    int16_t y; // far edge, along the road
    uint8_t lane;
    uint8_t kind; // 0 rock, 1 bollard
    bool active;
};

using Item = Obstacle; // a star on the road; 'kind' is unused

struct GameStatus
{
    uint32_t tick;
    uint32_t distance; // road travelled in this game, drives the scrolling
    uint32_t score;
    uint16_t collected;  // items of this game, counted separately
    uint16_t missed;
    uint16_t bonusTicks; // double score while above 0
    uint32_t overTick;   // tick of the last crash, matches BlackboxData
    uint32_t inputStamp; // detectedAt of the newest handled input, 0 before the first
    uint8_t speed;     // road units per tick
    GameState state;
    LightState light;
    uint8_t playerLane;
    Obstacle obstacles[Layout::MAX_OBSTACLES];
    Item items[Layout::MAX_ITEMS];
};

/* The events of the 5 s before a crash, oldest first. */
struct BlackboxData
{
    static const int MAX_ENTRIES = 12;
    struct Entry
    {
        GameEvent::Type type;
        uint8_t age; // ticks before the crash
    };
    uint32_t overTick;
    uint8_t count;
    uint8_t omitted; // older events in the window that did not fit
    Entry entries[MAX_ENTRIES];
};

#endif
