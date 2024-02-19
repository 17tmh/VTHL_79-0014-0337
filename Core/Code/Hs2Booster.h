#ifndef HS2BOOSTER_H_
#define HS2BOOSTER_H_

#include <stdint.h>

typedef enum BoosterNumber_t_tag
{
    BOOSTERS_TWO,
    BOOSTERS_FOUR,
} BoosterNumber_t;

void Hs2BoosterInit(BoosterNumber_t number, uint32_t ticks);
void Hs2BoosterRun(BoosterNumber_t number);

#endif /* HS2BOOSTER_H_ */
