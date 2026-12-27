#include "combo_task.hpp"

#include "../types.hpp"

/* Step 1: only drains the queue. ComboDetector is added in step 5. */
void ComboTask::run()
{
    for (;;)
    {
        GameEvent event;
        xQueueReceive(comboQueue, &event, portMAX_DELAY);
    }
}
