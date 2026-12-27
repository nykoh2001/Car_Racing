/******************************************************************************
* Copyright (c) 2018(-2023) STMicroelectronics.
* All rights reserved.
*
* This file is part of the TouchGFX 4.22.1 distribution.
*
* This software is licensed under terms that can be found in the LICENSE file in
* the root directory of this software component.
* If no LICENSE file comes with this software, it is provided AS-IS.
*
*******************************************************************************/

#include <gui/model/Model.hpp>
#include <gui/model/ModelListener.hpp>

#ifndef SIMULATOR
#include "app.hpp"
#include "game/commands.hpp"
#include "util/diagnostics.hpp"
#include "util/uart_log.hpp"

namespace
{
void send(const ICommand& command)
{
    const ICommand* pointer = &command;
    if (appQueues().command == 0 || xQueueSend(appQueues().command, &pointer, 0) != pdTRUE)
    {
        ++Diag::counters.guiCommandDrops;
        uartLog("command queue drops (GUI)=%lu\r\n", static_cast<unsigned long>(Diag::counters.guiCommandDrops));
    }
}
} // namespace
#endif

Model::Model()
    : modelListener(0), lastInputStamp(0)
{
}

void Model::tick()
{
#ifndef SIMULATOR
    GameStatus status;
    if (modelListener != 0 && appQueues().statusMailbox != 0 &&
        xQueueReceive(appQueues().statusMailbox, &status, 0) == pdTRUE)
    {
        modelListener->statusChanged(status);
        if (status.inputStamp != lastInputStamp)
        {
            lastInputStamp = status.inputStamp;
            Diag::counters.toGui.add(Diag::usSince(status.inputStamp));
        }
    }
    BlackboxData blackbox;
    if (modelListener != 0 && appQueues().blackboxMailbox != 0 &&
        xQueueReceive(appQueues().blackboxMailbox, &blackbox, 0) == pdTRUE)
    {
        modelListener->blackboxChanged(blackbox);
    }
#endif
}

void Model::startGame()
{
#ifndef SIMULATOR
    send(startCommand);
#endif
}

void Model::restartGame()
{
#ifndef SIMULATOR
    send(restartCommand);
#endif
}
