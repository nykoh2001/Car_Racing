#include "game.hpp"

using namespace Layout;

namespace
{
constexpr int START_SPEED = 5;
constexpr int MAX_SPEED = 8;
constexpr uint32_t SPEED_UP_TICKS = 500; // 10 s
/* Distance between rows. Leaves about 0.5 s at START_SPEED to change lanes. */
constexpr int SPAWN_DISTANCE = 170;
constexpr uint32_t ITEM_CHANCE = 3; // one gap between rows in three has an item
constexpr uint32_t ITEM_SCORE = 100;
constexpr uint16_t BONUS_TICKS = 250; // 5 s
constexpr uint16_t COMBO_ITEMS = 3;
} // namespace

Game::Game(EventPublisher& publisher) : publisher(publisher)
{
    current.playerLane = 1;
}

void Game::start()
{
    if (current.state == GameState::Ready)
    {
        newGame();
    }
}

void Game::restart()
{
    if (current.state == GameState::Over)
    {
        newGame();
    }
}

void Game::newGame()
{
    current.state = GameState::Running;
    current.playerLane = 1;
    for (Obstacle& obstacle : current.obstacles)
    {
        obstacle.active = false;
    }
    speed = START_SPEED;
    current.speed = static_cast<uint8_t>(speed);
    current.distance = 0;
    distanceToSpawn = 0;
    runningTicks = 0;
    safeLane = 1;
    itemPending = false;
    for (Item& item : current.items)
    {
        item.active = false;
    }
    current.score = 0;
    current.collected = 0;
    current.missed = 0;
    current.bonusTicks = 0;
    publish(GameEvent::Type::GameStarted); // resets the consumers
    /* The moment the button is pressed varies the layout. xorshift must not start at 0. */
    randomState ^= current.tick;
    if (randomState == 0)
    {
        randomState = 1;
    }
}

void Game::handleInput(const InputEvent& event)
{
    if (current.state != GameState::Running)
    {
        return;
    }
    if (event.type == InputEvent::Type::Left && current.playerLane > 0)
    {
        --current.playerLane;
        publish(GameEvent::Type::LaneLeft);
    }
    else if (event.type == InputEvent::Type::Right && current.playerLane < LANE_COUNT - 1)
    {
        ++current.playerLane;
        publish(GameEvent::Type::LaneRight);
    }
    random(1); // the timing of the player's moves varies the later layouts
}

void Game::setLight(LightState light)
{
    current.light = light;
}

void Game::update()
{
    ++current.tick;
    if (current.state != GameState::Running)
    {
        return;
    }

    /* Speed goes up by moving further per tick; the tick period stays 20 ms. */
    if (++runningTicks % SPEED_UP_TICKS == 0 && speed < MAX_SPEED)
    {
        ++speed;
        current.speed = static_cast<uint8_t>(speed);
        publish(GameEvent::Type::SpeedUp);
    }

    if (current.bonusTicks > 0)
    {
        --current.bonusTicks;
    }

    if (!moveObstacles())
    {
        current.state = GameState::Over;
        current.bonusTicks = 0;
        current.overTick = current.tick;
        publish(GameEvent::Type::GameOver);
        return;
    }
    moveItems();

    current.distance += speed;
    distanceToSpawn -= speed;
    if (distanceToSpawn <= 0)
    {
        spawnRow();
        distanceToSpawn += SPAWN_DISTANCE;
        itemPending = random(ITEM_CHANCE) == 0;
    }
    else if (itemPending && distanceToSpawn <= SPAWN_DISTANCE / 2)
    {
        spawnItem();
        itemPending = false;
    }
}

/* Both tests use the whole area swept from the previous to the current position. */
bool Game::moveObstacles()
{
    bool alive = true;
    for (Obstacle& obstacle : current.obstacles)
    {
        if (!obstacle.active)
        {
            continue;
        }
        const int previousTop = obstacle.y;
        obstacle.y = static_cast<int16_t>(obstacle.y + speed);

        const int sweptBottom = obstacle.y + OBSTACLE_SIZE;
        if (obstacle.lane == current.playerLane && previousTop < PLAYER_Y + PLAYER_HEIGHT && sweptBottom > PLAYER_Y)
        {
            alive = false;
        }
        if (obstacle.y >= DESPAWN_Y)
        {
            obstacle.active = false;
        }
    }
    return alive;
}

void Game::moveItems()
{
    for (Item& item : current.items)
    {
        if (!item.active)
        {
            continue;
        }
        const int previousTop = item.y;
        item.y = static_cast<int16_t>(item.y + speed);

        const int sweptBottom = item.y + OBSTACLE_SIZE;
        if (item.lane == current.playerLane && previousTop < PLAYER_Y + PLAYER_HEIGHT && sweptBottom > PLAYER_Y)
        {
            item.active = false;
            ++current.collected;
            current.score += current.bonusTicks > 0 ? 2 * ITEM_SCORE : ITEM_SCORE;
            publish(GameEvent::Type::ItemCollected);
        }
        else if (previousTop < PLAYER_Y + PLAYER_HEIGHT && item.y >= PLAYER_Y + PLAYER_HEIGHT)
        {
            ++current.missed; // passed the car; happens once per item
            publish(GameEvent::Type::ItemMissed);
        }
        if (item.y >= DESPAWN_Y)
        {
            item.active = false;
        }
    }
}

/* Valid only during a game that has really collected a combo's worth of items, so a
 * command left over from an earlier game has no effect on a new one. */
void Game::applyComboBonus()
{
    if (current.state != GameState::Running || current.collected < COMBO_ITEMS)
    {
        return;
    }
    current.bonusTicks = BONUS_TICKS;
    publish(GameEvent::Type::ComboStarted);
}

void Game::publish(GameEvent::Type type)
{
    publisher.publish(GameEvent{type, current.tick, 0});
}

/* The item goes into the free lane of the row before it, so it can always be reached. */
void Game::spawnItem()
{
    for (Item& slot : current.items)
    {
        if (!slot.active)
        {
            slot = {static_cast<int16_t>(-OBSTACLE_SIZE), static_cast<uint8_t>(safeLane), 0, true};
            break;
        }
    }
}

/* Blocks one or two lanes. The free lane moves at most one step from the previous row,
 * so a layout can never be unavoidable. */
void Game::spawnRow()
{
    safeLane += static_cast<int>(random(3)) - 1;
    safeLane = safeLane < 0 ? 0 : (safeLane >= LANE_COUNT ? LANE_COUNT - 1 : safeLane);

    const int first = (safeLane + 1 + static_cast<int>(random(2))) % LANE_COUNT; // one of the other two
    const bool blockBoth = random(3) == 0;

    for (int lane = 0; lane < LANE_COUNT; ++lane)
    {
        if (lane == safeLane || (!blockBoth && lane != first))
        {
            continue;
        }
        for (Obstacle& slot : current.obstacles)
        {
            if (!slot.active)
            {
                slot = {static_cast<int16_t>(-OBSTACLE_SIZE), static_cast<uint8_t>(lane),
                        static_cast<uint8_t>(random(2)), true};
                break;
            }
        }
    }
}

uint32_t Game::random(uint32_t bound)
{
    /* xorshift32 */
    randomState ^= randomState << 13;
    randomState ^= randomState >> 17;
    randomState ^= randomState << 5;
    return randomState % bound;
}
