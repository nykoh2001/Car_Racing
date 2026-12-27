#ifndef APP_HPP
#define APP_HPP

/* Entry point of the application layer. main.c calls App_Start() before the scheduler starts. */
#ifdef __cplusplus
#include "FreeRTOS.h"
#include "queue.h"

struct AppQueues
{
    QueueHandle_t input;           // InputEvent
    QueueHandle_t command;         // const ICommand*
    QueueHandle_t lightMailbox;    // LightState
    QueueHandle_t statusMailbox;   // GameStatus
    QueueHandle_t combo;           // GameEvent
    QueueHandle_t log;             // GameEvent
    QueueHandle_t blackboxMailbox; // BlackboxData
};

const AppQueues& appQueues();

extern "C" {
#endif

void App_Start(void);

/* Stops the firmware and writes the reason to the UART. Does not return. */
void App_Panic(const char* reason);

#ifdef __cplusplus
}
#endif
#endif
