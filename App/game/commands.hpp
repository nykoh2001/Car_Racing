#ifndef COMMANDS_HPP
#define COMMANDS_HPP

#include "game.hpp"

/* A request sent to GameTask through the command queue. The queue carries pointers to the
 * static const objects below, so nothing is allocated or copied. */
class ICommand
{
public:
    virtual void execute(Game& game) const = 0;

protected:
    ~ICommand() = default; // never deleted through the interface
};

class StartCommand : public ICommand
{
public:
    void execute(Game& game) const override
    {
        game.start();
    }
};

class RestartCommand : public ICommand
{
public:
    void execute(Game& game) const override
    {
        game.restart();
    }
};

static const StartCommand startCommand{};
static const RestartCommand restartCommand{};

#endif
