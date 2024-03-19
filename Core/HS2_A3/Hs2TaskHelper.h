#ifndef HS2TASKHELPER_H_
#define HS2TASKHELPER_H_

#include <stdbool.h>

void Hs2TaskHelper_Init();
void Hs2TaskHelper_DeInit();

bool Hs2TaskHelper_IsInitialized();
bool Hs2TaskHelper_IsRunning();

void Hs2TaskHelper_Start(void (*callback)());
void Hs2TaskHelper_Stop();

#endif /* HS2TASKHELPER_H_ */
