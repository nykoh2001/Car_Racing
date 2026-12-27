#ifndef TASK_HPP
#define TASK_HPP

#include "FreeRTOS.h"
#include "task.h"

/* Base class of the four application tasks. Objects must have static lifetime. */
class Task
{
public:
    bool start(const char* name, uint16_t stackWords, UBaseType_t priority);

protected:
    Task() = default;
    ~Task() = default;
    virtual void run() = 0;

private:
    static void entry(void* self);
    TaskHandle_t handle = nullptr;
};

#endif
