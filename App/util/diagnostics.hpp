#ifndef DIAGNOSTICS_HPP
#define DIAGNOSTICS_HPP

#include <stdint.h>

/* Measurements for the report printed at every game over. Each field has exactly one
 * writing task and is only read by the report, so there is no lock; a value read while
 * it changes is at worst one sample old. No game logic depends on them. */
namespace Diag
{
struct Latency
{
    uint32_t count;
    uint32_t totalUs;
    uint32_t maxUs;

    void add(uint32_t us)
    {
        ++count;
        totalUs += us;
        maxUs = us > maxUs ? us : maxUs;
    }
};

struct Counters
{
    uint32_t inputDrops;        // InputTask
    uint32_t guiCommandDrops;   // GUI task
    uint32_t comboCommandDrops; // ComboTask
    uint32_t comboEventDrops;   // GameTask
    uint32_t logEventDrops;     // GameTask
    Latency toGame;             // GameTask: tilt detected -> handled by the game
    Latency toGui;              // GUI task: tilt detected -> new state reaches the view
};

extern Counters counters;

void init();                      // starts the cycle counter
uint32_t now();                   // CPU cycles, never 0
uint32_t usSince(uint32_t stamp); // valid for up to about 25 s
void report();                    // prints over UART; called from LoggerTask only
} // namespace Diag

#endif
