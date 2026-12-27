#ifndef SCREEN1VIEW_HPP
#define SCREEN1VIEW_HPP

#include <gui_generated/screen1_screen/Screen1ViewBase.hpp>
#include <gui/screen1_screen/Screen1Presenter.hpp>
#include <touchgfx/Bitmap.hpp>
#include <touchgfx/widgets/Button.hpp>
#include <touchgfx/widgets/Image.hpp>

/* The single game screen: sky, scrolling road, flowers, obstacles, car and HUD. */
class Screen1View : public Screen1ViewBase
{
public:
    Screen1View();
    virtual ~Screen1View() {}
    virtual void setupScreen();
    virtual void tearDownScreen();

    void showStatus(const GameStatus& status);

private:
    static const int FLOWERS = 18;
    static const int SCORE_DIGITS = 4;
    static const int SPEED_DIGITS = 3;

    void buttonClicked(const touchgfx::AbstractButton& button);
    void showButton(touchgfx::Button& button, bool show);

    void showLight(LightState light);
    void showGround(uint32_t distance);
    void showFlowers(uint32_t distance);
    void showObstacles(const GameStatus& status);
    void showCar(uint8_t lane);
    void showNumber(touchgfx::Image* digits, int count, uint32_t value, const touchgfx::BitmapId* bitmaps);

    touchgfx::Image sky;
    touchgfx::Image skyNight; // drawn over the day image with a growing alpha
    touchgfx::Image ground;
    touchgfx::Image groundNight;
    touchgfx::Image flowers[FLOWERS];
    touchgfx::Image obstacles[Layout::MAX_OBSTACLES];
    touchgfx::Image car;
    touchgfx::Image scorePanel;
    touchgfx::Image speedPanel;
    touchgfx::Image scoreDigits[SCORE_DIGITS];
    touchgfx::Image speedDigits[SPEED_DIGITS];
    touchgfx::Image gameOver;
    touchgfx::Button startButton;
    touchgfx::Button restartButton;
    touchgfx::Callback<Screen1View, const touchgfx::AbstractButton&> buttonCallback;
    int16_t carCenter;
    uint8_t nightAmount; // 0 = day, 255 = night
};

#endif // SCREEN1VIEW_HPP
