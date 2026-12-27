#include "game.hpp"

using namespace Layout;

namespace
{
constexpr int START_SPEED = 5;
constexpr int MAX_SPEED = 8;
constexpr uint32_t SPEED_UP_TICKS = 500; // 10 s
/* Distance between rows. Leaves about 0.5 s at START_SPEED to change lanes. */
constexpr int SPAWN_DISTANCE = 170;
} // namespace

Game::Game()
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
    }
    else if (event.type == InputEvent::Type::Right && current.playerLane < LANE_COUNT - 1)
    {
        ++current.playerLane;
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
    }

    for (Obstacle& obstacle : current.obstacles)
    {
        if (!obstacle.active)
        {
            continue;
        }
        const int previousTop = obstacle.y;
        obstacle.y = static_cast<int16_t>(obstacle.y + speed);

        /* Test the whole area swept from the previous to the current position. */
        const int sweptBottom = obstacle.y + OBSTACLE_SIZE;
        if (obstacle.lane == current.playerLane && previousTop < PLAYER_Y + PLAYER_HEIGHT && sweptBottom > PLAYER_Y)
        {
            current.state = GameState::Over;
        }
        if (obstacle.y >= DESPAWN_Y)
        {
            obstacle.active = false;
        }
    }

    current.distance += speed;
    distanceToSpawn -= speed;
    if (current.state == GameState::Running && distanceToSpawn <= 0)
    {
        spawnRow();
        distanceToSpawn += SPAWN_DISTANCE;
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
