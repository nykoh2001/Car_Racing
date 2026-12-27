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
const BitmapId SKY[2] = {BITMAP_SKY_ID, BITMAP_SKY_NIGHT_ID}; // [night]
const BitmapId GROUND[2][GROUND_FRAMES] = {
    {BITMAP_GROUND_0_ID, BITMAP_GROUND_1_ID, BITMAP_GROUND_2_ID, BITMAP_GROUND_3_ID, BITMAP_GROUND_4_ID,
     BITMAP_GROUND_5_ID},
    {BITMAP_GROUND_NIGHT_0_ID, BITMAP_GROUND_NIGHT_1_ID, BITMAP_GROUND_NIGHT_2_ID, BITMAP_GROUND_NIGHT_3_ID,
     BITMAP_GROUND_NIGHT_4_ID, BITMAP_GROUND_NIGHT_5_ID}};
constexpr uint8_t NIGHT_FLOWER_ALPHA = 110;
/* Change of the night amount per status update (50 per second): a full fade takes about 1.7 s. */
constexpr int FADE_STEP = 3;

#define LEVELS(name)                                                                                        \
    {BITMAP_##name##_0_ID, BITMAP_##name##_1_ID, BITMAP_##name##_2_ID, BITMAP_##name##_3_ID,                \
     BITMAP_##name##_4_ID, BITMAP_##name##_5_ID, BITMAP_##name##_6_ID, BITMAP_##name##_7_ID}
const BitmapId OBSTACLE[2][SCALE_LEVELS] = {LEVELS(ROCK), LEVELS(BOLLARD)};
#undef LEVELS
const BitmapId ITEM[SCALE_LEVELS] = {BITMAP_ITEM_0_ID, BITMAP_ITEM_1_ID, BITMAP_ITEM_2_ID, BITMAP_ITEM_3_ID,
                                     BITMAP_ITEM_4_ID, BITMAP_ITEM_5_ID, BITMAP_ITEM_6_ID, BITMAP_ITEM_7_ID};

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

/* One row bitmap per event type, in the order of GameEvent::Type. */
const BitmapId BOX_ROW[] = {BITMAP_BB_START_ID, BITMAP_BB_STAR_ID,  BITMAP_BB_MISS_ID,
                            BITMAP_BB_COMBO_ID, BITMAP_BB_CRASH_ID, BITMAP_BB_LEFT_ID,
                            BITMAP_BB_RIGHT_ID, BITMAP_BB_SPEED_ID};

constexpr int BOX_X = 45;
constexpr int BOX_Y = 80;
constexpr int BOX_HEADER_HEIGHT = 16;
constexpr int BOX_ROW_HEIGHT = 13;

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

Screen1View::Screen1View() : buttonCallback(this, &Screen1View::buttonClicked), carCenter(CENTER_X), nightAmount(0), blackbox(), blackboxVisible(false)
{
}

void Screen1View::setupScreen()
{
    Screen1ViewBase::setupScreen();

    /* Widgets are drawn in the order they are added. */
    sky.setBitmap(Bitmap(SKY[0]));
    sky.setXY(0, 0);
    add(sky);
    skyNight.setBitmap(Bitmap(SKY[1]));
    skyNight.setXY(0, 0);
    skyNight.setVisible(false);
    add(skyNight);
    ground.setBitmap(Bitmap(GROUND[0][0]));
    ground.setXY(0, HORIZON);
    add(ground);
    groundNight.setBitmap(Bitmap(GROUND[1][0]));
    groundNight.setXY(0, HORIZON);
    groundNight.setVisible(false);
    add(groundNight);

    for (int i = 0; i < FLOWERS; ++i)
    {
        flowers[i].setVisible(false);
        add(flowers[i]);
    }
    for (int i = 0; i < ROAD_OBJECTS; ++i)
    {
        roadObjects[i].setVisible(false);
        add(roadObjects[i]);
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
        scoreDigits[i].setXY(51 + i * 8, 10);
        scoreDigits[i].setVisible(false);
        add(scoreDigits[i]);
    }
    for (int i = 0; i < SPEED_DIGITS; ++i)
    {
        speedDigits[i].setXY(169 + i * 8, 10);
        speedDigits[i].setVisible(false);
        add(speedDigits[i]);
    }

    starPanel.setBitmap(Bitmap(BITMAP_HUD_STAR_ID));
    starPanel.setXY(6, 28);
    add(starPanel);
    missPanel.setBitmap(Bitmap(BITMAP_HUD_MISS_ID));
    missPanel.setXY(72, 28);
    add(missPanel);
    bonusPanel.setBitmap(Bitmap(BITMAP_HUD_BONUS_ID));
    bonusPanel.setXY(194, 28);
    bonusPanel.setVisible(false);
    add(bonusPanel);
    for (int i = 0; i < COUNT_DIGITS; ++i)
    {
        starDigits[i].setXY(43 + i * 6, 32);
        starDigits[i].setVisible(false);
        add(starDigits[i]);
        missDigits[i].setXY(109 + i * 6, 32);
        missDigits[i].setVisible(false);
        add(missDigits[i]);
    }
    bonusDigit.setXY(220, 32);
    bonusDigit.setVisible(false);
    add(bonusDigit);

    boxHeader.setBitmap(Bitmap(BITMAP_BB_HEADER_ID));
    boxHeader.setXY(BOX_X, BOX_Y);
    boxHeader.setVisible(false);
    add(boxHeader);
    boxMore.setBitmap(Bitmap(BITMAP_BB_MORE_ID));
    boxMore.setVisible(false);
    add(boxMore);
    for (int i = 0; i < BOX_ROWS; ++i)
    {
        boxRows[i].setVisible(false);
        add(boxRows[i]);
        boxSeconds[i].setVisible(false);
        add(boxSeconds[i]);
        boxTenths[i].setVisible(false);
        add(boxTenths[i]);
    }

    gameOver.setBitmap(Bitmap(BITMAP_GAMEOVER_ID));
    gameOver.setXY(36, 40);
    gameOver.setVisible(false);
    add(gameOver);

    startButton.setBitmaps(Bitmap(BITMAP_BUTTON_START_ID), Bitmap(BITMAP_BUTTON_START_PRESSED_ID));
    startButton.setXY(60, 140);
    startButton.setAction(buttonCallback);
    add(startButton);
    restartButton.setBitmaps(Bitmap(BITMAP_BUTTON_RESTART_ID), Bitmap(BITMAP_BUTTON_RESTART_PRESSED_ID));
    restartButton.setXY(50, 262);
    restartButton.setAction(buttonCallback);
    restartButton.setVisible(false);
    add(restartButton);

    showFlowers(0);
    showNumber(scoreDigits, SCORE_DIGITS, 0, WHITE_DIGITS);
    showNumber(speedDigits, SPEED_DIGITS, 0, YELLOW_DIGITS);
    showNumber(starDigits, COUNT_DIGITS, 0, WHITE_DIGITS);
    showNumber(missDigits, COUNT_DIGITS, 0, WHITE_DIGITS);
}

void Screen1View::tearDownScreen()
{
    Screen1ViewBase::tearDownScreen();
}

void Screen1View::showStatus(const GameStatus& status)
{
    showLight(status.light);
    showGround(status.distance);
    showFlowers(status.distance);
    showRoadObjects(status);
    showCar(status.playerLane, status.bonusTicks > 0);
    showCounters(status);
    showBlackbox(status.state == GameState::Over && blackbox.count > 0 && blackbox.overTick == status.overTick);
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

/* Cross-fades the background towards day or night; obstacles and car stay bright.
 * Only during a fade are both layers drawn. */
void Screen1View::showLight(LightState light)
{
    const int target = light == LightState::Night ? 255 : 0;
    if (nightAmount == target)
    {
        return;
    }
    int next = nightAmount + (target > nightAmount ? FADE_STEP : -FADE_STEP);
    next = next < 0 ? 0 : (next > 255 ? 255 : next);
    nightAmount = static_cast<uint8_t>(next);

    sky.setVisible(nightAmount < 255);
    ground.setVisible(nightAmount < 255);
    skyNight.setVisible(nightAmount > 0);
    groundNight.setVisible(nightAmount > 0);
    skyNight.setAlpha(nightAmount);
    groundNight.setAlpha(nightAmount);
    /* Both layers cover the same area; invalidate() does nothing on a hidden widget. */
    sky.invalidate();
    skyNight.invalidate();
    ground.invalidate();
    groundNight.invalidate();

    const int flowerAlpha = 255 - (255 - NIGHT_FLOWER_ALPHA) * nightAmount / 255;
    for (Image& flower : flowers)
    {
        flower.setAlpha(static_cast<uint8_t>(flowerAlpha));
        flower.invalidate();
    }
}

void Screen1View::showGround(uint32_t distance)
{
    const int frame = (distance / GROUND_STEP) % GROUND_FRAMES;
    if (ground.getBitmap() != GROUND[0][frame])
    {
        ground.setBitmap(Bitmap(GROUND[0][frame]));
        groundNight.setBitmap(Bitmap(GROUND[1][frame]));
        ground.invalidate();
        groundNight.invalidate();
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

void Screen1View::showRoadObjects(const GameStatus& status)
{
    /* Far objects go into the first widgets so that nearer ones are drawn over them. */
    struct Entry
    {
        const Obstacle* object;
        const BitmapId* levels;
    };
    Entry sorted[ROAD_OBJECTS];
    int count = 0;
    auto insert = [&](const Obstacle& object, const BitmapId* levels) {
        if (!object.active)
        {
            return;
        }
        int i = count++;
        while (i > 0 && sorted[i - 1].object->y > object.y)
        {
            sorted[i] = sorted[i - 1];
            --i;
        }
        sorted[i] = {&object, levels};
    };
    for (const Obstacle& obstacle : status.obstacles)
    {
        insert(obstacle, OBSTACLE[obstacle.kind & 1]);
    }
    for (const Item& item : status.items)
    {
        insert(item, ITEM);
    }

    for (int i = 0; i < ROAD_OBJECTS; ++i)
    {
        if (i >= count)
        {
            hide(roadObjects[i]);
            continue;
        }
        const Obstacle& object = *sorted[i].object;
        const float y = screenY(static_cast<float>(object.y + OBSTACLE_SIZE));
        place(roadObjects[i], sorted[i].levels[scaleLevel(scaleAt(y))], laneCenter(object.lane, y),
              static_cast<int>(y));
    }
}

/* The car changes color while the combo bonus runs. */
void Screen1View::showCar(uint8_t lane, bool bonus)
{
    const BitmapId id = bonus ? BITMAP_CAR_BONUS_ID : BITMAP_CAR_ID;
    if (car.getBitmap() != id)
    {
        car.setBitmap(Bitmap(id));
        car.invalidate();
    }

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

void Screen1View::showCounters(const GameStatus& status)
{
    showNumber(starDigits, COUNT_DIGITS, status.collected, WHITE_DIGITS);
    showNumber(missDigits, COUNT_DIGITS, status.missed, WHITE_DIGITS);

    if (status.bonusTicks > 0)
    {
        if (!bonusPanel.isVisible())
        {
            bonusPanel.setVisible(true);
            bonusPanel.invalidate();
        }
        showNumber(&bonusDigit, 1, (status.bonusTicks + 49) / 50, YELLOW_DIGITS); // seconds left
    }
    else
    {
        hide(bonusDigit);
        hide(bonusPanel);
    }
}

void Screen1View::setBlackbox(const BlackboxData& data)
{
    blackbox = data; // drawn by the next showStatus()
}

void Screen1View::showBlackbox(bool show)
{
    if (show == blackboxVisible)
    {
        return;
    }
    blackboxVisible = show;
    if (!show)
    {
        hide(boxHeader);
        hide(boxMore);
        for (int i = 0; i < BOX_ROWS; ++i)
        {
            hide(boxRows[i]);
            hide(boxSeconds[i]);
            hide(boxTenths[i]);
        }
        return;
    }

    boxHeader.setVisible(true);
    boxHeader.invalidate();

    int y = BOX_Y + BOX_HEADER_HEIGHT;
    if (blackbox.omitted > 0)
    {
        boxMore.setXY(BOX_X, y);
        boxMore.setVisible(true);
        boxMore.invalidate();
        y += BOX_ROW_HEIGHT;
    }
    for (int i = 0; i < blackbox.count && i < BOX_ROWS; ++i, y += BOX_ROW_HEIGHT)
    {
        const BlackboxData::Entry& entry = blackbox.entries[i];
        const int tenths = entry.age / 5; // 20 ms ticks
        Image* const images[3] = {&boxRows[i], &boxSeconds[i], &boxTenths[i]};
        const BitmapId ids[3] = {BOX_ROW[static_cast<int>(entry.type)], WHITE_DIGITS[(tenths / 10) % 10],
                                 WHITE_DIGITS[tenths % 10]};
        const int x[3] = {BOX_X, BOX_X + 14, BOX_X + 30};
        for (int k = 0; k < 3; ++k)
        {
            images[k]->setBitmap(Bitmap(ids[k]));
            images[k]->setXY(x[k], y + (k == 0 ? 0 : 1));
            images[k]->setVisible(true);
            images[k]->invalidate();
        }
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
