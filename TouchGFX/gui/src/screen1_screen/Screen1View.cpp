#include <gui/screen1_screen/Screen1View.hpp>
#include <texts/TextKeysAndLanguages.hpp>
#include <touchgfx/Color.hpp>

using touchgfx::Unicode;

Screen1View::Screen1View()
{
}

void Screen1View::setupScreen()
{
    Screen1ViewBase::setupScreen();
    __background.setColor(touchgfx::Color::getColorFromRGB(0, 0, 0));

    /* top-left red, top-right green, bottom-left blue, bottom-right yellow */
    const int16_t positions[4][2] = {{0, 0}, {200, 0}, {0, 280}, {200, 280}};
    const touchgfx::colortype colors[4] = {
        touchgfx::Color::getColorFromRGB(255, 0, 0), touchgfx::Color::getColorFromRGB(0, 255, 0),
        touchgfx::Color::getColorFromRGB(0, 0, 255), touchgfx::Color::getColorFromRGB(255, 255, 0)};
    for (int i = 0; i < 4; ++i)
    {
        corners[i].setPosition(positions[i][0], positions[i][1], 40, 40);
        corners[i].setColor(colors[i]);
        add(corners[i]);
    }

    touchDot.setPosition(115, 155, 10, 10);
    touchDot.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
    add(touchDot);

    Unicode::snprintf(xBuffer, 8, "-");
    Unicode::snprintf(yBuffer, 8, "-");
    touchText.setPosition(0, 100, 240, 28);
    touchText.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
    touchText.setTypedText(touchgfx::TypedText(T_TOUCHPOS));
    touchText.setWildcard1(xBuffer);
    touchText.setWildcard2(yBuffer);
    add(touchText);

    Unicode::snprintf(tickBuffer, 12, "-");
    tickText.setPosition(0, 200, 240, 28);
    tickText.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
    tickText.setTypedText(touchgfx::TypedText(T_TICKCOUNT));
    tickText.setWildcard(tickBuffer);
    add(tickText);
}

void Screen1View::tearDownScreen()
{
    Screen1ViewBase::tearDownScreen();
}

void Screen1View::handleClickEvent(const touchgfx::ClickEvent& event)
{
    Screen1ViewBase::handleClickEvent(event); // keeps widgets such as buttons working
    showTouch(event.getX(), event.getY());
}

void Screen1View::handleDragEvent(const touchgfx::DragEvent& event)
{
    Screen1ViewBase::handleDragEvent(event);
    showTouch(event.getNewX(), event.getNewY());
}

void Screen1View::showTouch(int16_t x, int16_t y)
{
    touchDot.invalidate();
    touchDot.setXY(x - 5, y - 5);
    touchDot.invalidate();

    Unicode::snprintf(xBuffer, 8, "%d", x);
    Unicode::snprintf(yBuffer, 8, "%d", y);
    touchText.invalidate();
}

void Screen1View::showTick(uint32_t tick)
{
    Unicode::snprintf(tickBuffer, 12, "%u", static_cast<unsigned>(tick));
    tickText.invalidate();
}
