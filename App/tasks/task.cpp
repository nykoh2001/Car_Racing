#include "task.hpp"

bool Task::start(const char* name, uint16_t stackWords, UBaseType_t priority)
{
    return xTaskCreate(&Task::entry, name, stackWords, this, priority, &handle) == pdPASS;
}

void Task::entry(void* self)
{
    static_cast<Task*>(self)->run();
    vTaskDelete(nullptr);
}
