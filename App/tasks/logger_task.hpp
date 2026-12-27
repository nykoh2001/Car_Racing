#ifndef LOGGER_TASK_HPP
#define LOGGER_TASK_HPP

#include "../blackbox/blackbox_recorder.hpp"
#include "FreeRTOS.h"
#include "queue.h"
#include "task.hpp"

class LoggerTask : public Task
{
public:
    LoggerTask(QueueHandle_t logQueue, QueueHandle_t blackboxMailbox)
        : logQueue(logQueue), blackboxMailbox(blackboxMailbox)
    {
    }

private:
    void run() override;

    BlackboxRecorder recorder;
    QueueHandle_t logQueue;
    QueueHandle_t blackboxMailbox;
};

#endif
