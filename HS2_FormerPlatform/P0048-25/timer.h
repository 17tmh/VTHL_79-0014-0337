//--------------------------------------------------------------------------------
//
// Modul	: Timer.H
// Autor	: Bert Brahmer, H+L hydraulic, D71277 Rutesheim
// Inhalt	: Header für Timer Modul
//
// Datum    : 02.07.02/Hai (in Arbeit)
//
// Datum    : 31.07.02/Bra P0047-02
//
// Keine statischen Initialisierungen mehr.
// Variablen müssen explizit in "InitVariables" initialisiert werden !!!
//
//--------------------------------------------------------------------------------

#define mTIMER_GET_TMR0RUN (ubTimerFlag & 0x01)
#define mTIMER_GET_TMR1RUN (ubTimerFlag & 0x02)
#define mTIMER_GET_TMR2RUN (ubTimerFlag & 0x04)
#define mTIMER_GET_TMR3RUN (ubTimerFlag & 0x08)

#define mTIMER_SET_TMR0RUN (ubTimerFlag |= 0x01)
#define mTIMER_SET_TMR1RUN (ubTimerFlag |= 0x02)
#define mTIMER_SET_TMR2RUN (ubTimerFlag |= 0x04)
#define mTIMER_SET_TMR3RUN (ubTimerFlag |= 0x08)

#define mTIMER_CLR_TMR0RUN (ubTimerFlag &= ~0x01)
#define mTIMER_CLR_TMR1RUN (ubTimerFlag &= ~0x02)
#define mTIMER_CLR_TMR2RUN (ubTimerFlag &= ~0x04)
#define mTIMER_CLR_TMR3RUN (ubTimerFlag &= ~0x08)

uint8_t  ubTimer0;
uint8_t  ubTimer1;
uint8_t  ubBoostTimer0;
uint8_t  ubBoostTimer1;
uint8_t  ubBoostTimer2;
uint8_t  ubBoostTimer3;
uint16_t uwTimer2;
uint16_t uwTimer3;
uint16_t ubTimer1msPrescale;
uint8_t  ubTimerFlag; // ubTimerFlag.0 = TMR0RUN
                      // ubTimerFlag.1 = TMR1RUN
                      // ubTimerFlag.2 = TMR2RUN
                      // ubTimerFlag.3 = TMR3RUN
                      // ubTimerFlag.4..7 = frei

//---------------------------- Ende: TIMER.C -----------------------------------------
