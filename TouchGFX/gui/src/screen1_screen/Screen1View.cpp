#include <gui/screen1_screen/Screen1View.hpp>
#include <gui/screen1_screen/Projection.hpp>
#include <images/BitmapDatabase.hpp>

using touchgfx::Bitmap;
using touchgfx::BitmapId;
using touchgfx::Image;
using namespace Layout;
using namespace Projection;

namespace
{
const BitmapId GROUND[GROUND_FRAMES] = {BITMAP_GROUND_0_ID, BITMAP_GROUND_1_ID, BITMAP_GROUND_2_ID,
                                        BITMAP_GROUND_3_ID, BITMAP_GROUND_4_ID, BITMAP_GROUND_5_ID};

#define LEVELS(name)                                                                                        \
    {BITMAP_##name##_0_ID, BITMAP_##name##_1_ID, BITMAP_##name##_2_ID, BITMAP_##name##_3_ID,                \
     BITMAP_##name##_4_ID, BITMAP_##name##_5_ID, BITMAP_##name##_6_ID, BITMAP_##name##_7_ID}
const BitmapId OBSTACLE[2][SCALE_LEVELS] = {LEVELS(ROCK), LEVELS(BOLLARD)};
#undef LEVELS

const BitmapId FLOWER[3][FLOWER_LEVELS] = {
    {BITMAP_FLOWER_0_0_ID, BITMAP_FLOWER_0_1_ID, BITMAP_FLOWER_0_2_ID, BITMAP_FLOWER_0_3_ID},
    {BITMAP_FLOWER_1_0_ID, BITMAP_FLOWER_1_1_ID, BITMAP_FLOWER_1_2_ID, BITMAP_FLOWER_1_3_ID},
    {BITMAP_FLOWER_2_0_ID, BITMAP_FLOWER_2_1_ID, BITMAP_FLOWER_2_2_ID, BITMAP_FLOWER_2_3_ID}};

const BitmapId WHITE_DIGITS[10] = {
    BITMAP_DIGIT_WHITE_0_ID, BITMAP_DIGIT_WHITE_1_ID, BITMAP_DIGIT_WHITE_2_ID, BITMAP_DIGIT_WHITE_3_ID,
    BITMAP_DIGIT_WHITE_4_ID, BITMAP_DIGIT_WHITE_5_ID, BITMAP_DIGIT_WHITE_6_ID, BITMAP_DIGIT_WHITE_7_ID,
    BITMAP_DIGIT_WHITE_8_ID, BITMAP_DIGIT_WHITE_9_ID};

const BitmapId YELLOW_DIGITS[10] = {
    BITMAP_DIGIT_YELLOW_0_ID, BITMAP_DIGIT_YELLOW_1_ID, BITMAP_DIGIT_YELLOW_2_ID, BITMAP_DIGIT_YELLOW_3_ID,
    BITMAP_DIGIT_YELLOW_4_ID, BITMAP_DIGIT_YELLOW_5_ID, BITMAP_DIGIT_YELLOW_6_ID, BITMAP_DIGIT_YELLOW_7_ID,
    BITMAP_DIGIT_YELLOW_8_ID, BITMAP_DIGIT_YELLOW_9_ID};

constexpr int CAR_TOP = 237;
constexpr int CAR_STEP = 22; // pixels per frame while changing lanes
constexpr int SPEED_TO_KMH = 17;

int laneCenter(int lane, float y)
{
    return CENTER_X + static_cast<int>((lane - 1) * halfWidth(y) * 2.0f / 3.0f);
}

/* Shows a bitmap standing on (centerX, bottom) and redraws only when something changed. */
void place(Image& image, BitmapId id, int centerX, int bottom)
{
    const Bitmap bitmap(id);
    const int16_t x = static_cast<int16_t>(centerX - bitmap.getWidth() / 2);
    const int16_t y = static_cast<int16_t>(bottom - bitmap.getHeight());
    if (image.isVisible() && image.getBitmap() == id && image.getX() == x && image.getY() == y)
    {
        return;
    }
    image.invalidate();
    image.setBitmap(bitmap);
    image.setXY(x, y);
    image.setVisible(true);
    image.invalidate();
}

void hide(Image& image)
{
    if (image.isVisible())
    {
        image.setVisible(false);
        image.invalidate();
    }
}
} // namespace

Screen1View::Screen1View() : buttonCallback(this, &Screen1View::buttonClicked), carCenter(CENTER_X)
{
}

void Screen1View::setupScreen()
{
    Screen1ViewBase::setupScreen();

    /* Widgets are drawn in the order they are added. */
    sky.setBitmap(Bitmap(BITMAP_SKY_ID));
    sky.setXY(0, 0);
    add(sky);
    ground.setBitmap(Bitmap(GROUND[0]));
    ground.setXY(0, HORIZON);
    add(ground);

    for (int i = 0; i < FLOWERS; ++i)
    {
        flowers[i].setVisible(false);
        add(flowers[i]);
    }
    for (int i = 0; i < MAX_OBSTACLES; ++i)
    {
        obstacles[i].setVisible(false);
        add(obstacles[i]);
    }

    car.setBitmap(Bitmap(BITMAP_CAR_ID));
    car.setXY(CENTER_X - car.getWidth() / 2, CAR_TOP);
    add(car);

    scorePanel.setBitmap(Bitmap(BITMAP_HUD_SCORE_ID));
    scorePanel.setXY(6, 6);
    add(scorePanel);
    speedPanel.setBitmap(Bitmap(BITMAP_HUD_SPEED_ID));
    speedPanel.setXY(160, 6);
    add(speedPanel);

    for (int i = 0; i < SCORE_DIGITS; ++i)
    {
        scoreDigits[i].setXY(59 + i * 8, 10);
        scoreDigits[i].setVisible(false);
        add(scoreDigits[i]);
    }
    for (int i = 0; i < SPEED_DIGITS; ++i)
    {
        speedDigits[i].setXY(169 + i * 8, 10);
        speedDigits[i].setVisible(false);
        add(speedDigits[i]);
    }

    gameOver.setBitmap(Bitmap(BITMAP_GAMEOVER_ID));
    gameOver.setXY(36, 120);
    gameOver.setVisible(false);
    add(gameOver);

    startButton.setBitmaps(Bitmap(BITMAP_BUTTON_START_ID), Bitmap(BITMAP_BUTTON_START_PRESSED_ID));
    startButton.setXY(60, 140);
    startButton.setAction(buttonCallback);
    add(startButton);
    restartButton.setBitmaps(Bitmap(BITMAP_BUTTON_RESTART_ID), Bitmap(BITMAP_BUTTON_RESTART_PRESSED_ID));
    restartButton.setXY(50, 170);
    restartButton.setAction(buttonCallback);
    restartButton.setVisible(false);
    add(restartButton);

    showFlowers(0);
    showNumber(scoreDigits, SCORE_DIGITS, 0, WHITE_DIGITS);
    showNumber(speedDigits, SPEED_DIGITS, 0, YELLOW_DIGITS);
}

void Screen1View::tearDownScreen()
{
    Screen1ViewBase::tearDownScreen();
}

void Screen1View::showStatus(const GameStatus& status)
{
    showGround(status.distance);
    showFlowers(status.distance);
    showObstacles(status);
    showCar(status.playerLane);
    showButton(startButton, status.state == GameState::Ready);
    showButton(restartButton, status.state == GameState::Over);
    showNumber(scoreDigits, SCORE_DIGITS, status.score, WHITE_DIGITS);
    showNumber(speedDigits, SPEED_DIGITS,
               status.state == GameState::Running ? status.speed * SPEED_TO_KMH : 0, YELLOW_DIGITS);

    if (status.state == GameState::Over)
    {
        if (!gameOver.isVisible())
        {
            gameOver.setVisible(true);
            gameOver.invalidate();
        }
    }
    else
    {
        hide(gameOver);
    }
}

void Screen1View::buttonClicked(const touchgfx::AbstractButton& button)
{
    if (&button == &startButton)
    {
        presenter->startPressed();
    }
    else if (&button == &restartButton)
    {
        presenter->restartPressed();
    }
}

void Screen1View::showButton(touchgfx::Button& button, bool show)
{
    if (button.isVisible() != show)
    {
        button.setVisible(show);
        button.invalidate();
    }
}

void Screen1View::showGround(uint32_t distance)
{
    const BitmapId frame = GROUND[(distance / GROUND_STEP) % GROUND_FRAMES];
    if (ground.getBitmap() != frame)
    {
        ground.setBitmap(Bitmap(frame));
        ground.invalidate();
    }
}

/* Decoration only: the flowers move with the road but are not part of the game state. */
void Screen1View::showFlowers(uint32_t distance)
{
    for (int i = 0; i < FLOWERS; ++i)
    {
        const float y = screenY(static_cast<float>((i * 19 + distance) % 342));
        const float scale = scaleAt(y);
        const int level = scale >= 1.0f ? FLOWER_LEVELS - 1 : static_cast<int>(scale * (FLOWER_LEVELS - 1));
        const BitmapId id = FLOWER[i % 3][level];
        const float offset = halfWidth(y) * 1.15f + Bitmap(id).getWidth() / 2 + ((i * 17) % 40) * scale;
        const int x = CENTER_X + static_cast<int>((i & 1) ? offset : -offset);
        place(flowers[i], id, x, static_cast<int>(y));
    }
}

void Screen1View::showObstacles(const GameStatus& status)
{
    /* Far obstacles go into the first widgets so that nearer ones are drawn over them. */
    const Obstacle* sorted[MAX_OBSTACLES];
    int count = 0;
    for (const Obstacle& obstacle : status.obstacles)
    {
        if (!obstacle.active)
        {
            continue;
        }
        int i = count++;
        while (i > 0 && sorted[i - 1]->y > obstacle.y)
        {
            sorted[i] = sorted[i - 1];
            --i;
        }
        sorted[i] = &obstacle;
    }

    for (int i = 0; i < MAX_OBSTACLES; ++i)
    {
        if (i >= count)
        {
            hide(obstacles[i]);
            continue;
        }
        const Obstacle& obstacle = *sorted[i];
        const float y = screenY(static_cast<float>(obstacle.y + OBSTACLE_SIZE));
        place(obstacles[i], OBSTACLE[obstacle.kind & 1][scaleLevel(scaleAt(y))], laneCenter(obstacle.lane, y),
              static_cast<int>(y));
    }
}

void Screen1View::showCar(uint8_t lane)
{
    const int target = laneCenter(lane, 290.0f);
    int next = target;
    if (target > carCenter + CAR_STEP)
    {
        next = carCenter + CAR_STEP;
    }
    else if (target < carCenter - CAR_STEP)
    {
        next = carCenter - CAR_STEP;
    }
    if (next != carCenter)
    {
        carCenter = static_cast<int16_t>(next);
        car.moveTo(carCenter - car.getWidth() / 2, CAR_TOP); // redraws both places
    }
}

/* Right aligned, without leading zeros. */
void Screen1View::showNumber(Image* digits, int count, uint32_t value, const BitmapId* bitmaps)
{
    for (int i = count - 1; i >= 0; --i)
    {
        const bool used = value > 0 || i == count - 1;
        if (used)
        {
            const BitmapId id = bitmaps[value % 10];
            if (!digits[i].isVisible() || digits[i].getBitmap() != id)
            {
                digits[i].setBitmap(Bitmap(id));
                digits[i].setVisible(true);
                digits[i].invalidate();
            }
        }
        else
        {
            hide(digits[i]);
        }
        value /= 10;
    }
}
