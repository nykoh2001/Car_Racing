#ifndef GAME_HPP
#define GAME_HPP

#include "../types.hpp"
#include "event_publisher.hpp"

/* Game rules and state. No RTOS or hardware calls; only GameTask uses it.
 * It only reports what happened through the publisher. */
class Game
{
public:
    explicit Game(EventPublisher& publisher);
    void handleInput(const InputEvent& event);
    void start();   // only before the first game
    void restart(); // only after game over
    void applyComboBonus(); // double score for 5 s
    void setLight(LightState light);
    void update(); // one 20 ms tick
    const GameStatus& status() const
    {
        return current;
    }

private:
    void newGame();
    void spawnRow();
    void spawnItem();
    bool moveObstacles(); // false when the player crashed
    void moveItems();
    void publish(GameEvent::Type type);
    uint32_t random(uint32_t bound);

    EventPublisher& publisher;
    GameStatus current = {};
    bool itemPending = false; // an item follows the newest row
    int speed = 0;          // pixels per tick
    int distanceToSpawn = 0;
    uint32_t runningTicks = 0;
    int safeLane = 1;       // lane guaranteed to be free in the newest row
    uint32_t randomState = 0x2545F491u;
};

#endif
