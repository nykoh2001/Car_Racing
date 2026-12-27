#ifndef SCREEN1VIEW_HPP
#define SCREEN1VIEW_HPP

#include <gui_generated/screen1_screen/Screen1ViewBase.hpp>
#include <gui/screen1_screen/Screen1Presenter.hpp>
#include <touchgfx/widgets/Box.hpp>
#include <touchgfx/widgets/TextAreaWithWildcard.hpp>

/* Step 1 screen: LCD orientation / color check, touch position and GameTask tick. */
class Screen1View : public Screen1ViewBase
{
public:
    Screen1View();
    virtual ~Screen1View() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void handleClickEvent(const touchgfx::ClickEvent& event);
    virtual void handleDragEvent(const touchgfx::DragEvent& event);

    void showTick(uint32_t tick);

private:
    void showTouch(int16_t x, int16_t y);

    touchgfx::Box corners[4];
    touchgfx::Box touchDot;
    touchgfx::TextAreaWithTwoWildcards touchText;
    touchgfx::TextAreaWithOneWildcard tickText;
    touchgfx::Unicode::UnicodeChar xBuffer[8];
    touchgfx::Unicode::UnicodeChar yBuffer[8];
    touchgfx::Unicode::UnicodeChar tickBuffer[12];
};

#endif // SCREEN1VIEW_HPP
