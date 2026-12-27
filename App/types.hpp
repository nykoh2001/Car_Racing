#ifndef TYPES_HPP
#define TYPES_HPP

#include <stdint.h>

/* Plain data passed by value through the queues. Fields are added in later steps. */

class ICommand; // step 3

struct InputEvent
{
    enum class Type : uint8_t
    {
        Left,
        Right
    };
    Type type;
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
        GameStarted
    };
    Type type;
    uint32_t tick;
    uint32_t sequence;
};

struct GameStatus
{
    uint32_t tick;
    LightState light;
};

struct BlackboxData
{
    uint8_t count;
};

#endif
