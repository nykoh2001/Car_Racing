#include <gui/screen1_screen/Screen1View.hpp>
#include <gui/screen1_screen/Screen1Presenter.hpp>

Screen1Presenter::Screen1Presenter(Screen1View& v)
    : view(v)
{

}

void Screen1Presenter::activate()
{

}

void Screen1Presenter::deactivate()
{

}

void Screen1Presenter::statusChanged(const GameStatus& status)
{
    view.showStatus(status);
}

void Screen1Presenter::startPressed()
{
    model->startGame();
}

void Screen1Presenter::restartPressed()
{
    model->restartGame();
}

void Screen1Presenter::blackboxChanged(const BlackboxData& data)
{
    view.setBlackbox(data);
}
