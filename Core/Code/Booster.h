#ifndef BOOSTER_H_
#define BOOSTER_H_

#include <stdint.h>
#include <stdbool.h>

typedef enum BoosterLevel_t_tag
{
    BOOSTER_LOW = 0,
    BOOSTER_BASE,
    BOOSTER_BOOST,
} BoosterLevel_t;

typedef struct Booster_t_tag
{
    BoosterLevel_t State;
    uint32_t       Counter;
    bool (*Input_IsHigh)();
    bool (*Input_RisingEdgeDetected)();
    void (*SetBooster)(BoosterLevel_t level);
} Booster_t;

void BoosterSetTicks(uint32_t ticks);
void BoosterCapacitorPump();

void BoosterInit(Booster_t* me, bool (*Input_IsHigh)(), bool (*Input_RisingEdgeDetected)(),
                 void (*SetBooster)(BoosterLevel_t level));
void BoosterRun(Booster_t* me);

#endif /* BOOSTER_H_ */
