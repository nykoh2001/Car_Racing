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
#include "types.hpp"
#endif

Model::Model()
    : modelListener(0)
{
}

void Model::tick()
{
#ifndef SIMULATOR
    GameStatus status;
    if (modelListener != 0 && appQueues().statusMailbox != 0 &&
        xQueueReceive(appQueues().statusMailbox, &status, 0) == pdTRUE)
    {
        modelListener->statusChanged(status.tick);
    }
#endif
}
