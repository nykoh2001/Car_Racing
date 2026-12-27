#ifndef GAME_HPP
#define GAME_HPP

#include "../types.hpp"

/* Game rules and state. No RTOS or hardware calls; only GameTask uses it.
 * The EventPublisher& constructor argument is added in step 5. */
class Game
{
public:
    void handleInput(const InputEvent& event);
    void start();
    void restart();
    void setLight(LightState light);
    void update(); // one 20 ms tick
    const GameStatus& status() const
    {
        return current;
    }

private:
    void spawnRow();
    uint32_t random(uint32_t bound);

    GameStatus current = {};
    int speed = 0;          // pixels per tick
    int distanceToSpawn = 0;
    int safeLane = 1;       // lane guaranteed to be free in the newest row
    uint32_t randomState = 0x2545F491u;
};

#endif
