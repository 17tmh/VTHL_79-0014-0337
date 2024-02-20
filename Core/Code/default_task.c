#include "default_task.h"
#include "Adc.h"
#include "testing.h"
#include <stdbool.h>

void default_task()
{
    static bool firstRun = true;

    if (firstRun)
    {
        test_ResetStopwatchFine1();
        firstRun = false;
    }

    test_pin0_toggle();

    test_pin1_toggle();
    test_StartStopwatchFine1();
    adc_run();
    test_pin1_toggle();
    test_StopStopwatchFine1();
}
