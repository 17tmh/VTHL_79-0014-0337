#include "P0337_40.h"

#include "Hs2DIn.h"
#include "Hs2DOut.h"
#include "Hs2BoostOut.h"
#include "Hs2DipSwitsch.h"
#include "Hs2Adc.h"
#include "Hs2Rs232.h"
#include "Hs2TaskHelper.h"

#include <stdint.h>
#include <stdbool.h>
#include "stm32g0xx_hal.h"

#define HS2A2_FW_VERSION_MAJOR 47
#define HS2A2_FW_VERSION_MINOR 33

#define HS2A3_FW_VERSION_MAJOR 37 // actually 337, but does not fit in uint8_t
#define HS2A3_FW_VERSION_MINOR 40

uint8_t P0337_40_GetVersionMajor()
{
    return HS2A2_FW_VERSION_MAJOR;
}
uint8_t P0337_40_GetVersionMinor()
{
    return HS2A2_FW_VERSION_MINOR;
}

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

#define MC_STATE_BASIC_UNLOCKED ((MC_CYCLE_BASIC << 8) | MC_CYCLE_BASIC_UNLOCKED)
#define MC_STATE_BASIC_LOCKED   ((MC_CYCLE_BASIC << 8) | MC_CYCLE_BASIC_LOCKED)
#define MC_STATE_BASIC_READY    ((MC_CYCLE_BASIC << 8) | MC_CYCLE_BASIC_READY)

#define MC_STATE_HOME           ((MC_CYCLE_HOME << 8) | MC_CYCLE_HOME_START)
#define MC_STATE_HOME_F_UP      ((MC_CYCLE_HOME << 8) | MC_CYCLE_HOME_F_UP)
#define MC_STATE_HOME_F_UP_WAIT ((MC_CYCLE_HOME << 8) | MC_CYCLE_HOME_F_UP_WAIT)
#define MC_STATE_HOME_SEEK_1    ((MC_CYCLE_HOME << 8) | MC_CYCLE_HOME_SEEK_1)
#define MC_STATE_HOME_SEEK_2    ((MC_CYCLE_HOME << 8) | MC_CYCLE_HOME_SEEK_2)
#define MC_STATE_HOME_READY     ((MC_CYCLE_HOME << 8) | MC_CYCLE_HOME_READY)
#define MC_STATE_HOME_TIMEOUT   ((MC_CYCLE_HOME << 8) | MC_CYCLE_HOME_TIMEOUT)

#define MC_STATE_PUNCH             ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_START0)
#define MC_STATE_PUNCH_START1_WAIT ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_START1_WAIT)
#define MC_STATE_PUNCH_START1      ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_START1)
#define MC_STATE_PUNCH_DOWN        ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_DOWN)
#define MC_STATE_PUNCH_UT          ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_UT)
#define MC_STATE_PUNCH_UP          ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_UP)
#define MC_STATE_PUNCH_READY       ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_READY)
#define MC_STATE_PUNCH_OT          ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_OT)
#define MC_STATE_PUNCH_TIMEOUT     ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_TIMEOUT)

#define MC_STATE_FORM             ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_START0)
#define MC_STATE_FORM_START1_WAIT ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_START1_WAIT)
#define MC_STATE_FORM_START1      ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_START1)
#define MC_STATE_FORM_DOWN        ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_DOWN)
#define MC_STATE_FORM_UT_WAIT     ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_UT_WAIT)
#define MC_STATE_FORM_UT          ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_UT)
#define MC_STATE_FORM_UP          ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_UP)
#define MC_STATE_FORM_READY       ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_READY)
#define MC_STATE_FORM_OT          ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_OT)
#define MC_STATE_FORM_TIMEOUT     ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_TIMEOUT)

#define MC_STATE_JOG      ((MC_CYCLE_JOG << 8) | MC_CYCLE_JOG_START)
#define MC_STATE_JOG_WAIT ((MC_CYCLE_JOG << 8) | MC_CYCLE_JOG_WAIT)
#define MC_STATE_JOG_S_DN ((MC_CYCLE_JOG << 8) | MC_CYCLE_JOG_S_DN)
#define MC_STATE_JOG_S_UP ((MC_CYCLE_JOG << 8) | MC_CYCLE_JOG_S_UP)

#define MC_STATE_SEEK         ((MC_CYCLE_SEEK << 8) | MC_CYCLE_SEEK_START)
#define MC_STATE_SEEK_DOWN    ((MC_CYCLE_SEEK << 8) | MC_CYCLE_SEEK_DOWN)
#define MC_STATE_SEEK_UP      ((MC_CYCLE_SEEK << 8) | MC_CYCLE_SEEK_UP)
#define MC_STATE_SEEK_END     ((MC_CYCLE_SEEK << 8) | MC_CYCLE_SEEK_END)
#define MC_STATE_SEEK_TIMEOUT ((MC_CYCLE_SEEK << 8) | MC_CYCLE_SEEK_TIMEOUT)

#define MC_STATE_OSC1         ((MC_CYCLE_OSC1 << 8) | MC_CYCLE_OSC1_START)
#define MC_STATE_OSC1_DOWN    ((MC_CYCLE_OSC1 << 8) | MC_CYCLE_OSC1_DOWN)
#define MC_STATE_OSC1_UP      ((MC_CYCLE_OSC1 << 8) | MC_CYCLE_OSC1_UP)
#define MC_STATE_OSC1_END     ((MC_CYCLE_OSC1 << 8) | MC_CYCLE_OSC1_END)
#define MC_STATE_OSC1_TIMEOUT ((MC_CYCLE_OSC1 << 8) | MC_CYCLE_OSC1_TIMEOUT)

#define MC_STATE_OSC2         ((MC_CYCLE_OSC2 << 8) | MC_CYCLE_OSC2_START)
#define MC_STATE_OSC2_DOWN    ((MC_CYCLE_OSC2 << 8) | MC_CYCLE_OSC2_DOWN)
#define MC_STATE_OSC2_UP      ((MC_CYCLE_OSC2 << 8) | MC_CYCLE_OSC2_UP)
#define MC_STATE_OSC2_END     ((MC_CYCLE_OSC2 << 8) | MC_CYCLE_OSC2_END)
#define MC_STATE_OSC2_TIMEOUT ((MC_CYCLE_OSC2 << 8) | MC_CYCLE_OSC2_TIMEOUT)

#define MC_STATE_OSC3         ((MC_CYCLE_OSC3 << 8) | MC_CYCLE_OSC3_START)
#define MC_STATE_OSC3_DOWN    ((MC_CYCLE_OSC3 << 8) | MC_CYCLE_OSC3_DOWN)
#define MC_STATE_OSC3_UP      ((MC_CYCLE_OSC3 << 8) | MC_CYCLE_OSC3_UP)
#define MC_STATE_OSC3_END     ((MC_CYCLE_OSC3 << 8) | MC_CYCLE_OSC3_END)
#define MC_STATE_OSC3_TIMEOUT ((MC_CYCLE_OSC3 << 8) | MC_CYCLE_OSC3_TIMEOUT)

#define mMC_SET_STATE(x)                                                                           \
    ubMcCycle = (x >> 8);                                                                          \
    ubMcState = (x & 0x0FF);

#define MC_CYCLE_BASIC 0x00
#define MC_CYCLE_HOME  0x01
#define MC_CYCLE_SEEK  0x02
#define MC_CYCLE_PUNCH 0x03
#define MC_CYCLE_FORM  0x04
#define MC_CYCLE_JOG   0x05
#define MC_CYCLE_OSC1  0x06
#define MC_CYCLE_OSC2  0x07
#define MC_CYCLE_OSC3  0x08

#define MC_CYCLE_BASIC_LOCKED   0x00
#define MC_CYCLE_BASIC_UNLOCKED 0x01
#define MC_CYCLE_BASIC_PARMOK   0x02
#define MC_CYCLE_BASIC_READY    0x03

#define MC_CYCLE_PUNCH_START0      0x00
#define MC_CYCLE_PUNCH_START1_WAIT 0x01
#define MC_CYCLE_PUNCH_START1      0x02
#define MC_CYCLE_PUNCH_DOWN        0x03
#define MC_CYCLE_PUNCH_UT          0x04
#define MC_CYCLE_PUNCH_UP          0x05
#define MC_CYCLE_PUNCH_READY       0x06
#define MC_CYCLE_PUNCH_OT          0x07
#define MC_CYCLE_PUNCH_TIMEOUT     0x08

#define MC_CYCLE_FORM_START0      0x00
#define MC_CYCLE_FORM_START1_WAIT 0x01
#define MC_CYCLE_FORM_START1      0x02
#define MC_CYCLE_FORM_DOWN        0x03
#define MC_CYCLE_FORM_UT_WAIT     0x04
#define MC_CYCLE_FORM_UT          0x05
#define MC_CYCLE_FORM_UP          0x06
#define MC_CYCLE_FORM_READY       0x07
#define MC_CYCLE_FORM_OT          0x08
#define MC_CYCLE_FORM_TIMEOUT     0x09

#define MC_CYCLE_JOG_START 0x00
#define MC_CYCLE_JOG_WAIT  0x01
#define MC_CYCLE_JOG_S_DN  0x02
#define MC_CYCLE_JOG_S_UP  0x04

#define MC_CYCLE_HOME_START     0x00
#define MC_CYCLE_HOME_F_UP      0x01
#define MC_CYCLE_HOME_F_UP_WAIT 0x02
#define MC_CYCLE_HOME_SEEK_1    0x03
#define MC_CYCLE_HOME_SEEK_2    0x04
#define MC_CYCLE_HOME_READY     0x05
#define MC_CYCLE_HOME_TIMEOUT   0x06

#define MC_CYCLE_SEEK_START   0x00
#define MC_CYCLE_SEEK_DOWN    0x01
#define MC_CYCLE_SEEK_UP      0x02
#define MC_CYCLE_SEEK_END     0x03
#define MC_CYCLE_SEEK_TIMEOUT 0x04

#define MC_CYCLE_OSC1_START   0x00
#define MC_CYCLE_OSC1_DOWN    0x01
#define MC_CYCLE_OSC1_UP      0x02
#define MC_CYCLE_OSC1_END     0x03
#define MC_CYCLE_OSC1_TIMEOUT 0x04

#define MC_CYCLE_OSC2_START   0x00
#define MC_CYCLE_OSC2_DOWN    0x01
#define MC_CYCLE_OSC2_UP      0x02
#define MC_CYCLE_OSC2_END     0x03
#define MC_CYCLE_OSC2_TIMEOUT 0x04

#define MC_CYCLE_OSC3_START   0x00
#define MC_CYCLE_OSC3_DOWN    0x01
#define MC_CYCLE_OSC3_UP      0x02
#define MC_CYCLE_OSC3_END     0x03
#define MC_CYCLE_OSC3_TIMEOUT 0x04

#define MC_SIGNAL_NOP          1
#define MC_SIGNAL_RESET        2
#define MC_SIGNAL_LOCK         3
#define MC_SIGNAL_UNLOCK       4
#define MC_SIGNAL_HOME         5
#define MC_SIGNAL_SEEK_UD_POS1 6
#define MC_SIGNAL_SEEK_UD_POS2 7

#define MC_SIGNAL_PUNCH    10
#define MC_SIGNAL_FORM     20
#define MC_SIGNAL_FORM_END 21

#define MC_SIGNAL_JOG_START 30
#define MC_SIGNAL_JOG_STOP  31
#define MC_SIGNAL_JOG_S_UP  32
#define MC_SIGNAL_JOG_S_DN  33

#define MC_SIGNAL_OSC_START 40
#define MC_SIGNAL_OSC_STOP  41

#define HS2_MSG_INIT           0
#define HS2_MSG_WAIT_REC       1
#define HS2_MSG_CHK_DATA       2
#define HS2_MSG_DATA_ERROR     3
#define HS2_MSG_PROCESS_DATA   4
#define HS2_MSG_TX_ACK         5
#define HS2_MSG_WAIT_TX_ACK_OK 6

#define HS2_STATUS1_NOERR    0
#define HS2_STATUS1_RX_CHK   1
#define HS2_STATUS1_CMD_ERR  2
#define HS2_STATUS1_PARMERR  3
#define HS2_STATUS1_STARTERR 4

#define HS2_STATUS1_PUNCH_BUSY       10
#define HS2_STATUS1_PUNCH_TMOUT_OTOT 11
#define HS2_STATUS1_PUNCH_TMOUT_OTUT 12
#define HS2_STATUS1_PUNCH_TMOUT_UTUT 13
#define HS2_STATUS1_PUNCH_TMOUT_UTOT 14
#define HS2_STATUS1_PUNCH_OK         19

#define HS2_STATUS1_FORM_BUSY       20
#define HS2_STATUS1_FORM_TMOUT_OTOT 21
#define HS2_STATUS1_FORM_TMOUT_UTOT 22
#define HS2_STATUS1_FORM_OK         29

#define HS2_STATUS1_HOME_BUSY     30
#define HS2_STATUS1_HOME_TMOUT_OT 31
#define HS2_STATUS1_HOME_TMOUT_UT 32
#define HS2_STATUS1_HOME_OK       39

#define HS2_STATUS1_SEEK_BUSY     40
#define HS2_STATUS1_SEEK_TMOUT_UT 41
#define HS2_STATUS1_SEEK_TMOUT_OT 42
#define HS2_STATUS1_SEEK_OK       49

#define HS2_STATUS1_OSC_BUSY       50
#define HS2_STATUS1_OSC_TMOUT_OTUT 51
#define HS2_STATUS1_OSC_TMOUT_UTOT 52

#define HS2_BOOST_REQ0 0x01
#define HS2_BOOST_REQ1 0x02
#define HS2_BOOST_REQ2 0x04
#define HS2_BOOST_REQ3 0x08

#define HS2_ACK_ERROR       0x80
#define HS2_ACK_BUSY        0xFF
#define HS2_REQ_WRITE_1BYTE 0x2F
#define HS2_REQ_READ        0x40
#define HS2_ACK_WRITE       0x60
#define HS2_ACK_RD1BYTE     0x4F

#define HS2_MAX_OBJECTS 0x1F

#define mHS2_GET_FLAG0_PARMOK  (ubParm_FLAG0 & 0x01)
#define mHS2_SET_FLAG0_PARMOK  (ubParm_FLAG0 |= 0x01)
#define mHS2_CLR_FLAG0_PARMOK  (ubParm_FLAG0 &= ~0x01)
#define mHS2_GET_FLAG0_HOMEOK  (ubParm_FLAG0 & 0x02)
#define mHS2_SET_FLAG0_HOMEOK  (ubParm_FLAG0 |= 0x02)
#define mHS2_CLR_FLAG0_HOMEOK  (ubParm_FLAG0 &= ~0x02)
#define mHS2_GET_FLAG0_RESERVE (ubParm_FLAG0 & 0x04)
#define mHS2_SET_FLAG0_RESERVE (ubParm_FLAG0 |= 0x04)
#define mHS2_CLR_FLAG0_RESERVE (ubParm_FLAG0 &= ~0x04)
#define mHS2_GET_FLAG0_HLTEST  (ubParm_FLAG0 & 0x08)
#define mHS2_SET_FLAG0_HLTEST  (ubParm_FLAG0 |= 0x08)
#define mHS2_CLR_FLAG0_HLTEST  (ubParm_FLAG0 &= ~0x08)

#define mHS2_GET_HS2_FLAG_ACK_BUSY   (ubHS2Flags & 0x01)
#define mHS2_SET_HS2_FLAG_ACK_BUSY   (ubHS2Flags |= 0x01)
#define mHS2_CLR_HS2_FLAG_ACK_BUSY   (ubHS2Flags &= ~0x01)
#define mHS2_GET_HS2_FLAG_OTTIMER    (ubHS2Flags & 0x02)
#define mHS2_SET_HS2_FLAG_OTTIMER    (ubHS2Flags |= 0x02)
#define mHS2_CLR_HS2_FLAG_OTTIMER    (ubHS2Flags &= ~0x02)
#define mHS2_GET_HS2_FLAG_PUNCHREQ   (ubHS2Flags & 0x04)
#define mHS2_SET_HS2_FLAG_PUNCHREQ   (ubHS2Flags |= 0x04)
#define mHS2_CLR_HS2_FLAG_PUNCHREQ   (ubHS2Flags &= ~0x04)
#define mHS2_GET_HS2_FLAG_FORMREQ    (ubHS2Flags & 0x08)
#define mHS2_SET_HS2_FLAG_FORMREQ    (ubHS2Flags |= 0x08)
#define mHS2_CLR_HS2_FLAG_FORMREQ    (ubHS2Flags &= ~0x08)
#define mHS2_GET_HS2_FLAG_SEEKFINISH (ubHS2Flags & 0x10)
#define mHS2_SET_HS2_FLAG_SEEKFINISH (ubHS2Flags |= 0x10)
#define mHS2_CLR_HS2_FLAG_SEEKFINISH (ubHS2Flags &= ~0x10)
#define mHS2_GET_HS2_FLAG_OTCORR     (ubHS2Flags & 0x20)
#define mHS2_SET_HS2_FLAG_OTCORR     (ubHS2Flags |= 0x20)
#define mHS2_CLR_HS2_FLAG_OTCORR     (ubHS2Flags &= ~0x20)
#define mHS2_GET_HS2_FLAG_ECO_BOOST  (ubHS2Flags & 0x40)
#define mHS2_SET_HS2_FLAG_ECO_BOOST  (ubHS2Flags |= 0x40)
#define mHS2_CLR_HS2_FLAG_ECO_BOOST  (ubHS2Flags &= ~0x40)
#define mHS2_GET_HS2_FLAG_NO_BOOST   (ubHS2Flags & 0x80)
#define mHS2_SET_HS2_FLAG_NO_BOOST   (ubHS2Flags |= 0x80)
#define mHS2_CLR_HS2_FLAG_NO_BOOST   (ubHS2Flags &= ~0x80)

#define mHS2_GET_HS2_FLAG_START_OSC (ubHS2Flags & 0x01)
#define mHS2_SET_HS2_FLAG_START_OSC (ubHS2Flags |= 0x01)
#define mHS2_CLR_HS2_FLAG_START_OSC (ubHS2Flags &= ~0x01)

#define HS2_CMD_RESET  0x00
#define HS2_CMD_HOME   0x01
#define HS2_CMD_SEEK   0x02
#define HS2_CMD_PUNCH  0x03
#define HS2_CMD_FORM   0x04
#define HS2_CMD_WHEEL  0x05
#define HS2_CMD_JOG    0x06
#define HS2_CMD_GETDA  0x10
#define HS2_CMD_LOCK   0x11
#define HS2_CMD_UNLOCK 0x12

#define HS2_CMD_GETDA_FWREV_MIN 0
#define HS2_CMD_GETDA_FWREV_MAJ 1

#define HS2_MODE_0  0x00
#define HS2_MODE_1  0x01
#define HS2_MODE_2  0x02
#define HS2_MODE_3  0x03
#define HS2_MODE_4  0x04
#define HS2_MODE_5  0x05
#define HS2_MODE_6  0x06
#define HS2_MODE_15 0x0F

#define mHS2_GET_MODE_MUT (ubParm_MODE == 0x00)
#define mHS2_GET_MODE_X   (ubParm_MODE == 0x01)
#define mHS2_GET_MODE_MOT (ubParm_MODE == 0x02)
#define mHS2_GET_MODE_ECO (ubParm_MODE == 0x03)

#define HS2_REFPOS1      180
#define HS2_REFPOS2      200
#define HS2_BOOSTTIME_35 17

#define mHS2_GET_DOUT_L1_DOWN (ubParm_DOUT0 & 0x01)
#define mHS2_SET_DOUT_L1_DOWN (ubParm_DOUT0 |= 0x01)
#define mHS2_CLR_DOUT_L1_DOWN (ubParm_DOUT0 &= ~0x01)
#define mHS2_GET_DOUT_L2_UP   (ubParm_DOUT0 & 0x02)
#define mHS2_SET_DOUT_L2_UP   (ubParm_DOUT0 |= 0x02)
#define mHS2_CLR_DOUT_L2_UP   (ubParm_DOUT0 &= ~0x02)
#define mHS2_GET_DOUT_RAM_UT  (ubParm_DOUT0 & 0x04)
#define mHS2_SET_DOUT_RAM_UT  (ubParm_DOUT0 |= 0x04)
#define mHS2_CLR_DOUT_RAM_UT  (ubParm_DOUT0 &= ~0x04)
#define mHS2_GET_DOUT_SCODE_0 (ubParm_DOUT0 & 0x10)
#define mHS2_SET_DOUT_SCODE_0 (ubParm_DOUT0 |= 0x10)
#define mHS2_CLR_DOUT_SCODE_0 (ubParm_DOUT0 &= ~0x10)
#define mHS2_GET_DOUT_SCODE_1 (ubParm_DOUT0 & 0x20)
#define mHS2_SET_DOUT_SCODE_1 (ubParm_DOUT0 |= 0x20)
#define mHS2_CLR_DOUT_SCODE_1 (ubParm_DOUT0 &= ~0x20)
#define mHS2_GET_DOUT_READY   (ubParm_DOUT0 & 0x40)
#define mHS2_SET_DOUT_READY   (ubParm_DOUT0 |= 0x40)
#define mHS2_CLR_DOUT_READY   (ubParm_DOUT0 &= ~0x40)
#define mHS2_GET_DOUT_NOERROR (ubParm_DOUT0 & 0x80)
#define mHS2_SET_DOUT_NOERROR (ubParm_DOUT0 |= 0x80)
#define mHS2_CLR_DOUT_NOERROR (ubParm_DOUT0 &= ~0x80)
#define mHS2_CLR_DOUT0_ALL    (ubParm_DOUT0 = 0x00)
#define mHS2_CLR_DOUT0_VALVES                                                                      \
    mHS2_CLR_DOUT_L1_DOWN;                                                                         \
    mHS2_CLR_DOUT_L2_UP;

#define mHS2_SET_ENABLE_BOOSTER (Hs2BoostOut_ENABLE())
#define mHS2_CLR_ENABLE_BOOSTER (Hs2BoostOut_DISABLE())

#define mHS2_GET_BOOSTREQ_0 (ubParm_BOOSTREQ & 0x01)
#define mHS2_SET_BOOSTREQ_0 (ubParm_BOOSTREQ |= 0x01)
#define mHS2_CLR_BOOSTREQ_0 (ubParm_BOOSTREQ &= ~0x01)

#define mHS2_GET_BOOSTREQ_1 (ubParm_BOOSTREQ & 0x02)
#define mHS2_SET_BOOSTREQ_1 (ubParm_BOOSTREQ |= 0x02)
#define mHS2_CLR_BOOSTREQ_1 (ubParm_BOOSTREQ &= ~0x02)

#define mHS2_GET_BOOSTREQ_2 (ubParm_BOOSTREQ & 0x04)
#define mHS2_SET_BOOSTREQ_2 (ubParm_BOOSTREQ |= 0x04)
#define mHS2_CLR_BOOSTREQ_2 (ubParm_BOOSTREQ &= ~0x04)

#define mHS2_GET_BOOSTREQ_3 (ubParm_BOOSTREQ & 0x08)
#define mHS2_SET_BOOSTREQ_3 (ubParm_BOOSTREQ |= 0x08)
#define mHS2_CLR_BOOSTREQ_3 (ubParm_BOOSTREQ &= ~0x08)

#define mHS2_GET_DIN_RUN    (ubParm_DIN0 & 0x01)
#define mHS2_GET_DIN_STEN   (ubParm_DIN0 & 0x02)
#define mHS2_GET_DIN_START1 (ubParm_DIN0 & 0x04)
#define mHS2_GET_DIN_START2 (ubParm_DIN0 & 0x08)
#define mHS2_GET_DIN_UT     (ubParm_DIN0 & 0x10)
#define mHS2_GET_DIN_OT     (ubParm_DIN0 & 0x20)

#define mHS2_GET_DIN_RUN_OLD    (ubDIN0_OLD & 0x01)
#define mHS2_GET_DIN_START1_OLD (ubDIN0_OLD & 0x04)
#define mHS2_GET_DIN_START2_OLD (ubDIN0_OLD & 0x08)

#define mHS2_SET_STATUS0(x) (ubParm_STATUS0 = x)
#define mHS2_GET_STATUS0    (ubParm_STATUS0)
#define mHS2_SET_STATUS1(x) (ubParm_STATUS1 = x)
#define mHS2_GET_STATUS1    (ubParm_STATUS1)

static uint8_t  ubTimer0          = 0;
static uint8_t  ubTimerBoostLimit = 80;
static uint8_t  ubTimer1;
static uint16_t uwTimer2;
static uint16_t uwTimer3;
static uint16_t ubTimer1msPrescale;
static uint8_t  ubTimerFlag;
static uint8_t  ubMcCycle;
static uint8_t  ubMcState;
static uint8_t  ubParm_CMD0;
static uint8_t  ubParm_res01;
static uint8_t  ubParm_PARM0;
static uint8_t  ubParm_res03;
static uint8_t  ubParm_res04;
static uint8_t  ubParm_SPC_DAT;
static uint8_t  ubParm_MODE;
static uint8_t  ubParm_FLAG0;
static uint8_t  ubParm_STATUS0;
static uint8_t  ubParm_STATUS1;
static uint16_t uwParm_RAMPOS;
static uint8_t  ubParm_DIN0;
static uint8_t  ubParm_UTREACHED;
static uint8_t  ubParm_DOUT0;
static uint8_t  ubParm_BOOSTREQ;
static uint16_t uwParm_POS1;
static uint16_t uwParm_POS2;
static uint16_t uwParm_POS5;
static uint16_t uwParm_POS6;
static uint8_t  ubParm_TIME2;
static uint8_t  ubParm_PARM_BOOST;
static uint8_t  ubParm_PARM_OT1;
static uint8_t  ubParm_PARM_UT1;
static uint8_t  ubParm_PARM_OT2;
static uint8_t  ubParm_PARM_UT2;
static uint16_t uwParm_POS_OT;
static uint8_t  ubDilSwitch;
static uint8_t  ubDIN0_OLD;
static uint8_t  ubHS2Flags  = 0;
static uint8_t  ubHS2Flags2 = 0;
static uint8_t  ubBoostCounter;
static uint8_t  ubBoostsIn2s;
static uint16_t uwNoBoostTime;
static uint8_t  ubQueuePrescale;
static uint8_t  ubBoostQueue[50];
static uint8_t  ubQueueIndex;

static void ResetVariables();

static void McycleStateMachine(uint8_t ubSignal);
static void McycleBasicStateMachine(uint8_t ubSignal);
static void McyclePunchStateMachine(uint8_t ubSignal);
static void McycleFormStateMachine(uint8_t ubSignal);
static void McycleOszillate1Statemachine(uint8_t ubSignal);
static void McycleOszillate2Statemachine(uint8_t ubSignal);
static void McycleOszillate3Statemachine(uint8_t ubSignal);

static void    Hs2InitVariables();
static void    Hs2InitParameters();
static void    Hs2GenerateBoosterSignal();
static void    Hs2ReadDINs();
static void    Hs2WriteDOUTs();
static void    Hs2ReadAIN0();
static uint8_t Hs2GetSignal();
static void    Hs2ParmSet1();

static void    Selftest();
static uint8_t SelftestBoost01();
static uint8_t SelftestBoost23();
static uint8_t SelftestDout014();
static uint8_t SelftestDout235();
static uint8_t SelftestDout67Ana0();
static uint8_t SelftestComRS232();

static void ResetVariables()
{
    ubParm_CMD0       = 0;
    ubParm_res01      = 0;
    ubParm_PARM0      = 0;
    ubParm_res03      = 0;
    ubParm_res04      = 0;
    ubParm_SPC_DAT    = 0;
    ubParm_MODE       = 0;
    ubParm_FLAG0      = 0;
    ubParm_STATUS0    = 0;
    ubParm_STATUS1    = 0;
    uwParm_RAMPOS     = 0;
    ubParm_DIN0       = 0;
    ubParm_UTREACHED  = 0;
    ubParm_DOUT0      = 0;
    ubParm_BOOSTREQ   = 0;
    uwParm_POS1       = 0;
    uwParm_POS2       = 0;
    uwParm_POS5       = 0;
    uwParm_POS6       = 0;
    ubParm_TIME2      = 0;
    ubParm_PARM_BOOST = 0;
    ubParm_PARM_OT1   = 0;
    ubParm_PARM_UT1   = 0;
    ubParm_PARM_OT2   = 0;
    ubParm_PARM_UT2   = 0;
    uwParm_POS_OT     = 0;
}

static void timer0_isr()
{
    uint8_t ubIndex;

    if (mTIMER_GET_TMR0RUN)
    {
        if (ubTimer0)
            --ubTimer0;
        if (ubTimer0 == 0)
            mTIMER_CLR_TMR0RUN;
    }

    if (mTIMER_GET_TMR1RUN)
    {
        if (ubTimer1)
            --ubTimer1;
        if (ubTimer1 == 0)
        {
            mTIMER_CLR_TMR1RUN;
            Hs2BoostOut_BOOST0_RESET();
            Hs2BoostOut_BOOST1_RESET();
            Hs2BoostOut_BOOST2_RESET();
            Hs2BoostOut_BOOST3_RESET();
        }
    }

    ++ubTimer1msPrescale;
    if (ubTimer1msPrescale >= 5)
    {
        ubTimer1msPrescale = 0;

        if (mTIMER_GET_TMR2RUN)
        {
            if (uwTimer2)
                --uwTimer2;
            if (uwTimer2 == 0)
                mTIMER_CLR_TMR2RUN;
        }

        if (mTIMER_GET_TMR3RUN)
        {
            if (uwTimer3)
                --uwTimer3;
            if (uwTimer3 == 0)
                mTIMER_CLR_TMR3RUN;
        }

        ubQueuePrescale++;

        if (ubQueuePrescale >= 40)
        {
            ubBoostQueue[ubQueueIndex] = ubBoostCounter;

            ubIndex = ubQueueIndex + 1;

            if (ubIndex == 50)
                ubIndex = 0;

            ubBoostsIn2s -= ubBoostQueue[ubIndex];

            ubBoostsIn2s += ubBoostQueue[ubQueueIndex];

            ubBoostCounter = 0;

            ubQueueIndex++;

            if (ubQueueIndex == 50)
            {
                ubQueueIndex = 0;
            }

            if (ubBoostsIn2s >= 80)
            {
                mHS2_SET_HS2_FLAG_NO_BOOST;
            }
            else
            {
                mHS2_CLR_HS2_FLAG_NO_BOOST;
            }

            ubQueuePrescale = 0;
        }
    }
}

static void Hs2InitVariables()
{
    uint8_t ubCnt;

    ubMcCycle = MC_CYCLE_BASIC;
    ubMcState = MC_CYCLE_BASIC_LOCKED;

    ubTimer0           = 0;
    ubTimer1           = 0;
    uwTimer2           = 0;
    uwTimer3           = 0;
    ubTimer1msPrescale = 0;
    ubTimerFlag        = 0;

    ubDIN0_OLD = 0;

    ResetVariables();

    mHS2_CLR_ENABLE_BOOSTER;
    ubParm_PARM_BOOST = 4 * 5;

    ubDIN0_OLD   = 0;
    ubParm_DOUT0 = 0;
    ubHS2Flags   = 0;
    ubHS2Flags2  = 0;
    ubDilSwitch  = 0;

    for (ubCnt = 0; ubCnt < 50; ubCnt++)
    {
        ubBoostQueue[ubCnt] = 0;
    }

    ubBoostCounter  = 0;
    ubBoostsIn2s    = 0;
    uwNoBoostTime   = 0;
    ubQueuePrescale = 0;
    ubQueueIndex    = 0;

    return;
}

static void Hs2InitParameters()
{
    mHS2_CLR_ENABLE_BOOSTER;
    ubParm_PARM_BOOST = 4 * 5;
    ubParm_MODE       = ubDilSwitch;
    switch (ubParm_MODE)
    {
    case HS2_MODE_0:

        Hs2ParmSet1();
        mHS2_SET_FLAG0_PARMOK;
        mHS2_SET_ENABLE_BOOSTER;
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;

    case HS2_MODE_2:

        Hs2ParmSet1();
        mHS2_SET_FLAG0_PARMOK;
        mHS2_SET_ENABLE_BOOSTER;
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;

    case HS2_MODE_3:

        Hs2ParmSet1();
        mHS2_SET_FLAG0_PARMOK;
        mHS2_SET_ENABLE_BOOSTER;
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;

    case HS2_MODE_4:

        Hs2ParmSet1();
        mHS2_SET_FLAG0_PARMOK;
        mHS2_SET_ENABLE_BOOSTER;
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;

    case HS2_MODE_5:

        Hs2ParmSet1();
        mHS2_SET_FLAG0_PARMOK;
        mHS2_SET_ENABLE_BOOSTER;
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;

    case HS2_MODE_6:

        Hs2ParmSet1();
        mHS2_SET_FLAG0_PARMOK;
        mHS2_SET_ENABLE_BOOSTER;
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;

    case HS2_MODE_15:
        Selftest();
        break;

    default:

        Hs2ParmSet1();
        mHS2_CLR_ENABLE_BOOSTER;
        break;
    }

    ubDIN0_OLD   = 0;
    ubParm_DOUT0 = 0;
    ubHS2Flags   = 0;
    return;
}

static void Hs2ParmSet1()
{
    uwParm_POS1      = 1;
    uwParm_POS2      = 1;
    uwParm_POS5      = 1;
    uwParm_POS6      = 1;
    ubParm_PARM_OT1  = 1;
    ubParm_PARM_UT1  = 1;
    ubParm_PARM_OT2  = 1;
    ubParm_PARM_UT2  = 1;
    ubParm_UTREACHED = 1;
    return;
}

static void Hs2ReadDINs()
{
    if (Hs2DipSwitch_DIPVAL1_GET())
        (ubDilSwitch |= 0x01);
    else
        (ubDilSwitch &= ~0x01);

    if (Hs2DipSwitch_DIPVAL2_GET())
        (ubDilSwitch |= 0x02);
    else
        (ubDilSwitch &= ~0x02);

    if (Hs2DipSwitch_DIPVAL4_GET())
        (ubDilSwitch |= 0x04);
    else
        (ubDilSwitch &= ~0x04);

    if (Hs2DipSwitch_DIPVAL8_GET())
        (ubDilSwitch |= 0x08);
    else
        (ubDilSwitch &= ~0x08);

    if (Hs2DIn_DIN0_GET())
        (ubParm_DIN0 |= 0x01);
    else
        (ubParm_DIN0 &= ~0x01);

    if (Hs2DIn_DIN1_GET())
        (ubParm_DIN0 |= 0x02);
    else
        (ubParm_DIN0 &= ~0x02);

    if (Hs2DIn_DIN2_GET())
        (ubParm_DIN0 |= 0x04);
    else
        (ubParm_DIN0 &= ~0x04);

    if (Hs2DIn_DIN3_GET())
        (ubParm_DIN0 |= 0x08);
    else
        (ubParm_DIN0 &= ~0x08);

    if (Hs2DIn_DIN4_GET())
        (ubParm_DIN0 |= 0x10);
    else
        (ubParm_DIN0 &= ~0x10);

    if (Hs2DIn_DIN5_GET())
        (ubParm_DIN0 |= 0x20);
    else
        (ubParm_DIN0 &= ~0x20);
}

static void Hs2WriteDOUTs()
{
    __disable_irq();

    if (ubParm_DOUT0 & 0x01)
        Hs2DOut_DOUT0_SET();
    else
        Hs2DOut_DOUT0_RESET();

    if (ubParm_DOUT0 & 0x02)
        Hs2DOut_DOUT1_SET();
    else
        Hs2DOut_DOUT1_RESET();

    if (ubParm_DOUT0 & 0x04)
        Hs2DOut_DOUT2_SET();
    else
        Hs2DOut_DOUT2_RESET();

    if (ubParm_DOUT0 & 0x08)
        Hs2DOut_DOUT3_SET();
    else
        Hs2DOut_DOUT3_RESET();

    if (ubParm_DOUT0 & 0x10)
        Hs2DOut_DOUT4_SET();
    else
        Hs2DOut_DOUT4_RESET();

    if (ubParm_DOUT0 & 0x20)
        Hs2DOut_DOUT5_SET();
    else
        Hs2DOut_DOUT5_RESET();

    if (ubParm_DOUT0 & 0x40)
        Hs2DOut_DOUT6_SET();
    else
        Hs2DOut_DOUT6_RESET();

    if (ubParm_DOUT0 & 0x80)
        Hs2DOut_DOUT7_SET();
    else
        Hs2DOut_DOUT7_RESET();

    __enable_irq();
}

static void Hs2ReadAIN0()
{
    static uint16_t uwBuf[4];

    uwBuf[3] = uwBuf[2];
    uwBuf[2] = uwBuf[1];
    uwBuf[1] = uwBuf[0];
    uwBuf[0] = (uint16_t)Hs2Adc_GetAin0();

    uwParm_RAMPOS = uwBuf[0] + uwBuf[1] + uwBuf[2] + uwBuf[3];
}

static uint8_t Hs2GetSignal()
{
    uint8_t ubSig;

    ubSig = MC_SIGNAL_NOP;

    if (mHS2_GET_HS2_FLAG_SEEKFINISH)
    {
        mHS2_CLR_HS2_FLAG_SEEKFINISH;

        if (mHS2_GET_HS2_FLAG_PUNCHREQ && mHS2_GET_DIN_START1)
        {
            ubSig = MC_SIGNAL_PUNCH;
        }

        if (mHS2_GET_HS2_FLAG_FORMREQ && mHS2_GET_DIN_START2)
        {
            ubSig = MC_SIGNAL_FORM;
        }
    }

    if (mHS2_GET_DIN_START1 && mHS2_GET_DIN_START2)
        return (MC_SIGNAL_NOP);

    if (mHS2_GET_DIN_START1 && !mHS2_GET_DIN_START1_OLD)
    {
        if (mHS2_GET_DIN_STEN)
        {
            switch (ubParm_MODE)
            {
            case 4:
            case 5:
            case 6:
                mHS2_SET_HS2_FLAG_START_OSC;
                ubSig = MC_SIGNAL_OSC_START;
                break;
            default:
                ubSig = MC_SIGNAL_PUNCH;
                mHS2_SET_HS2_FLAG_PUNCHREQ;
                break;
            }
        }
        else
        {
            return (MC_SIGNAL_NOP);
        }
    }

    if (!mHS2_GET_DIN_START1 && mHS2_GET_DIN_START1_OLD)
    {
        ubSig = MC_SIGNAL_OSC_STOP;
    }

    if (mHS2_GET_DIN_START2 && !mHS2_GET_DIN_START2_OLD)
    {
        if (mHS2_GET_DIN_STEN)
        {
            ubSig = MC_SIGNAL_FORM;
            mHS2_SET_HS2_FLAG_FORMREQ;
        }
        else
        {
            return (MC_SIGNAL_NOP);
        }
    }

    if (!mHS2_GET_DIN_START2 && mHS2_GET_DIN_START2_OLD)
    {
        ubSig = MC_SIGNAL_FORM_END;
    }

    return ubSig;
}

static void Hs2GenerateBoosterSignal()
{
    __disable_irq();

    if (!mTIMER_GET_TMR1RUN && ubParm_BOOSTREQ)
    {
        if (mHS2_GET_HS2_FLAG_NO_BOOST)
        {
            ubParm_BOOSTREQ = 0;
        }
        else
        {
            ubBoostCounter++;

            switch (ubParm_BOOSTREQ)
            {
            case HS2_BOOST_REQ0:

                mHS2_CLR_BOOSTREQ_0;
                Hs2BoostOut_BOOST0_SET();
                break;

            case HS2_BOOST_REQ1:

                mHS2_CLR_BOOSTREQ_1;
                Hs2BoostOut_BOOST1_SET();
                break;

            case HS2_BOOST_REQ2:

                mHS2_CLR_BOOSTREQ_2;
                Hs2BoostOut_BOOST2_SET();
                break;

            case HS2_BOOST_REQ3:

                mHS2_CLR_BOOSTREQ_3;
                Hs2BoostOut_BOOST3_SET();
                break;

            default:
                ubParm_BOOSTREQ = 0;
                break;
            }

            if (mHS2_GET_HS2_FLAG_ECO_BOOST)
            {
                ubTimer1 = HS2_BOOSTTIME_35;
                mHS2_CLR_HS2_FLAG_ECO_BOOST;
            }
            else
            {
                ubTimer1 = ubParm_PARM_BOOST;
            }
            mTIMER_SET_TMR1RUN;
        }
    }

    __enable_irq();
}

static void McycleStateMachine(uint8_t ubSignal)
{
    switch (ubSignal)
    {
    case MC_SIGNAL_LOCK:

        mHS2_CLR_DOUT0_ALL;
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        break;

    case MC_SIGNAL_UNLOCK:

        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;
    default:

        break;
    }

    switch (ubMcCycle)
    {
    case MC_CYCLE_BASIC:

        McycleBasicStateMachine(ubSignal);
        break;

    case MC_CYCLE_HOME:

        break;

    case MC_CYCLE_SEEK:

        break;

    case MC_CYCLE_PUNCH:

        McyclePunchStateMachine(ubSignal);
        break;

    case MC_CYCLE_FORM:

        McycleFormStateMachine(ubSignal);
        break;

    case MC_CYCLE_JOG:

        break;

    case MC_CYCLE_OSC1:
        McycleOszillate1Statemachine(ubSignal);
        break;

    case MC_CYCLE_OSC2:
        McycleOszillate2Statemachine(ubSignal);
        break;

    case MC_CYCLE_OSC3:
        McycleOszillate3Statemachine(ubSignal);
        break;
    default:

        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        break;
    }

    return;
}

static void McycleBasicStateMachine(uint8_t ubSignal)
{
    if (ubMcCycle != MC_CYCLE_BASIC)
        return;

    switch (ubMcState)
    {
    case MC_CYCLE_BASIC_LOCKED:

        mHS2_CLR_DOUT0_ALL;
        Hs2BoostOut_BOOST0_RESET();
        Hs2BoostOut_BOOST1_RESET();
        Hs2BoostOut_BOOST2_RESET();
        Hs2BoostOut_BOOST3_RESET();
        switch (ubParm_STATUS1)
        {
        case 11:
            mHS2_CLR_DOUT_SCODE_0;
            mHS2_CLR_DOUT_SCODE_1;
            break;
        case 12:
            mHS2_SET_DOUT_SCODE_0;
            break;
        case 13:
            mHS2_SET_DOUT_SCODE_0;
            mHS2_SET_DOUT_SCODE_1;
            break;
        case 14:
            mHS2_SET_DOUT_SCODE_1;
            break;
        case 21:
            mHS2_CLR_DOUT_SCODE_0;
            mHS2_CLR_DOUT_SCODE_1;
            break;
        case 22:
            mHS2_SET_DOUT_SCODE_1;
            break;
        case 51:
            mHS2_CLR_DOUT_SCODE_0;
            mHS2_CLR_DOUT_SCODE_1;
            break;
        case 52:
            mHS2_SET_DOUT_SCODE_1;
            break;
        default:
            break;
        }
        break;

    case MC_CYCLE_BASIC_UNLOCKED:

        mHS2_CLR_DOUT0_VALVES;
        Hs2BoostOut_BOOST0_RESET();
        Hs2BoostOut_BOOST1_RESET();
        Hs2BoostOut_BOOST2_RESET();
        Hs2BoostOut_BOOST3_RESET();
        mHS2_CLR_DOUT_SCODE_0;
        mHS2_CLR_DOUT_SCODE_1;
        if (mHS2_GET_FLAG0_PARMOK)
        {
            mHS2_SET_DOUT_NOERROR;
            mMC_SET_STATE(MC_STATE_BASIC_READY);
        }
        break;

    case MC_CYCLE_BASIC_READY:

        switch (ubSignal)
        {
        case MC_SIGNAL_PUNCH:

            mMC_SET_STATE(MC_STATE_PUNCH);
            break;

        case MC_SIGNAL_FORM:

            mMC_SET_STATE(MC_STATE_FORM);
            break;

        case MC_SIGNAL_OSC_START:

            switch (ubParm_MODE)
            {
            case 4:
                mMC_SET_STATE(MC_STATE_OSC1);
                break;
            case 5:
                mMC_SET_STATE(MC_STATE_OSC2);
                break;
            case 6:
                mMC_SET_STATE(MC_STATE_OSC3);
                break;
            default:
                break;
            }
            break;

        default:

            break;
        }

        if (ubParm_MODE == 4 || ubParm_MODE == 5 || ubParm_MODE == 6)
        {
            if (!mHS2_GET_HS2_FLAG_NO_BOOST)
            {
                mHS2_SET_DOUT_NOERROR;
            }
        }

        if (mHS2_GET_FLAG0_PARMOK)
        {
            if (mHS2_GET_DIN_OT)
            {
                mHS2_CLR_DOUT_L2_UP;
                if (mHS2_GET_MODE_ECO && mHS2_GET_HS2_FLAG_OTCORR)
                {
                    mHS2_CLR_HS2_FLAG_OTCORR;
                    mHS2_SET_HS2_FLAG_ECO_BOOST;
                    mHS2_SET_BOOSTREQ_0;
                }
                mHS2_SET_FLAG0_HOMEOK;
                mHS2_SET_STATUS1(HS2_STATUS1_NOERR);
                mHS2_SET_DOUT_READY;
            }
            else
            {
                mHS2_SET_DOUT_L2_UP;
                mHS2_SET_HS2_FLAG_OTCORR;
                mHS2_CLR_DOUT_READY;
            }
        }

        break;

    default:

        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_NOERROR;
        break;
    }

    return;
}

static void McyclePunchStateMachine(uint8_t ubSignal)
{
    switch (ubMcState)
    {
    case MC_CYCLE_PUNCH_START0:

        mHS2_CLR_HS2_FLAG_PUNCHREQ;
        mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_BUSY);

        if (!mHS2_GET_DIN_OT)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_STARTERR);
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
            mHS2_CLR_DOUT_NOERROR;
            return;
        }

        mHS2_CLR_DOUT0_VALVES;
        mHS2_SET_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_PUNCH);
        mHS2_CLR_DOUT_READY;
        mHS2_CLR_DOUT_SCODE_0;
        mHS2_CLR_DOUT_SCODE_1;
        mHS2_SET_DOUT_L1_DOWN;
        mHS2_SET_BOOSTREQ_0;
        uwTimer2 = 10;
        mTIMER_SET_TMR2RUN;
        uwTimer3 = 5000;
        mTIMER_SET_TMR3RUN;
        mMC_SET_STATE(MC_STATE_PUNCH_START1_WAIT);
        break;

    case MC_CYCLE_PUNCH_START1_WAIT:

        if (!mHS2_GET_DIN_OT)
        {
            mHS2_SET_DOUT_SCODE_0;
        }
        if (!mTIMER_GET_TMR2RUN)
        {
            mMC_SET_STATE(MC_STATE_PUNCH_DOWN);
        }
        break;

    case MC_CYCLE_PUNCH_DOWN:

        if (!mHS2_GET_DIN_OT)
        {
            mHS2_SET_DOUT_SCODE_0;
            mHS2_SET_DOUT_L2_UP;
            mMC_SET_STATE(MC_STATE_PUNCH_UT);
        }

        if (!mTIMER_GET_TMR3RUN)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OTOT);
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);
        }
        break;

    case MC_CYCLE_PUNCH_UT:

        if (mHS2_GET_DIN_UT)
        {
            mHS2_SET_DOUT_RAM_UT;
            mHS2_SET_DOUT_SCODE_1;
            if (mHS2_GET_MODE_MOT || mHS2_GET_MODE_ECO)
            {
                mHS2_CLR_DOUT_L1_DOWN;
                mHS2_SET_BOOSTREQ_1;
            }
            mMC_SET_STATE(MC_STATE_PUNCH_UP);
        }

        if (!mTIMER_GET_TMR3RUN)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OTUT);
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);
        }
        break;

    case MC_CYCLE_PUNCH_UP:

        if (!mHS2_GET_DIN_UT)
        {
            mHS2_CLR_DOUT_SCODE_0;
            if (mHS2_GET_MODE_MUT)
            {
                mHS2_CLR_DOUT_L1_DOWN;
                uwTimer2 = 5;
                mTIMER_SET_TMR2RUN;
            }
            if (mHS2_GET_MODE_MOT)
            {
                mHS2_CLR_DOUT_L2_UP;
            }
            mMC_SET_STATE(MC_STATE_PUNCH_READY);
        }

        if (!mTIMER_GET_TMR3RUN)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UTUT);
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);
        }
        break;

    case MC_CYCLE_PUNCH_READY:

        if (!mTIMER_GET_TMR2RUN && mHS2_GET_MODE_MUT)
        {
            mHS2_CLR_DOUT_L2_UP;
        }

        if (mHS2_GET_DIN_OT)
        {
            if (mHS2_GET_MODE_ECO)
            {
                mHS2_SET_HS2_FLAG_ECO_BOOST;
                mHS2_SET_BOOSTREQ_0;
            }
            mHS2_CLR_DOUT_RAM_UT;
            mHS2_CLR_DOUT_L2_UP;
            mHS2_CLR_DOUT_SCODE_1;
            mHS2_CLR_HS2_FLAG_PUNCHREQ;
            mHS2_SET_DOUT_READY;
            mHS2_CLR_DOUT0_VALVES;
        }
        if (mHS2_GET_DOUT_READY)
        {
            if (ubSignal == MC_SIGNAL_PUNCH)
            {
                mMC_SET_STATE(MC_STATE_PUNCH);
            }
            else
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_OK);
                mHS2_CLR_HS2_FLAG_ACK_BUSY;
                mHS2_SET_STATUS0(MC_CYCLE_BASIC);
                mTIMER_CLR_TMR3RUN;
                mMC_SET_STATE(MC_STATE_BASIC_READY);
            }
        }
        if (!mTIMER_GET_TMR3RUN && !mHS2_GET_DOUT_READY)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UTOT);
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);
        }
        break;

    case MC_CYCLE_PUNCH_TIMEOUT:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_NOERROR;
        mHS2_CLR_FLAG0_HOMEOK;
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_NOERROR;
        mHS2_CLR_FLAG0_HOMEOK;
        break;
    }

    return;
}

static void McycleFormStateMachine(uint8_t ubSignal)
{
    switch (ubMcState)
    {
    case MC_CYCLE_FORM_START0:

        mHS2_CLR_HS2_FLAG_FORMREQ;
        mHS2_SET_STATUS1(HS2_STATUS1_FORM_BUSY);

        if (!mHS2_GET_DIN_OT)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_STARTERR);
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
            mHS2_CLR_DOUT_NOERROR;
        }

        mHS2_SET_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_FORM);
        mHS2_CLR_DOUT0_VALVES;
        mHS2_CLR_DOUT_READY;
        mHS2_SET_DOUT_L1_DOWN;
        mHS2_SET_BOOSTREQ_0;
        uwTimer3 = 5000;
        mTIMER_SET_TMR3RUN;
        mMC_SET_STATE(MC_STATE_FORM_DOWN);
        break;

    case MC_CYCLE_FORM_DOWN:

        if (!mHS2_GET_DIN_OT)
        {
            mHS2_SET_DOUT_SCODE_0;
            mMC_SET_STATE(MC_STATE_FORM_UT);
        }

        if (!mTIMER_GET_TMR3RUN)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OTOT);
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);
            break;
        }
        break;

    case MC_CYCLE_FORM_UT:

        if (ubSignal == MC_SIGNAL_FORM_END)
        {
            mHS2_CLR_DOUT_SCODE_0;
            mHS2_SET_DOUT_SCODE_1;
            mHS2_CLR_DOUT_L1_DOWN;
            if (mHS2_GET_MODE_ECO)
            {
                mHS2_SET_DOUT_L2_UP;
                mHS2_SET_BOOSTREQ_1;
            }
            uwTimer3 = 5000;
            mTIMER_SET_TMR3RUN;
            mMC_SET_STATE(MC_STATE_FORM_UP);
        }
        break;

    case MC_CYCLE_FORM_UP:

        if (mHS2_GET_DIN_OT)
        {
            mHS2_CLR_DOUT0_VALVES;
            mHS2_CLR_DOUT_SCODE_1;
            if (mHS2_GET_MODE_ECO)
            {
                mHS2_SET_HS2_FLAG_ECO_BOOST;
                mHS2_SET_BOOSTREQ_0;
            }
            mMC_SET_STATE(MC_STATE_FORM_READY);
        }
        if (!mTIMER_GET_TMR3RUN)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_UTOT);
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);
        }
        break;

    case MC_CYCLE_FORM_READY:

        mHS2_SET_DOUT_READY;
        mHS2_CLR_HS2_FLAG_FORMREQ;
        mMC_SET_STATE(MC_STATE_FORM_OT);

        if (!mTIMER_GET_TMR3RUN)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_UTOT);
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);
        }
        break;

    case MC_CYCLE_FORM_OT:

        if (ubSignal == MC_SIGNAL_FORM)
        {
            ubMcState = MC_CYCLE_FORM_START0;
        }
        else
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_OK);
            mHS2_CLR_HS2_FLAG_ACK_BUSY;
            mTIMER_CLR_TMR3RUN;
            mMC_SET_STATE(MC_STATE_BASIC_READY);
        }
        break;

    case MC_CYCLE_FORM_TIMEOUT:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_NOERROR;
        mHS2_CLR_FLAG0_HOMEOK;
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_NOERROR;
        mHS2_CLR_FLAG0_HOMEOK;
        break;
    }

    return;
}

static void McycleOszillate1Statemachine(uint8_t ubSignal)
{
    if (ubSignal == MC_SIGNAL_OSC_STOP)
    {
        mHS2_CLR_DOUT_L1_DOWN;
        if (!mHS2_GET_DOUT_L2_UP)
        {
            mHS2_SET_DOUT_L2_UP;
            mHS2_SET_BOOSTREQ_1;
        }
        uwTimer3 = 1000;
        mTIMER_SET_TMR3RUN;
        mMC_SET_STATE(MC_STATE_OSC1_END);
    }

    if (mHS2_GET_HS2_FLAG_NO_BOOST)
    {
        mHS2_CLR_DOUT_NOERROR;
    }
    else
    {
        mHS2_SET_DOUT_NOERROR;
    }

    switch (ubMcState)
    {
    case MC_CYCLE_OSC1_START:

        mHS2_SET_STATUS1(HS2_STATUS1_OSC_BUSY);

        if (!mHS2_GET_DIN_OT)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_STARTERR);
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
            mHS2_CLR_DOUT_NOERROR;
        }

        mHS2_SET_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_OSC1);
        mHS2_CLR_DOUT0_VALVES;
        mHS2_SET_DOUT_L1_DOWN;
        mHS2_SET_BOOSTREQ_0;
        uwTimer3 = 1000;
        mTIMER_SET_TMR3RUN;
        mMC_SET_STATE(MC_STATE_OSC1_DOWN);
        break;

    case MC_CYCLE_OSC1_DOWN:

        if (!mHS2_GET_DIN_OT)
        {
            mHS2_CLR_DOUT_READY;
            mHS2_SET_DOUT_SCODE_0;
            mHS2_CLR_DOUT_L1_DOWN;
            mHS2_SET_DOUT_L2_UP;
            mHS2_SET_BOOSTREQ_1;
            uwTimer3 = 1000;
            mTIMER_SET_TMR3RUN;
            mMC_SET_STATE(MC_STATE_OSC1_UP);
        }

        if (!mTIMER_GET_TMR3RUN)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_OTUT);
            mMC_SET_STATE(MC_STATE_OSC1_TIMEOUT);
            break;
        }
        break;

    case MC_CYCLE_OSC1_UP:

        if (mHS2_GET_DIN_OT)
        {
            mHS2_SET_DOUT_READY;
            mHS2_CLR_DOUT_SCODE_0;
            mHS2_CLR_DOUT_SCODE_1;
            mHS2_CLR_DOUT_L2_UP;
            mHS2_SET_DOUT_L1_DOWN;
            mHS2_SET_BOOSTREQ_0;
            uwTimer3 = 1000;
            mTIMER_SET_TMR3RUN;
            mMC_SET_STATE(MC_STATE_OSC1_DOWN);
        }

        if (!mTIMER_GET_TMR3RUN)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_UTOT);
            mMC_SET_STATE(MC_STATE_OSC1_TIMEOUT);
            break;
        }
        break;

    case MC_CYCLE_OSC1_END:

        if (mHS2_GET_DIN_OT)
        {
            mHS2_CLR_DOUT_SCODE_0;
            mHS2_CLR_DOUT_SCODE_1;
            mHS2_CLR_DOUT_L1_DOWN;
            mHS2_CLR_DOUT_L2_UP;
            mHS2_CLR_HS2_FLAG_ACK_BUSY;
            mTIMER_CLR_TMR3RUN;
            mMC_SET_STATE(MC_STATE_BASIC_READY);
        }

        if (!mTIMER_GET_TMR3RUN && !mHS2_GET_DIN_OT)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_UTOT);
            mMC_SET_STATE(MC_STATE_OSC1_TIMEOUT);
            break;
        }
        break;

    case MC_CYCLE_OSC1_TIMEOUT:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_NOERROR;
        mHS2_CLR_FLAG0_HOMEOK;
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_NOERROR;
        mHS2_CLR_FLAG0_HOMEOK;
        break;
    }

    return;
}

static void McycleOszillate2Statemachine(uint8_t ubSignal)
{
    if (ubSignal == MC_SIGNAL_OSC_STOP)
    {
        mHS2_CLR_DOUT_L1_DOWN;
        uwTimer3 = 1000;
        mTIMER_SET_TMR3RUN;
        mMC_SET_STATE(MC_STATE_OSC2_END);
    }

    if (mHS2_GET_HS2_FLAG_NO_BOOST)
    {
        mHS2_CLR_DOUT_NOERROR;
    }
    else
    {
        mHS2_SET_DOUT_NOERROR;
    }

    switch (ubMcState)
    {
    case MC_CYCLE_OSC2_START:

        mHS2_SET_STATUS1(HS2_STATUS1_OSC_BUSY);

        if (!mHS2_GET_DIN_OT)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_STARTERR);
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
            mHS2_CLR_DOUT_NOERROR;
        }

        mHS2_SET_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_OSC2);
        mHS2_CLR_DOUT0_VALVES;
        mHS2_SET_DOUT_L1_DOWN;
        mHS2_SET_BOOSTREQ_0;
        uwTimer3 = 1000;
        mTIMER_SET_TMR3RUN;
        mMC_SET_STATE(MC_STATE_OSC2_DOWN);
        break;

    case MC_CYCLE_OSC2_DOWN:

        if (!mHS2_GET_DIN_OT)
        {
            mHS2_CLR_DOUT_READY;
            mHS2_SET_DOUT_SCODE_0;
            mHS2_CLR_DOUT_L1_DOWN;
            uwTimer3 = 1000;
            mTIMER_SET_TMR3RUN;
            mMC_SET_STATE(MC_STATE_OSC2_UP);
        }

        if (!mTIMER_GET_TMR3RUN)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_OTUT);
            mMC_SET_STATE(MC_STATE_OSC2_TIMEOUT);
            break;
        }
        break;

    case MC_CYCLE_OSC2_UP:

        if (mHS2_GET_DIN_OT)
        {
            mHS2_SET_DOUT_READY;
            mHS2_CLR_DOUT_SCODE_0;
            mHS2_CLR_DOUT_SCODE_1;
            mHS2_SET_DOUT_L1_DOWN;
            mHS2_SET_BOOSTREQ_0;
            uwTimer3 = 1000;
            mTIMER_SET_TMR3RUN;
            mMC_SET_STATE(MC_STATE_OSC2_DOWN);
        }

        if (!mTIMER_GET_TMR3RUN)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_UTOT);
            mMC_SET_STATE(MC_STATE_OSC2_TIMEOUT);
            break;
        }
        break;

    case MC_CYCLE_OSC2_END:

        if (mHS2_GET_DIN_OT)
        {
            mHS2_CLR_DOUT_SCODE_0;
            mHS2_CLR_DOUT_SCODE_1;
            mHS2_CLR_DOUT_L1_DOWN;
            mHS2_CLR_DOUT_L2_UP;
            mHS2_CLR_HS2_FLAG_ACK_BUSY;
            mTIMER_CLR_TMR3RUN;
            mMC_SET_STATE(MC_STATE_BASIC_READY);
        }

        if (!mTIMER_GET_TMR3RUN && !mHS2_GET_DIN_OT)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_UTOT);
            mMC_SET_STATE(MC_STATE_OSC2_TIMEOUT);
            break;
        }
        break;

    case MC_CYCLE_OSC2_TIMEOUT:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_NOERROR;
        mHS2_CLR_FLAG0_HOMEOK;
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_NOERROR;
        mHS2_CLR_FLAG0_HOMEOK;
        break;
    }

    return;
}

static void McycleOszillate3Statemachine(uint8_t ubSignal)
{
    if (ubSignal == MC_SIGNAL_OSC_STOP)
    {
        mHS2_CLR_DOUT_L1_DOWN;
        if (!mHS2_GET_DOUT_L2_UP)
        {
            mHS2_SET_DOUT_L2_UP;
            mHS2_SET_BOOSTREQ_1;
        }
        uwTimer3 = 1000;
        mTIMER_SET_TMR3RUN;
        mMC_SET_STATE(MC_STATE_OSC3_END);
    }

    if (mHS2_GET_HS2_FLAG_NO_BOOST)
    {
        mHS2_CLR_DOUT_NOERROR;
    }
    else
    {
        mHS2_SET_DOUT_NOERROR;
    }

    switch (ubMcState)
    {
    case MC_CYCLE_OSC3_START:

        mHS2_SET_STATUS1(HS2_STATUS1_OSC_BUSY);

        if (!mHS2_GET_DIN_OT)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_STARTERR);
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
            mHS2_CLR_DOUT_NOERROR;
        }

        mHS2_SET_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_OSC3);
        mHS2_CLR_DOUT0_VALVES;
        uwTimer3 = 1000;
        mTIMER_SET_TMR3RUN;
        mMC_SET_STATE(MC_STATE_OSC3_DOWN);
        break;

    case MC_CYCLE_OSC3_DOWN:

        if (!mHS2_GET_DIN_OT)
        {
            mHS2_CLR_DOUT_READY;
            mHS2_SET_DOUT_SCODE_0;
            mHS2_SET_DOUT_L2_UP;
            mHS2_SET_BOOSTREQ_1;
            uwTimer3 = 1000;
            mTIMER_SET_TMR3RUN;
            mMC_SET_STATE(MC_STATE_OSC3_UP);
        }

        if (!mTIMER_GET_TMR3RUN)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_OTUT);
            mMC_SET_STATE(MC_STATE_OSC3_TIMEOUT);
            break;
        }
        break;

    case MC_CYCLE_OSC3_UP:

        if (mHS2_GET_DIN_OT)
        {
            mHS2_SET_DOUT_READY;
            mHS2_CLR_DOUT_SCODE_0;
            mHS2_CLR_DOUT_SCODE_1;
            mHS2_CLR_DOUT_L2_UP;
            uwTimer3 = 1000;
            mTIMER_SET_TMR3RUN;
            mMC_SET_STATE(MC_STATE_OSC3_DOWN);
        }

        if (!mTIMER_GET_TMR3RUN)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_UTOT);
            mMC_SET_STATE(MC_STATE_OSC3_TIMEOUT);
            break;
        }
        break;

    case MC_CYCLE_OSC3_END:

        if (mHS2_GET_DIN_OT)
        {
            mHS2_CLR_DOUT_SCODE_0;
            mHS2_CLR_DOUT_SCODE_1;
            mHS2_CLR_DOUT_L1_DOWN;
            mHS2_CLR_DOUT_L2_UP;
            mHS2_CLR_HS2_FLAG_ACK_BUSY;
            mTIMER_CLR_TMR3RUN;
            mMC_SET_STATE(MC_STATE_BASIC_READY);
        }

        if (!mTIMER_GET_TMR3RUN && !mHS2_GET_DIN_OT)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_UTOT);
            mMC_SET_STATE(MC_STATE_OSC3_TIMEOUT);
            break;
        }
        break;

    case MC_CYCLE_OSC3_TIMEOUT:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_NOERROR;
        mHS2_CLR_FLAG0_HOMEOK;
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_NOERROR;
        mHS2_CLR_FLAG0_HOMEOK;
        break;
    }

    return;
}

static void Selftest()
{
    while (1)
    {
        if (SelftestBoost01())
            break;
        if (SelftestDout014())
            break;
        if (SelftestBoost23())
            break;
        if (SelftestDout235())
            break;
        if (SelftestDout67Ana0())
            break;
    }
    while (1)
    {
        Hs2ReadDINs();
        switch (ubDilSwitch)
        {
        case 0:
            break;
        case 1:
            if (SelftestBoost01())
            {
                uwTimer3 = 1000;
                mTIMER_SET_TMR3RUN;
                while (mTIMER_GET_TMR3RUN)
                    ;
            }
            break;
        case 2:
            if (SelftestDout014())
            {
                uwTimer3 = 1000;
                mTIMER_SET_TMR3RUN;
                while (mTIMER_GET_TMR3RUN)
                    ;
            }
            break;

        case 3:
            if (SelftestBoost23())
            {
                uwTimer3 = 1000;
                mTIMER_SET_TMR3RUN;
                while (mTIMER_GET_TMR3RUN)
                    ;
            }

            break;
        case 4:
            if (SelftestDout235())
            {
                uwTimer3 = 1000;
                mTIMER_SET_TMR3RUN;
                while (mTIMER_GET_TMR3RUN)
                    ;
            }
            break;

        case 5:
            if (SelftestDout67Ana0())
            {
                uwTimer3 = 1000;
                mTIMER_SET_TMR3RUN;
                while (mTIMER_GET_TMR3RUN)
                    ;
            }
            break;
        case 6:
            if (SelftestComRS232())
            {
                uwTimer3 = 1000;
                mTIMER_SET_TMR3RUN;
                while (mTIMER_GET_TMR3RUN)
                    ;
            }
            break;
        default:
            break;
        }
    }
}

static uint8_t SelftestBoost01()
{
    mHS2_SET_ENABLE_BOOSTER;
    uwTimer3 = 100;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
        ;

    if (Hs2DIn_DIN5_GET())
    {
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }
    Hs2BoostOut_BOOST0_SET();
    ubTimer1 = ubParm_PARM_BOOST;
    mTIMER_SET_TMR1RUN;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;

    while (mTIMER_GET_TMR0RUN)
        ;

    if (!Hs2DIn_DIN5_GET())
    {
        Hs2BoostOut_BOOST0_RESET();
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    ubTimer0 = 50;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    if (Hs2DIn_DIN5_GET())
    {
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    Hs2BoostOut_BOOST1_SET();
    ubTimer1 = ubParm_PARM_BOOST;
    mTIMER_SET_TMR1RUN;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;

    while (mTIMER_GET_TMR0RUN)
        ;

    if (!Hs2DIn_DIN5_GET())
    {
        Hs2BoostOut_BOOST1_RESET();
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    while (mTIMER_GET_TMR1RUN)
        ;
    mHS2_CLR_ENABLE_BOOSTER;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
    return 0;
}

static uint8_t SelftestBoost23()
{
    mHS2_SET_ENABLE_BOOSTER;
    uwTimer3 = 100;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
        ;

    if (Hs2DIn_DIN5_GET())
    {
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }
    Hs2BoostOut_BOOST2_SET();
    ubTimer1 = ubParm_PARM_BOOST;
    mTIMER_SET_TMR1RUN;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;

    while (mTIMER_GET_TMR0RUN)
        ;

    if (!Hs2DIn_DIN5_GET())
    {
        Hs2BoostOut_BOOST2_RESET();
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    ubTimer0 = 50;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    if (Hs2DIn_DIN5_GET())
    {
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    Hs2BoostOut_BOOST3_SET();
    ubTimer1 = ubParm_PARM_BOOST;
    mTIMER_SET_TMR1RUN;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;

    while (mTIMER_GET_TMR0RUN)
        ;

    if (!Hs2DIn_DIN5_GET())
    {
        Hs2BoostOut_BOOST3_RESET();
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    while (mTIMER_GET_TMR1RUN)
        ;
    mHS2_CLR_ENABLE_BOOSTER;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
    return 0;
}

static uint8_t SelftestDout014()
{
    if (Hs2DIn_DIN0_GET() || Hs2DIn_DIN1_GET() || Hs2DIn_DIN4_GET())
    {
        return 1;
    }
    Hs2DOut_DOUT0_SET();
    ubTimer0 = 250;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
    if (!Hs2DIn_DIN0_GET() || Hs2DIn_DIN1_GET() || Hs2DIn_DIN4_GET())
    {
        Hs2DOut_DOUT0_RESET();
        return 1;
    }
    Hs2DOut_DOUT0_RESET();
    Hs2DOut_DOUT1_SET();
    ubTimer0 = 250;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
    if (Hs2DIn_DIN0_GET() || !Hs2DIn_DIN1_GET() || Hs2DIn_DIN4_GET())
    {
        Hs2DOut_DOUT1_RESET();
        return 1;
    }
    Hs2DOut_DOUT1_RESET();
    Hs2DOut_DOUT4_SET();
    ubTimer0 = 250;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
    if (Hs2DIn_DIN0_GET() || Hs2DIn_DIN1_GET() || !Hs2DIn_DIN4_GET())
    {
        Hs2DOut_DOUT4_RESET();
        return 1;
    }
    Hs2DOut_DOUT4_RESET();
    ubTimer0 = 20;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    return 0;
}

static uint8_t SelftestDout235()
{
    if (Hs2DIn_DIN2_GET() || Hs2DIn_DIN3_GET() || Hs2DIn_DIN5_GET())
    {
        return 1;
    }
    Hs2DOut_DOUT2_SET();
    ubTimer0 = 250;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
    if (!Hs2DIn_DIN2_GET() || Hs2DIn_DIN3_GET() || Hs2DIn_DIN5_GET())
    {
        Hs2DOut_DOUT2_RESET();
        return 1;
    }
    Hs2DOut_DOUT2_RESET();
    Hs2DOut_DOUT3_SET();
    ubTimer0 = 250;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
    if (Hs2DIn_DIN2_GET() || !Hs2DIn_DIN3_GET() || Hs2DIn_DIN5_GET())
    {
        Hs2DOut_DOUT3_RESET();
        return 1;
    }
    Hs2DOut_DOUT3_RESET();
    Hs2DOut_DOUT5_SET();
    ubTimer0 = 250;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
    if (Hs2DIn_DIN2_GET() || Hs2DIn_DIN3_GET() || !Hs2DIn_DIN5_GET())
    {
        Hs2DOut_DOUT5_RESET();
        return 1;
    }
    Hs2DOut_DOUT5_RESET();
    ubTimer0 = 20;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
    return 0;
}

static uint8_t SelftestDout67Ana0()
{
    Hs2DOut_DOUT6_RESET();
    Hs2DOut_DOUT7_RESET();
    uwParm_RAMPOS = 0;
    uwTimer3      = 50;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
    {
        Hs2ReadAIN0();
    }
    if ((uwParm_RAMPOS > 2100) || (uwParm_RAMPOS < 1900))
    {
        return 1;
    }
    Hs2DOut_DOUT6_SET();
    uwParm_RAMPOS = 0;
    uwTimer3      = 50;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
    {
        Hs2ReadAIN0();
    }
    if (uwParm_RAMPOS < 3750)
    {
        Hs2DOut_DOUT6_RESET();
        return 1;
    }
    Hs2DOut_DOUT6_RESET();
    uwParm_RAMPOS = 0;
    uwTimer3      = 50;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
    {
        Hs2ReadAIN0();
    }
    if ((uwParm_RAMPOS > 2100) || (uwParm_RAMPOS < 1900))
    {
        return 1;
    }
    Hs2DOut_DOUT7_SET();
    uwParm_RAMPOS = 0;
    uwTimer3      = 50;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
    {
        Hs2ReadAIN0();
    }
    if (uwParm_RAMPOS < 3750)
    {
        Hs2DOut_DOUT7_RESET();
        return 1;
    }
    Hs2DOut_DOUT7_RESET();
    uwParm_RAMPOS = 0;
    uwTimer3      = 50;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
    {
        Hs2ReadAIN0();
    }
    if ((uwParm_RAMPOS > 2100) || (uwParm_RAMPOS < 1900))
    {
        return 1;
    }

    return 0;
}

static uint8_t SendAndReceiveByte(uint8_t data);

static uint8_t SelftestComRS232(void)
{
    if (SendAndReceiveByte(0x55) == 1)
    {
        return 1;
    }

    if (SendAndReceiveByte(0xAA) == 1)
    {
        return 1;
    }

    return 0;
}

static uint8_t SendAndReceiveByte(uint8_t data)
{
    if (Hs2Rs232_TxHasByteToSend())
    {
        return 1;
    }
    Hs2Rs232_TxWriteDataRegister(data);

    uwTimer3 = 25; // 25ms warten
    mTIMER_SET_TMR3RUN;

    while (!Hs2Rs232_TxIsCompleted())
    {
        if (!mTIMER_GET_TMR3RUN)
        {
            return 1;
        }
    }

    uwTimer3 = 25; // 25ms warten
    mTIMER_SET_TMR3RUN;

    while (!Hs2Rs232_RxHasByteToRead())
    {
        if (!mTIMER_GET_TMR3RUN)
        {
            return 1;
        }
    }

    if (Hs2Rs232_RxReadDataRegister() != data)
    {
        return 1;
    }

    return 0;
}

static void Task()
{
    timer0_isr();
    Hs2Adc_Update();
}

static void InitCpu()
{
    Hs2DIn_Init();

    Hs2DipSwitch_Init();

    Hs2DOut_Init();
    Hs2DOut_Reset();

    Hs2BoostOut_Init();
    Hs2BoostOut_Reset();

    Hs2TaskHelper_Stop();
    Hs2TaskHelper_DeInit();

    Hs2Rs232_DeInit();
    Hs2Rs232_Init();

    Hs2Adc_DeInit();
    Hs2Adc_Init();

    Hs2TaskHelper_Init();
    Hs2TaskHelper_Start(Task);
}

static void local_main()
{
    uint8_t ubSignal;
    ubSignal = 0;

WarmStart:
    InitCpu();
    Hs2InitVariables();
    Hs2ReadDINs();
    Hs2InitParameters();

    if (!ubSignal)
    {
        for (ubSignal = 0; ubSignal < 3; ubSignal++)
        {
            mHS2_SET_DOUT_READY;
            Hs2WriteDOUTs();
            HAL_Delay(250);
            mHS2_CLR_DOUT_READY;
            Hs2WriteDOUTs();
            HAL_Delay(250);
        }
    }

    mHS2_SET_DOUT_NOERROR;

    while (1)
    {
        if (!mHS2_GET_DIN_RUN)
            goto WarmStart;

        ubDIN0_OLD = ubParm_DIN0;
        Hs2ReadDINs();
        Hs2ReadAIN0();
        ubSignal = Hs2GetSignal();
        McycleStateMachine(ubSignal);
        Hs2WriteDOUTs();
        Hs2GenerateBoosterSignal();
    }

    UNUSED(ubTimerBoostLimit);
    UNUSED(ubParm_res01);
    UNUSED(ubParm_PARM0);
    UNUSED(ubParm_res03);
    UNUSED(ubParm_res04);
    UNUSED(ubParm_SPC_DAT);
    UNUSED(ubParm_TIME2);
    UNUSED(uwParm_POS_OT);
}

void P0337_40_main()
{
    local_main();
}
