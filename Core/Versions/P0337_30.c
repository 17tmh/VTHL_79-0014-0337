#include "P0337_30.h"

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
#define HS2A2_FW_VERSION_MINOR 55

#define HS2A3_FW_VERSION_MAJOR 37 // actually 337, but does not fit in uint8_t
#define HS2A3_FW_VERSION_MINOR 30

uint8_t P0337_30_GetVersionMajor()
{
    return HS2A2_FW_VERSION_MAJOR;
}
uint8_t P0337_30_GetVersionMinor()
{
    return HS2A2_FW_VERSION_MINOR;
}

#define ASY_BAUD_1200_8_20MHZ  0
#define ASY_BAUD_9600_8_20MHZ  1
#define ASY_BAUD_19200_8_20MHZ 2
#define ASY_BAUD_38400_8_20MHZ 3

#define ASY232_RECEIVED_4BYTE 0
#define ASY232_TIMEOUT        1
#define ASY232_OVERRUN        2

#define mASY232_SET_INDEX_COM(x) (ubComCtrl = (ubComCtrl & 0xF0) | (0x0F & (x)))
#define mASY232_SET_RX_FLAG      (ubComCtrl |= 0x10)
#define mASY232_SET_TX_FLAG      (ubComCtrl |= 0x20)
#define mASY232_SET_ERR_COM_FLAG (ubComCtrl |= 0x40)

#define mASY232_GET_INDEX_COM    (ubComCtrl & 0x0F)
#define mASY232_GET_RX_FLAG      (ubComCtrl & 0x10)
#define mASY232_GET_TX_FLAG      (ubComCtrl & 0x20)
#define mASY232_GET_ERR_COM_FLAG (ubComCtrl & 0x40)

#define mASY232_CLR_INDEX_COM    (ubComCtrl &= ~0x0F)
#define mASY232_CLR_RX_FLAG      (ubComCtrl &= ~0x10)
#define mASY232_CLR_TX_FLAG      (ubComCtrl &= ~0x20)
#define mASY232_CLR_ERR_COM_FLAG (ubComCtrl &= ~0x40)

#define mASY232_CLR_COM_CTRL (ubComCtrl = 0x00)

#define ASY232_PROT_LENGTH 0x04

#define mASY232_AKTIVATE_RX                                                                        \
    spen = 1;                                                                                      \
    oerr = 0;                                                                                      \
    ferr = 0;                                                                                      \
    cren = 1;                                                                                      \
    txen = 0;                                                                                      \
    rcie = 0;                                                                                      \
    rcif = 0

#define mASY232_AKTIVATE_TX                                                                        \
    cren = 0;                                                                                      \
    txen = 1

#define ASY_FLAG_RECEIVE                                                                           \
    ASY_FLAGS, 0;                                                                                  \
    Receive active
#define ASY_FLAG_TRANSMIT                                                                          \
    ASY_FLAGS, 1;                                                                                  \
    Transmit active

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
#define MC_STATE_PUNCH_UP_1        ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_UP_1)
#define MC_STATE_PUNCH_READY       ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_READY)
#define MC_STATE_PUNCH_OT          ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_OT)
#define MC_STATE_PUNCH_TIMEOUT     ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_TIMEOUT)

#define MC_STATE_FORM         ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_START0)
#define MC_STATE_FORM_START1  ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_START1)
#define MC_STATE_FORM_DOWN    ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_DOWN)
#define MC_STATE_FORM_UT      ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_UT)
#define MC_STATE_FORM_UP0     ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_UP0)
#define MC_STATE_FORM_UP      ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_UP)
#define MC_STATE_FORM_UP_1    ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_UP_1)
#define MC_STATE_FORM_READY   ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_READY)
#define MC_STATE_FORM_OT      ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_OT)
#define MC_STATE_FORM_TIMEOUT ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_TIMEOUT)

#define MC_STATE_JOG      ((MC_CYCLE_JOG << 8) | MC_CYCLE_JOG_START)
#define MC_STATE_JOG_WAIT ((MC_CYCLE_JOG << 8) | MC_CYCLE_JOG_WAIT)
#define MC_STATE_JOG_S_DN ((MC_CYCLE_JOG << 8) | MC_CYCLE_JOG_S_DN)
#define MC_STATE_JOG_S_UP ((MC_CYCLE_JOG << 8) | MC_CYCLE_JOG_S_UP)

#define MC_STATE_SEEK         ((MC_CYCLE_SEEK << 8) | MC_CYCLE_SEEK_START)
#define MC_STATE_SEEK_DOWN    ((MC_CYCLE_SEEK << 8) | MC_CYCLE_SEEK_DOWN)
#define MC_STATE_SEEK_UP      ((MC_CYCLE_SEEK << 8) | MC_CYCLE_SEEK_UP)
#define MC_STATE_SEEK_END     ((MC_CYCLE_SEEK << 8) | MC_CYCLE_SEEK_END)
#define MC_STATE_SEEK_TIMEOUT ((MC_CYCLE_SEEK << 8) | MC_CYCLE_SEEK_TIMEOUT)

#define mMC_SET_STATE(x)                                                                           \
    ubMcCycle = (x >> 8);                                                                          \
    ubMcState = (x & 0x0FF);

#define MC_CYCLE_BASIC 0x00
#define MC_CYCLE_HOME  0x01
#define MC_CYCLE_SEEK  0x02
#define MC_CYCLE_PUNCH 0x03
#define MC_CYCLE_FORM  0x04
#define MC_CYCLE_JOG   0x05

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
#define MC_CYCLE_PUNCH_UP_1        0x06
#define MC_CYCLE_PUNCH_READY       0x07
#define MC_CYCLE_PUNCH_OT          0x08
#define MC_CYCLE_PUNCH_TIMEOUT     0x09

#define MC_CYCLE_FORM_START0  0x00
#define MC_CYCLE_FORM_START1  0x01
#define MC_CYCLE_FORM_DOWN    0x02
#define MC_CYCLE_FORM_UT      0x03
#define MC_CYCLE_FORM_UP0     0x04
#define MC_CYCLE_FORM_UP      0x05
#define MC_CYCLE_FORM_UP_1    0x06
#define MC_CYCLE_FORM_READY   0x07
#define MC_CYCLE_FORM_OT      0x08
#define MC_CYCLE_FORM_TIMEOUT 0x09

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

#define HS2_STATUS1_PUNCH_BUSY     10
#define HS2_STATUS1_PUNCH_TMOUT_UT 11
#define HS2_STATUS1_PUNCH_TMOUT_OT 12
#define HS2_STATUS1_PUNCH_NOUT     13
#define HS2_STATUS1_PUNCH_OK       19

#define HS2_STATUS1_FORM_BUSY     20
#define HS2_STATUS1_FORM_TMOUT_UT 21
#define HS2_STATUS1_FORM_TMOUT_OT 22
#define HS2_STATUS1_FORM_OK       29

#define HS2_STATUS1_HOME_BUSY     30
#define HS2_STATUS1_HOME_TMOUT_OT 31
#define HS2_STATUS1_HOME_TMOUT_UT 32
#define HS2_STATUS1_HOME_OK       39

#define HS2_STATUS1_SEEK_BUSY     40
#define HS2_STATUS1_SEEK_TMOUT_UT 41
#define HS2_STATUS1_SEEK_TMOUT_OT 42
#define HS2_STATUS1_SEEK_ERR      48
#define HS2_STATUS1_SEEK_OK       49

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

#define mHS2_GET_FLAG0_PARMOK  (objDir.ubParm_FLAG0 & 0x01)
#define mHS2_SET_FLAG0_PARMOK  (objDir.ubParm_FLAG0 |= 0x01)
#define mHS2_CLR_FLAG0_PARMOK  (objDir.ubParm_FLAG0 &= ~0x01)
#define mHS2_GET_FLAG0_HOMEOK  (objDir.ubParm_FLAG0 & 0x02)
#define mHS2_SET_FLAG0_HOMEOK  (objDir.ubParm_FLAG0 |= 0x02)
#define mHS2_CLR_FLAG0_HOMEOK  (objDir.ubParm_FLAG0 &= ~0x02)
#define mHS2_GET_FLAG0_RESERVE (objDir.ubParm_FLAG0 & 0x04)
#define mHS2_SET_FLAG0_RESERVE (objDir.ubParm_FLAG0 |= 0x04)
#define mHS2_CLR_FLAG0_RESERVE (objDir.ubParm_FLAG0 &= ~0x04)
#define mHS2_GET_FLAG0_HLTEST  (objDir.ubParm_FLAG0 & 0x08)
#define mHS2_SET_FLAG0_HLTEST  (objDir.ubParm_FLAG0 |= 0x08)
#define mHS2_CLR_FLAG0_HLTEST  (objDir.ubParm_FLAG0 &= ~0x08)
#define mHS2_GET_HS2_FULL      1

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
#define mHS2_SET_HS2_FLAG_ECO_BERO   (ubHS2Flags |= 0x40)
#define mHS2_GET_HS2_FLAG_ECO_BERO   (ubHS2Flags & 0x40)
#define mHS2_SET_HS2_FLAG_ECO_POTI   (ubHS2Flags |= 0x80)
#define mHS2_GET_HS2_FLAG_ECO_POTI   (ubHS2Flags & 0x80)

#define mHS2_GET_HS2_FLAG_SEEKPOS1REQ (ubHS2Flags2 & 0x01)
#define mHS2_SET_HS2_FLAG_SEEKPOS1REQ (ubHS2Flags2 |= 0x01)
#define mHS2_CLR_HS2_FLAG_SEEKPOS1REQ (ubHS2Flags2 &= ~0x01)
#define mHS2_GET_HS2_FLAG_SEEKPOS2REQ (ubHS2Flags2 & 0x02)
#define mHS2_SET_HS2_FLAG_SEEKPOS2REQ (ubHS2Flags2 |= 0x02)
#define mHS2_CLR_HS2_FLAG_SEEKPOS2REQ (ubHS2Flags2 &= ~0x02)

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
#define HS2_MODE_14 0x0E
#define HS2_MODE_15 0x0F

#define HS2_REFPOS1 180
#define HS2_REFPOS2 200

#define mHS2_GET_DOUT_F_DOWN  (objDir.ubParm_DOUT0 & 0x01)
#define mHS2_SET_DOUT_F_DOWN  (objDir.ubParm_DOUT0 |= 0x01)
#define mHS2_CLR_DOUT_F_DOWN  (objDir.ubParm_DOUT0 &= ~0x01)
#define mHS2_GET_DOUT_F_UP    (objDir.ubParm_DOUT0 & 0x02)
#define mHS2_SET_DOUT_F_UP    (objDir.ubParm_DOUT0 |= 0x02)
#define mHS2_CLR_DOUT_F_UP    (objDir.ubParm_DOUT0 &= ~0x02)
#define mHS2_GET_DOUT_S_DOWN  (objDir.ubParm_DOUT0 & 0x04)
#define mHS2_SET_DOUT_S_DOWN  (objDir.ubParm_DOUT0 |= 0x04)
#define mHS2_CLR_DOUT_S_DOWN  (objDir.ubParm_DOUT0 &= ~0x04)
#define mHS2_GET_DOUT_S_UP    (objDir.ubParm_DOUT0 & 0x08)
#define mHS2_SET_DOUT_S_UP    (objDir.ubParm_DOUT0 |= 0x08)
#define mHS2_CLR_DOUT_S_UP    (objDir.ubParm_DOUT0 &= ~0x08)
#define mHS2_GET_DOUT_DOWN_HP (objDir.ubParm_DOUT0 & 0x10)
#define mHS2_SET_DOUT_DOWN_HP (objDir.ubParm_DOUT0 |= 0x10)
#define mHS2_CLR_DOUT_DOWN_HP (objDir.ubParm_DOUT0 &= ~0x10)
#define mHS2_GET_DOUT_UT      (objDir.ubParm_DOUT0 & 0x20)
#define mHS2_SET_DOUT_UT      (objDir.ubParm_DOUT0 |= 0x20)
#define mHS2_CLR_DOUT_UT      (objDir.ubParm_DOUT0 &= ~0x20)
#define mHS2_GET_DOUT_READY   (objDir.ubParm_DOUT0 & 0x40)
#define mHS2_SET_DOUT_READY   (objDir.ubParm_DOUT0 |= 0x40)
#define mHS2_CLR_DOUT_READY   (objDir.ubParm_DOUT0 &= ~0x40)
#define mHS2_GET_DOUT_NOERROR (objDir.ubParm_DOUT0 & 0x80)
#define mHS2_SET_DOUT_NOERROR (objDir.ubParm_DOUT0 |= 0x80)
#define mHS2_CLR_DOUT_NOERROR (objDir.ubParm_DOUT0 &= ~0x80)
#define mHS2_CLR_DOUT0_ALL    (objDir.ubParm_DOUT0 = 0x00)
#define mHS2_CLR_DOUT0_VALVES                                                                      \
    mHS2_CLR_DOUT_F_DOWN;                                                                          \
    mHS2_CLR_DOUT_F_UP;                                                                            \
    mHS2_CLR_DOUT_S_DOWN;                                                                          \
    mHS2_CLR_DOUT_S_UP;                                                                            \
    mHS2_CLR_DOUT_DOWN_HP

#define mHS2_SET_ENABLE_BOOSTER (Hs2BoostOut_ENABLE())
#define mHS2_CLR_ENABLE_BOOSTER (Hs2BoostOut_DISABLE())

#define mHS2_GET_BOOSTREQ_0 (objDir.ubParm_BOOSTREQ & 0x01)
#define mHS2_SET_BOOSTREQ_0 (objDir.ubParm_BOOSTREQ |= 0x01)
#define mHS2_CLR_BOOSTREQ_0 (objDir.ubParm_BOOSTREQ &= ~0x01)

#define mHS2_GET_BOOSTREQ_1 (objDir.ubParm_BOOSTREQ & 0x02)
#define mHS2_SET_BOOSTREQ_1 (objDir.ubParm_BOOSTREQ |= 0x02)
#define mHS2_CLR_BOOSTREQ_1 (objDir.ubParm_BOOSTREQ &= ~0x02)

#define mHS2_GET_BOOSTREQ_2 (objDir.ubParm_BOOSTREQ & 0x04)
#define mHS2_SET_BOOSTREQ_2 (objDir.ubParm_BOOSTREQ |= 0x04)
#define mHS2_CLR_BOOSTREQ_2 (objDir.ubParm_BOOSTREQ &= ~0x04)

#define mHS2_GET_BOOSTREQ_3 (objDir.ubParm_BOOSTREQ & 0x08)
#define mHS2_SET_BOOSTREQ_3 (objDir.ubParm_BOOSTREQ |= 0x08)
#define mHS2_CLR_BOOSTREQ_3 (objDir.ubParm_BOOSTREQ &= ~0x08)

#define mHS2_SET_BOOST_TIME_3_5 (objDir.ubParm_PARM_BOOST = 17)
#define mHS2_SET_BOOST_TIME_4_0 (objDir.ubParm_PARM_BOOST = 20)

#define mHS2_GET_DIN_RUN    (objDir.ubParm_DIN0 & 0x01)
#define mHS2_GET_DIN_UDSEL  (objDir.ubParm_DIN0 & 0x02)
#define mHS2_GET_DIN_START1 (objDir.ubParm_DIN0 & 0x04)
#define mHS2_GET_DIN_START2 (objDir.ubParm_DIN0 & 0x08)
#define mHS2_GET_DIN_UT     (objDir.ubParm_DIN0 & 0x10)
#define mHS2_GET_DIN_OT     (objDir.ubParm_DIN0 & 0x20)

#define mHS2_GET_DIN_UDSEL_OLD  (ubDIN0_OLD & 0x02)
#define mHS2_GET_DIN_START1_OLD (ubDIN0_OLD & 0x04)
#define mHS2_GET_DIN_START2_OLD (ubDIN0_OLD & 0x08)

#define mHS2_SET_STATUS0(x) (objDir.ubParm_STATUS0 = x)
#define mHS2_GET_STATUS0    (objDir.ubParm_STATUS0)
#define mHS2_SET_STATUS1(x) (objDir.ubParm_STATUS1 = x)
#define mHS2_GET_STATUS1    (objDir.ubParm_STATUS1)

static uint8_t  ubComBuffer[4];
static uint8_t  ubComCtrl;
static uint8_t  ubTimer0 = 0;
static uint8_t  ubTimer1;
static uint16_t uwTimer2;
static uint16_t uwTimer3;
static uint16_t ubTimer1msPrescale;
static uint8_t  ubTimerFlag;
static uint8_t  ubMcCycle;
static uint8_t  ubMcState;

typedef struct __packed ObjDir_t_tag
{
    // ObjDir Start
    uint8_t  ubParm_CMD0;
    uint8_t  ubParm_res01;
    uint8_t  ubParm_PARM0;
    uint8_t  ubParm_res03;
    uint8_t  ubParm_res04;
    uint8_t  ubParm_SPC_DAT;
    uint8_t  ubParm_MODE;
    uint8_t  ubParm_FLAG0;
    uint8_t  ubParm_STATUS0;
    uint8_t  ubParm_STATUS1;
    uint16_t uwParm_RAMPOS;
    uint8_t  ubParm_DIN0;
    uint8_t  ubParm_UTREACHED;
    uint8_t  ubParm_DOUT0;
    uint8_t  ubParm_BOOSTREQ;
    uint16_t uwParm_POS1;
    uint16_t uwParm_POS2;
    uint16_t uwParm_POS5;
    uint16_t uwParm_POS6;
    uint8_t  ubParm_TIME2;
    uint8_t  ubParm_PARM_BOOST;
    uint8_t  ubParm_PARM_OT1;
    uint8_t  ubParm_PARM_UT1;
    uint8_t  ubParm_PARM_OT2;
    uint8_t  ubParm_PARM_UT2;
    uint16_t uwParm_POS_OT;
    // ObjDir End
} ObjDir_t;

static ObjDir_t objDir;

static uint8_t ubDIN0_OLD  = 0;
static uint8_t ubHS2Flags  = 0;
static uint8_t ubHS2Flags2 = 0;
static uint8_t ubDilSwitch = 0;

static void Asy232ComHandler();

static void McycleStateMachine(uint8_t ubSignal);
static void McycleBasicStateMachine(uint8_t ubSignal);
static void McyclePunchStateMachine(uint8_t ubSignal);
static void McycleFormStateMachine(uint8_t ubSignal);
static void McycleHomeStateMachine(uint8_t ubSignal);
static void McycleSeekStateMachine(uint8_t ubSignal);
static void McycleJogStateMachine(uint8_t ubSignal);

static void    Hs2InitVariables();
static void    Hs2InitParameters();
static uint8_t Hs2MessageHandler(uint8_t);
static uint8_t Hs2WriteData();
static uint8_t Hs2ReadData();
static void    Hs2GenerateBoosterSignal();
static void    Hs2ReadDINs();
static void    Hs2WriteDOUTs();
static void    Hs2ReadAIN0();
static uint8_t Hs2GetSignal();
static uint8_t Hs2ParameterCheck();
static void    Hs2ParmSet1();
static void    Hs2ParmSet2();
static void    Hs2ParmSet3();

static void    Selftest();
static uint8_t SelftestBoost01();
static uint8_t SelftestBoost23();
static uint8_t SelftestDout014();
static uint8_t SelftestDout235();
static uint8_t SelftestDout67Ana0();
static uint8_t SelftestComRS232();

static void timer0_isr()
{
    Asy232ComHandler();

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
    }
}

static void Hs2InitVariables()
{
    uint8_t* ubPtr;
    uint8_t  ubCnt;

    ubMcCycle = MC_CYCLE_BASIC;
    ubMcState = MC_CYCLE_BASIC_LOCKED;

    ubTimer0           = 0;
    ubTimer1           = 0;
    uwTimer2           = 0;
    uwTimer3           = 0;
    ubTimer1msPrescale = 0;
    ubTimerFlag        = 0;

    ubComCtrl = 0;

    ubDIN0_OLD = 0;
    ubPtr      = &objDir.ubParm_CMD0;
    ubCnt      = 32;
    while (ubCnt--)
        *ubPtr++ = 0;

    mHS2_CLR_ENABLE_BOOSTER;
    objDir.ubParm_PARM_BOOST = 4 * 5;

    ubDIN0_OLD          = 0;
    objDir.ubParm_DOUT0 = 0;
    ubHS2Flags          = 0;
    return;
}

static void Hs2InitParameters()
{
    mHS2_CLR_ENABLE_BOOSTER;
    objDir.ubParm_PARM_BOOST = 4 * 5;
    ubHS2Flags               = 0;
    switch (objDir.ubParm_MODE)
    {
    case HS2_MODE_0:

        Hs2ParmSet1();
        mHS2_SET_HS2_FLAG_ECO_BERO;
        mHS2_SET_ENABLE_BOOSTER;
        mHS2_SET_FLAG0_PARMOK;
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;

    case HS2_MODE_1:

        Hs2ParmSet2();
        mHS2_SET_HS2_FLAG_ECO_POTI;
        mHS2_SET_ENABLE_BOOSTER;
        break;

    case HS2_MODE_2:

        Hs2ParmSet3();
        mHS2_SET_HS2_FLAG_ECO_POTI;
        mHS2_SET_ENABLE_BOOSTER;
        break;

    case HS2_MODE_14:

        Hs2ParmSet2();
        mHS2_SET_HS2_FLAG_ECO_POTI;
        mHS2_CLR_ENABLE_BOOSTER;
        break;

    default:

        Hs2ParmSet1();
        mHS2_CLR_ENABLE_BOOSTER;
        break;
    }
    ubDIN0_OLD          = 0;
    objDir.ubParm_DOUT0 = 0;
    return;
}

static void Hs2ParmSet1()
{
    objDir.uwParm_POS1      = 1;
    objDir.uwParm_POS2      = 1;
    objDir.uwParm_POS5      = 1;
    objDir.uwParm_POS6      = 1;
    objDir.ubParm_PARM_OT1  = 1;
    objDir.ubParm_PARM_UT1  = 1;
    objDir.ubParm_PARM_OT2  = 1;
    objDir.ubParm_PARM_UT2  = 1;
    objDir.ubParm_UTREACHED = 1;

    return;
}

static void Hs2ParmSet2()
{
    objDir.ubParm_PARM_OT1 = 154;
    objDir.ubParm_PARM_UT1 = 82;
    objDir.ubParm_PARM_OT2 = 100;
    objDir.ubParm_PARM_UT2 = 100;

    objDir.uwParm_POS1  = 240;
    objDir.uwParm_POS2  = 400;
    objDir.uwParm_POS5  = 800;
    objDir.uwParm_POS6  = 480;
    objDir.ubParm_TIME2 = 100;

    return;
}

static void Hs2ParmSet3()
{
    objDir.ubParm_PARM_OT1 = 154;
    objDir.ubParm_PARM_UT1 = 98;
    objDir.ubParm_PARM_OT2 = 100;
    objDir.ubParm_PARM_UT2 = 100;

    objDir.uwParm_POS1  = 240;
    objDir.uwParm_POS2  = 400;
    objDir.uwParm_POS5  = 800;
    objDir.uwParm_POS6  = 480;
    objDir.ubParm_TIME2 = 100;

    return;
}

static uint8_t Hs2MessageHandler(uint8_t ubNewState)
{
    static uint8_t ubState = 0;
    uint8_t        ubSignal;

    switch (ubNewState)
    {
    case 0:
        break;
    case 1:
        ubState = HS2_MSG_INIT;
        break;
    default:
        ubState = HS2_MSG_INIT;
        break;
    }

    ubSignal = MC_SIGNAL_NOP;

    switch (ubState)
    {
    case HS2_MSG_INIT:

        mASY232_CLR_COM_CTRL;
        mASY232_SET_RX_FLAG;
        ubState = HS2_MSG_WAIT_REC;
        break;

    case HS2_MSG_WAIT_REC:

        if (!mASY232_GET_RX_FLAG && !mASY232_GET_ERR_COM_FLAG)
            ubState = HS2_MSG_CHK_DATA;

        if (mASY232_GET_ERR_COM_FLAG)
            ubState = HS2_MSG_INIT;
        break;

    case HS2_MSG_CHK_DATA:

        if ((ubComBuffer[0] ^ ubComBuffer[1] ^ ubComBuffer[2]) == ubComBuffer[3])
            ubState = HS2_MSG_PROCESS_DATA;
        else
            ubState = HS2_MSG_DATA_ERROR;

        break;

    case HS2_MSG_DATA_ERROR:

        ubComBuffer[0] = HS2_ACK_ERROR;
        ubState        = HS2_MSG_TX_ACK;
        break;

    case HS2_MSG_PROCESS_DATA:

        switch (ubComBuffer[0])
        {
        case HS2_REQ_WRITE_1BYTE:

            if (mHS2_GET_HS2_FLAG_ACK_BUSY && (ubComBuffer[1] > 0x02))
            {
                ubComBuffer[0] = HS2_ACK_BUSY;
                ubState        = HS2_MSG_TX_ACK;
                break;
            }

            if (!Hs2WriteData())
            {
                if (Hs2ParameterCheck() == 0)
                    mHS2_SET_FLAG0_PARMOK;
                else
                    mHS2_CLR_FLAG0_PARMOK;

                if (ubComBuffer[1] == 0x00)
                {
                    switch (ubComBuffer[2])
                    {
                    case HS2_CMD_RESET:

                        ubSignal = MC_SIGNAL_RESET;
                        break;

                    case HS2_CMD_HOME:

                        ubSignal = MC_SIGNAL_HOME;
                        break;

                    case HS2_CMD_SEEK:

                        if (mHS2_GET_HS2_FLAG_ECO_POTI)
                        {
                            if (objDir.ubParm_PARM0 == 0)
                                ubSignal = MC_SIGNAL_SEEK_UD_POS1;
                            else if (objDir.ubParm_PARM0 == 1)
                                ubSignal = MC_SIGNAL_SEEK_UD_POS2;
                            else
                                ubSignal = MC_SIGNAL_NOP;
                        }
                        else
                        {
                            ubSignal = MC_SIGNAL_NOP;
                        }

                        break;

                    case HS2_CMD_PUNCH:

                        ubSignal = MC_SIGNAL_PUNCH;
                        break;

                    case HS2_CMD_FORM:

                        ubSignal = MC_SIGNAL_FORM;
                        if (objDir.ubParm_PARM0 == 1)
                            ubSignal = MC_SIGNAL_FORM_END;
                        break;

                    case HS2_CMD_JOG:

                        if (objDir.ubParm_PARM0 == 0)
                            ubSignal = MC_SIGNAL_JOG_STOP;
                        else if (objDir.ubParm_PARM0 == 1)
                            ubSignal = MC_SIGNAL_JOG_START;
                        else
                            ubSignal = MC_SIGNAL_NOP;

                        break;

                    case HS2_CMD_GETDA:

                        switch (objDir.ubParm_PARM0)
                        {
                        case HS2_CMD_GETDA_FWREV_MIN:

                            objDir.ubParm_SPC_DAT = HS2A2_FW_VERSION_MINOR;
                            break;

                        case HS2_CMD_GETDA_FWREV_MAJ:

                            objDir.ubParm_SPC_DAT = HS2A2_FW_VERSION_MAJOR;
                            break;

                        default:

                            ubComBuffer[0] = HS2_ACK_ERROR;
                            ubState        = HS2_MSG_TX_ACK;
                            break;
                        }
                        break;

                    default:

                        ubComBuffer[0] = HS2_ACK_ERROR;
                        ubState        = HS2_MSG_TX_ACK;
                        ubSignal       = MC_SIGNAL_NOP;
                        break;
                    }
                }
                ubComBuffer[0] = HS2_ACK_WRITE;
                ubState        = HS2_MSG_TX_ACK;
            }
            else
            {
                ubState = HS2_MSG_DATA_ERROR;
            }

            break;

        case HS2_REQ_READ:

            if (!Hs2ReadData())
            {
                ubComBuffer[0] = HS2_ACK_RD1BYTE;
                ubState        = HS2_MSG_TX_ACK;
            }
            else
            {
                ubState = HS2_MSG_DATA_ERROR;
            }
            break;

        default:

            ubState = HS2_MSG_DATA_ERROR;
            break;
        }
        break;

    case HS2_MSG_TX_ACK:

        ubComBuffer[3] = (ubComBuffer[0] ^ ubComBuffer[1] ^ ubComBuffer[2]);
        mASY232_SET_INDEX_COM(4);
        mASY232_SET_TX_FLAG;
        ubState = HS2_MSG_WAIT_TX_ACK_OK;
        break;

    case HS2_MSG_WAIT_TX_ACK_OK:

        if (!mASY232_GET_TX_FLAG)
            ubState = HS2_MSG_WAIT_REC;

    default:

        break;
    }

    if (ubSignal == MC_SIGNAL_RESET)
    {
        ubComBuffer[3] = (ubComBuffer[0] ^ ubComBuffer[1] ^ ubComBuffer[2]);
        mASY232_SET_INDEX_COM(4);
        mASY232_SET_TX_FLAG;
        while (mASY232_GET_TX_FLAG)
            ;
        ubState = HS2_MSG_WAIT_REC;
    }

    return (ubSignal);
}

static uint8_t Hs2WriteData()
{
    if (ubComBuffer[1] > HS2_MAX_OBJECTS)
        return 1;
    *(&objDir.ubParm_CMD0 + ubComBuffer[1]) = ubComBuffer[2];

    return 0;
}

static uint8_t Hs2ReadData()
{
    if (ubComBuffer[1] > HS2_MAX_OBJECTS)
        return 1;

    ubComBuffer[2] = *(&objDir.ubParm_CMD0 + ubComBuffer[1]);

    if (ubComBuffer[1] == 0x0A)
    {
        objDir.ubParm_SPC_DAT = (uint8_t)(objDir.uwParm_RAMPOS >> 8);
    }
    else if (ubComBuffer[1] == 0x0B)
    {
        ubComBuffer[2] = objDir.ubParm_SPC_DAT;
    }

    return 0;
}

static void Hs2ReadDINs()
{
    if (Hs2DipSwitch_DIPVAL1_GET())
        (objDir.ubParm_MODE |= 0x01);
    else
        (objDir.ubParm_MODE &= ~0x01);

    if (Hs2DipSwitch_DIPVAL2_GET())
        (objDir.ubParm_MODE |= 0x02);
    else
        (objDir.ubParm_MODE &= ~0x02);

    if (Hs2DipSwitch_DIPVAL4_GET())
        (objDir.ubParm_MODE |= 0x04);
    else
        (objDir.ubParm_MODE &= ~0x04);

    if (Hs2DipSwitch_DIPVAL8_GET())
        (objDir.ubParm_MODE |= 0x08);
    else
        (objDir.ubParm_MODE &= ~0x08);

    ubDilSwitch = objDir.ubParm_MODE;

    if (Hs2DIn_DIN0_GET())
        (objDir.ubParm_DIN0 |= 0x01);
    else
        (objDir.ubParm_DIN0 &= ~0x01);

    if (Hs2DIn_DIN1_GET())
        (objDir.ubParm_DIN0 |= 0x02);
    else
        (objDir.ubParm_DIN0 &= ~0x02);

    if (Hs2DIn_DIN2_GET())
        (objDir.ubParm_DIN0 |= 0x04);
    else
        (objDir.ubParm_DIN0 &= ~0x04);

    if (Hs2DIn_DIN3_GET())
        (objDir.ubParm_DIN0 |= 0x08);
    else
        (objDir.ubParm_DIN0 &= ~0x08);

    if (Hs2DIn_DIN4_GET())
        (objDir.ubParm_DIN0 |= 0x10);
    else
        (objDir.ubParm_DIN0 &= ~0x10);

    if (Hs2DIn_DIN5_GET())
        (objDir.ubParm_DIN0 |= 0x20);
    else
        (objDir.ubParm_DIN0 &= ~0x20);
}

static void Hs2WriteDOUTs()
{
    __disable_irq();

    if (objDir.ubParm_DOUT0 & 0x01)
        Hs2DOut_DOUT0_SET();
    else
        Hs2DOut_DOUT0_RESET();

    if (objDir.ubParm_DOUT0 & 0x02)
        Hs2DOut_DOUT1_SET();
    else
        Hs2DOut_DOUT1_RESET();

    if (objDir.ubParm_DOUT0 & 0x20)
        Hs2DOut_DOUT5_SET();
    else
        Hs2DOut_DOUT5_RESET();

    if (objDir.ubParm_DOUT0 & 0x40)
        Hs2DOut_DOUT6_SET();
    else
        Hs2DOut_DOUT6_RESET();

    if (objDir.ubParm_DOUT0 & 0x80)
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

    objDir.uwParm_RAMPOS = uwBuf[0] + uwBuf[1] + uwBuf[2] + uwBuf[3];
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

    if (mHS2_GET_HS2_FLAG_SEEKPOS2REQ && mHS2_GET_DIN_UDSEL)
        ubSig = MC_SIGNAL_SEEK_UD_POS2;

    if (mHS2_GET_DIN_UDSEL && !mHS2_GET_DIN_UDSEL_OLD)
    {
        ubSig = MC_SIGNAL_SEEK_UD_POS2;
        mHS2_SET_HS2_FLAG_SEEKPOS2REQ;
    }

    if (mHS2_GET_HS2_FLAG_SEEKPOS1REQ && !mHS2_GET_DIN_UDSEL)
        ubSig = MC_SIGNAL_SEEK_UD_POS1;

    if (!mHS2_GET_DIN_UDSEL && mHS2_GET_DIN_UDSEL_OLD)
    {
        ubSig = MC_SIGNAL_SEEK_UD_POS1;
        mHS2_SET_HS2_FLAG_SEEKPOS1REQ;
    }

    if (mHS2_GET_DIN_START1 && !mHS2_GET_DIN_START1_OLD)
    {
        ubSig = MC_SIGNAL_PUNCH;
        mHS2_SET_HS2_FLAG_PUNCHREQ;
    }

    if (mHS2_GET_DIN_START2 && !mHS2_GET_DIN_START2_OLD)
    {
        ubSig = MC_SIGNAL_FORM;
        mHS2_SET_HS2_FLAG_FORMREQ;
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

    if (!mTIMER_GET_TMR1RUN && objDir.ubParm_BOOSTREQ)
    {
        switch (objDir.ubParm_BOOSTREQ)
        {
        case HS2_BOOST_REQ0:

            mHS2_CLR_BOOSTREQ_0;
            Hs2BoostOut_BOOST0_SET();
            break;

        case HS2_BOOST_REQ1:

            mHS2_CLR_BOOSTREQ_1;
            Hs2BoostOut_BOOST1_SET();
            break;

        default:
            break;
        }
        ubTimer1 = objDir.ubParm_PARM_BOOST;
        mTIMER_SET_TMR1RUN;
    }

    __enable_irq();
}

static uint8_t Hs2ParameterCheck()
{
    if (objDir.uwParm_POS1 == 0 || objDir.uwParm_POS1 >= 4096)
        return (1);
    if (objDir.uwParm_POS2 == 0 || objDir.uwParm_POS2 >= 4096)
        return (1);
    if (objDir.uwParm_POS5 == 0 || objDir.uwParm_POS5 >= 4096)
        return (1);
    if (objDir.uwParm_POS6 == 0 || objDir.uwParm_POS6 >= 4096)
        return (1);
    if (objDir.ubParm_PARM_OT1 == 0)
        return (1);
    if (objDir.ubParm_PARM_OT2 == 0)
        return (1);
    if (objDir.ubParm_PARM_UT1 == 0)
        return (1);
    if (objDir.ubParm_PARM_UT2 == 0)
        return (1);

    switch (objDir.ubParm_MODE)
    {
    case HS2_MODE_0:

        return (0);
        break;

    case HS2_MODE_1:
    case HS2_MODE_2:
    case HS2_MODE_14:

        if (objDir.uwParm_POS2 - objDir.uwParm_POS1 < 160)
            return (1);
        if (objDir.uwParm_POS5 - objDir.uwParm_POS2 < 240)
            return (1);
        if (objDir.uwParm_POS6 - objDir.uwParm_POS2 < 80)
            return (1);
        if (objDir.uwParm_POS5 - objDir.uwParm_POS6 < 120)
            return (1);

        break;

    default:

        break;
    }

    return (0);
}

/*********************************************************************
 *
 * Modul        : MCYCLE.C
 * Autor        : Bert Brahmer, H+L hydraulic, D71277 Rutesheim
 * Inhalt       : State Machines für HS2
 *
 * Datum    : 26.02.02/Bra (in Arbeit)
 *            Version zum Test der PIC-C Compiler Eigenschaften
 *
 *********************************************************************
 */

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

        McycleHomeStateMachine(ubSignal);
        break;

    case MC_CYCLE_SEEK:

        if (mHS2_GET_HS2_FLAG_ECO_POTI)
        {
            if (ubSignal == MC_SIGNAL_PUNCH)
            {
                mMC_SET_STATE(MC_STATE_PUNCH);
            }
            else if (ubSignal == MC_SIGNAL_FORM)
            {
                mMC_SET_STATE(MC_STATE_FORM);
            }
            else
            {
                McycleSeekStateMachine(ubSignal);
            }
        }
        break;

    case MC_CYCLE_PUNCH:

        McyclePunchStateMachine(ubSignal);
        break;

    case MC_CYCLE_FORM:

        McycleFormStateMachine(ubSignal);
        break;

    case MC_CYCLE_JOG:

        McycleJogStateMachine(ubSignal);

        break;

    default:

        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        break;
    }

    return;
}

static void McycleBasicStateMachine(uint8_t ubSignal)
{
    uint8_t ubTmp1, ubTmp2;

    switch (ubSignal)
    {
    case MC_SIGNAL_HOME:

        mMC_SET_STATE(MC_STATE_HOME);
        break;

    default:

        break;
    }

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
        break;

    case MC_CYCLE_BASIC_UNLOCKED:

        mHS2_CLR_DOUT0_VALVES;
        Hs2BoostOut_BOOST0_RESET();
        Hs2BoostOut_BOOST1_RESET();
        Hs2BoostOut_BOOST2_RESET();
        Hs2BoostOut_BOOST3_RESET();

        if (mHS2_GET_FLAG0_PARMOK && mHS2_GET_FLAG0_HOMEOK)
        {
            mMC_SET_STATE(MC_STATE_BASIC_READY);
        }
        else
        {
            if (mHS2_GET_HS2_FLAG_ECO_BERO)
            {
                mMC_SET_STATE(MC_STATE_HOME);
            }
        }

        switch (ubSignal)
        {
        case MC_SIGNAL_HOME:

            mMC_SET_STATE(MC_STATE_HOME);
            break;

        case MC_SIGNAL_SEEK_UD_POS1:

            if (mHS2_GET_HS2_FLAG_ECO_POTI)
            {
                objDir.uwParm_POS_OT = objDir.uwParm_POS1;
                mMC_SET_STATE(MC_STATE_SEEK);
            }
            break;

        case MC_SIGNAL_SEEK_UD_POS2:

            if (mHS2_GET_HS2_FLAG_ECO_POTI)
            {
                objDir.uwParm_POS_OT = objDir.uwParm_POS2;
                mMC_SET_STATE(MC_STATE_SEEK);
            }
            break;

        default:
            break;
        }
        break;

    case MC_CYCLE_BASIC_READY:

        switch (ubSignal)
        {
        case MC_SIGNAL_HOME:

            mMC_SET_STATE(MC_STATE_HOME);
            break;

        case MC_SIGNAL_PUNCH:

            mMC_SET_STATE(MC_STATE_PUNCH);
            break;

        case MC_SIGNAL_FORM:

            mMC_SET_STATE(MC_STATE_FORM);
            break;

        case MC_SIGNAL_SEEK_UD_POS1:

            if (mHS2_GET_HS2_FLAG_ECO_POTI)
            {
                objDir.uwParm_POS_OT = objDir.uwParm_POS1;
                mMC_SET_STATE(MC_STATE_SEEK);
            }
            break;

        case MC_SIGNAL_SEEK_UD_POS2:

            if (mHS2_GET_HS2_FLAG_ECO_POTI)
            {
                objDir.uwParm_POS_OT = objDir.uwParm_POS2;
                mMC_SET_STATE(MC_STATE_SEEK);
            }
            break;

        case MC_SIGNAL_JOG_START:

            mMC_SET_STATE(MC_STATE_JOG);
            break;

        default:

            break;
        }

        if (mHS2_GET_FLAG0_PARMOK && mHS2_GET_FLAG0_HOMEOK)
        {
            if (mHS2_GET_HS2_FLAG_ECO_POTI)
            {
                if (!objDir.uwParm_POS_OT)
                {
                    objDir.uwParm_POS_OT = objDir.uwParm_POS1;
                }
                ubTmp1 = objDir.ubParm_PARM_OT2 + (objDir.ubParm_PARM_OT2 >> 1);
                ubTmp2 = objDir.ubParm_PARM_UT2 + (objDir.ubParm_PARM_UT2 >> 1);
                if ((objDir.uwParm_RAMPOS <= (objDir.uwParm_POS_OT - (uint16_t)ubTmp2)) ||
                    (objDir.uwParm_RAMPOS >= (objDir.uwParm_POS_OT + (uint16_t)ubTmp1)))
                {
                    mMC_SET_STATE(MC_STATE_SEEK);
                }
                if (objDir.uwParm_RAMPOS <= objDir.uwParm_POS6)
                {
                    mHS2_SET_DOUT_READY;
                }
                else
                {
                    mHS2_CLR_DOUT_READY;
                }
            }

            if (mHS2_GET_HS2_FLAG_ECO_BERO)
            {
                if (mHS2_GET_DIN_OT)
                {
                    mHS2_SET_DOUT_READY;
                }
                else
                {
                    mHS2_CLR_DOUT_READY;
                    mMC_SET_STATE(MC_STATE_HOME);
                }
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
    static uint8_t ubBoostTimeOld = 0;

    if (mHS2_GET_HS2_FLAG_ECO_POTI)
    {
        switch (ubMcState)
        {
        case MC_CYCLE_PUNCH_START0:

            mHS2_CLR_HS2_FLAG_PUNCHREQ;
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_BUSY);

            if (!mHS2_GET_FLAG0_PARMOK)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PARMERR);
                mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
                mHS2_CLR_DOUT_NOERROR;
                return;
            }

            mHS2_CLR_DOUT0_VALVES;
            mHS2_SET_HS2_FLAG_ACK_BUSY;
            mHS2_SET_STATUS0(MC_CYCLE_PUNCH);
            mHS2_CLR_DOUT_READY;
            mHS2_CLR_DOUT_F_UP;
            mHS2_SET_DOUT_F_DOWN;
            mHS2_SET_BOOSTREQ_0;
            uwTimer2 = 10;
            mTIMER_SET_TMR2RUN;
            uwTimer3 = 5000;
            mTIMER_SET_TMR3RUN;
            mMC_SET_STATE(MC_STATE_PUNCH_START1_WAIT);
            break;

        case MC_CYCLE_PUNCH_START1_WAIT:

            if (!mTIMER_GET_TMR2RUN)
            {
                mMC_SET_STATE(MC_STATE_PUNCH_START1);
            }
            break;

        case MC_CYCLE_PUNCH_START1:

            if (objDir.uwParm_RAMPOS > objDir.uwParm_POS_OT + (uint16_t)objDir.ubParm_PARM_OT1)
            {
                mHS2_SET_DOUT_F_UP;
                mMC_SET_STATE(MC_STATE_PUNCH_DOWN);
            }
            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UT);
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);
            }
            break;

        case MC_CYCLE_PUNCH_DOWN:

            if (objDir.uwParm_RAMPOS > objDir.uwParm_POS5 - (uint16_t)objDir.ubParm_PARM_UT1)
            {
                mHS2_SET_DOUT_UT;
                mHS2_CLR_DOUT_F_DOWN;
                mHS2_SET_BOOSTREQ_1;
                uwTimer2 = 3;
                mTIMER_SET_TMR2RUN;
                mMC_SET_STATE(MC_STATE_PUNCH_UT);
            }
            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UT);
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);
            }
            break;

        case MC_CYCLE_PUNCH_UT:

            if (!mTIMER_GET_TMR2RUN)
            {
                if (objDir.uwParm_RAMPOS < objDir.uwParm_POS5 - (uint16_t)objDir.ubParm_PARM_UT1)
                {
                    mMC_SET_STATE(MC_STATE_PUNCH_UP);
                }
                if (!mTIMER_GET_TMR3RUN)
                {
                    mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT);
                    mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);
                }
            }
            break;

        case MC_CYCLE_PUNCH_UP:

            if (objDir.uwParm_RAMPOS < objDir.uwParm_POS6)
            {
                mHS2_CLR_HS2_FLAG_PUNCHREQ;
                mHS2_SET_DOUT_READY;
                mHS2_CLR_DOUT_UT;
                mMC_SET_STATE(MC_STATE_PUNCH_READY);
            }
            if (objDir.uwParm_RAMPOS < objDir.uwParm_POS_OT + objDir.ubParm_PARM_OT1)
            {
                mHS2_CLR_DOUT_F_UP;
                ubBoostTimeOld = objDir.ubParm_PARM_BOOST;
                mHS2_SET_BOOST_TIME_3_5;
                mHS2_SET_BOOSTREQ_0;
                mMC_SET_STATE(MC_STATE_PUNCH_UP_1);
            }
            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT);
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);
            }
            break;

        case MC_CYCLE_PUNCH_UP_1:

            if (objDir.uwParm_RAMPOS < objDir.uwParm_POS6)
            {
                mHS2_CLR_HS2_FLAG_PUNCHREQ;
                mHS2_SET_DOUT_READY;
                mHS2_CLR_DOUT_UT;
                uwTimer2 = 15;
                mTIMER_SET_TMR2RUN;
                mMC_SET_STATE(MC_STATE_PUNCH_OT);
            }

            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT);
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);
            }

            break;

        case MC_CYCLE_PUNCH_READY:

            if (objDir.uwParm_RAMPOS < objDir.uwParm_POS_OT + objDir.ubParm_PARM_OT1)
            {
                mHS2_CLR_DOUT_F_UP;
                ubBoostTimeOld = objDir.ubParm_PARM_BOOST;
                mHS2_SET_BOOST_TIME_3_5;
                mHS2_SET_BOOSTREQ_0;
                uwTimer2 = 15;
                mTIMER_SET_TMR2RUN;
                mMC_SET_STATE(MC_STATE_PUNCH_OT);
            }

            if (ubSignal == MC_SIGNAL_PUNCH)
            {
                objDir.ubParm_PARM_BOOST = ubBoostTimeOld;
                mMC_SET_STATE(MC_STATE_PUNCH);
            }

            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT);
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);
            }
            break;

        case MC_CYCLE_PUNCH_OT:

            if (ubSignal == MC_SIGNAL_PUNCH)
            {
                objDir.ubParm_PARM_BOOST = ubBoostTimeOld;
                mMC_SET_STATE(MC_STATE_PUNCH);
            }
            else
            {
                if (!mTIMER_GET_TMR2RUN)
                {
                    objDir.ubParm_PARM_BOOST = ubBoostTimeOld;
                    mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_OK);
                    mHS2_CLR_HS2_FLAG_ACK_BUSY;
                    mHS2_SET_STATUS0(MC_CYCLE_BASIC);
                    mTIMER_CLR_TMR3RUN;
                    mMC_SET_STATE(MC_STATE_BASIC_READY);
                }
            }
            break;

        case MC_CYCLE_PUNCH_TIMEOUT:

            objDir.ubParm_PARM_BOOST = ubBoostTimeOld;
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

    if (mHS2_GET_HS2_FLAG_ECO_BERO)
    {
        switch (ubMcState)
        {
        case MC_CYCLE_PUNCH_START0:

            mHS2_CLR_HS2_FLAG_PUNCHREQ;
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_BUSY);

            if (!mHS2_GET_FLAG0_PARMOK)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PARMERR);
                mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
                mHS2_CLR_DOUT_NOERROR;
                return;
            }

            if (!mHS2_GET_DIN_OT)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_STARTERR);
                mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
                return;
            }

            mHS2_CLR_DOUT0_VALVES;
            mHS2_SET_HS2_FLAG_ACK_BUSY;
            mHS2_SET_STATUS0(MC_CYCLE_PUNCH);
            mHS2_CLR_DOUT_READY;
            mHS2_CLR_DOUT_F_UP;
            mHS2_SET_DOUT_F_DOWN;
            mHS2_SET_BOOSTREQ_0;
            uwTimer2 = 10;
            mTIMER_SET_TMR2RUN;
            uwTimer3 = 5000;
            mTIMER_SET_TMR3RUN;
            mMC_SET_STATE(MC_STATE_PUNCH_START1_WAIT);
            break;

        case MC_CYCLE_PUNCH_START1_WAIT:

            if (!mTIMER_GET_TMR2RUN)
            {
                mMC_SET_STATE(MC_STATE_PUNCH_START1);
            }
            break;

        case MC_CYCLE_PUNCH_START1:

            if (!mHS2_GET_DIN_OT)
            {
                mHS2_SET_DOUT_F_UP;
                mMC_SET_STATE(MC_STATE_PUNCH_DOWN);
            }
            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UT);
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);
            }
            break;

        case MC_CYCLE_PUNCH_DOWN:

            if (mHS2_GET_DIN_UT)
            {
                mHS2_SET_DOUT_UT;
                mHS2_CLR_DOUT_F_DOWN;
                mHS2_SET_BOOSTREQ_1;
                mMC_SET_STATE(MC_STATE_PUNCH_UT);
            }
            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UT);
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);
            }
            break;

        case MC_CYCLE_PUNCH_UT:

            if (!mHS2_GET_DIN_UT)
            {
                mMC_SET_STATE(MC_STATE_PUNCH_UP);
            }
            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT);
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);
            }
            break;

        case MC_CYCLE_PUNCH_UP:

            if (mHS2_GET_DIN_OT)
            {
                mHS2_CLR_DOUT_F_UP;
                ubBoostTimeOld = objDir.ubParm_PARM_BOOST;
                mHS2_SET_BOOST_TIME_3_5;
                mHS2_SET_BOOSTREQ_0;
                mHS2_CLR_HS2_FLAG_PUNCHREQ;
                mHS2_SET_DOUT_READY;
                mMC_SET_STATE(MC_STATE_PUNCH_READY);
                mHS2_CLR_DOUT_UT;
            }
            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT);
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);
            }
            break;

        case MC_CYCLE_PUNCH_READY:

            if (mHS2_GET_DIN_OT)
            {
                mMC_SET_STATE(MC_STATE_PUNCH_OT);
            }
            if (ubSignal == MC_SIGNAL_PUNCH)
            {
                objDir.ubParm_PARM_BOOST = ubBoostTimeOld;
                mMC_SET_STATE(MC_STATE_PUNCH);
            }
            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT);
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);
            }
            break;

        case MC_CYCLE_PUNCH_OT:

            if (ubSignal == MC_SIGNAL_PUNCH)
            {
                objDir.ubParm_PARM_BOOST = ubBoostTimeOld;
                mMC_SET_STATE(MC_STATE_PUNCH);
            }
            else
            {
                objDir.ubParm_PARM_BOOST = ubBoostTimeOld;
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_OK);
                mHS2_CLR_HS2_FLAG_ACK_BUSY;
                mHS2_SET_STATUS0(MC_CYCLE_BASIC);
                mTIMER_CLR_TMR3RUN;
                mMC_SET_STATE(MC_STATE_BASIC_READY);
            }
            break;

        case MC_CYCLE_PUNCH_TIMEOUT:

            objDir.ubParm_PARM_BOOST = ubBoostTimeOld;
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
}

static void McycleFormStateMachine(uint8_t ubSignal)
{
    static uint8_t ubBoostTimeOld = 0;

    if (mHS2_GET_HS2_FLAG_ECO_POTI)
    {
        switch (ubMcState)
        {
        case MC_CYCLE_FORM_START0:

            mHS2_CLR_HS2_FLAG_FORMREQ;

            if (!mHS2_GET_FLAG0_PARMOK)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PARMERR);
                mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
                mHS2_CLR_DOUT_NOERROR;
                return;
            }

            mHS2_SET_STATUS1(HS2_STATUS1_FORM_BUSY);
            mHS2_SET_HS2_FLAG_ACK_BUSY;
            mHS2_SET_STATUS0(MC_CYCLE_FORM);
            mHS2_CLR_DOUT0_VALVES;
            mHS2_CLR_DOUT_READY;
            mHS2_SET_DOUT_F_DOWN;
            mMC_SET_STATE(MC_STATE_FORM_DOWN);
            uwTimer3 = 2000;
            mTIMER_SET_TMR3RUN;

            if (ubSignal == MC_SIGNAL_FORM_END)
            {
                mMC_SET_STATE(MC_STATE_FORM_UP0);
            }

            break;

        case MC_CYCLE_FORM_DOWN:

            if (objDir.uwParm_RAMPOS > objDir.uwParm_POS_OT + (uint16_t)objDir.ubParm_PARM_UT1)
            {
                mMC_SET_STATE(MC_STATE_FORM_UT);
            }

            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(100);
                mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);
            }

            if (ubSignal == MC_SIGNAL_FORM_END)
            {
                mMC_SET_STATE(MC_STATE_FORM_UP0);
            }

            break;

        case MC_CYCLE_FORM_UT:

            if (ubSignal == MC_SIGNAL_FORM_END)
            {
                mMC_SET_STATE(MC_STATE_FORM_UP0);
            }

            break;

        case MC_CYCLE_FORM_UP0:

            mHS2_CLR_DOUT_F_DOWN;
            mHS2_SET_DOUT_F_UP;
            uwTimer3 = 2000;
            mTIMER_SET_TMR3RUN;
            mMC_SET_STATE(MC_STATE_FORM_UP);

            break;

        case MC_CYCLE_FORM_UP:

            if (objDir.uwParm_RAMPOS < objDir.uwParm_POS6)
            {
                mHS2_SET_DOUT_READY;
                mHS2_CLR_DOUT_UT;
                mHS2_CLR_HS2_FLAG_FORMREQ;
                mHS2_SET_STATUS0(MC_CYCLE_FORM);
                mMC_SET_STATE(MC_STATE_FORM_READY);
            }

            if (objDir.uwParm_RAMPOS < objDir.uwParm_POS_OT + objDir.ubParm_PARM_OT1)
            {
                mHS2_CLR_DOUT_F_UP;
                ubBoostTimeOld = objDir.ubParm_PARM_BOOST;
                mHS2_SET_BOOST_TIME_3_5;
                mHS2_SET_BOOSTREQ_0;
                mMC_SET_STATE(MC_STATE_FORM_UP_1);
            }

            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT);
                mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);
            }
            break;

        case MC_CYCLE_FORM_UP_1:

            if (objDir.uwParm_RAMPOS < objDir.uwParm_POS6)
            {
                mHS2_SET_DOUT_READY;
                mHS2_CLR_DOUT_UT;
                mHS2_CLR_HS2_FLAG_FORMREQ;
                mHS2_SET_STATUS0(MC_CYCLE_FORM);
                mMC_SET_STATE(MC_STATE_FORM_OT);
            }

            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT);
                mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);
            }

            break;

        case MC_CYCLE_FORM_READY:

            objDir.ubParm_PARM_BOOST = ubBoostTimeOld;
            if (objDir.uwParm_RAMPOS < objDir.uwParm_POS_OT + objDir.ubParm_PARM_OT1)
            {
                mHS2_CLR_DOUT_F_UP;
                ubBoostTimeOld = objDir.ubParm_PARM_BOOST;
                mHS2_SET_BOOST_TIME_3_5;
                mHS2_SET_BOOSTREQ_0;
                uwTimer2 = 15;
                mTIMER_SET_TMR2RUN;
                mMC_SET_STATE(MC_STATE_FORM_OT);
            }

            if (ubSignal == MC_SIGNAL_FORM)
            {
                mMC_SET_STATE(MC_STATE_FORM);
            }

            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT);
                mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);
            }
            break;

        case MC_CYCLE_FORM_OT:

            objDir.ubParm_PARM_BOOST = ubBoostTimeOld;
            if (ubSignal == MC_SIGNAL_FORM)
            {
                mMC_SET_STATE(MC_STATE_FORM);
            }
            else
            {
                mHS2_SET_STATUS1(HS2_STATUS1_FORM_OK);
                mHS2_SET_STATUS0(MC_CYCLE_BASIC);
                mHS2_CLR_HS2_FLAG_ACK_BUSY;
                mTIMER_CLR_TMR3RUN;
                mMC_SET_STATE(MC_STATE_BASIC_READY);
            }
            break;

        case MC_CYCLE_FORM_TIMEOUT:

            mHS2_CLR_HS2_FLAG_ACK_BUSY;
            objDir.ubParm_PARM_BOOST = ubBoostTimeOld;
            mHS2_SET_STATUS0(MC_CYCLE_BASIC);
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
            mHS2_CLR_DOUT_NOERROR;
            mHS2_CLR_FLAG0_HOMEOK;
            mHS2_CLR_DOUT0_VALVES;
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

    if (mHS2_GET_HS2_FLAG_ECO_BERO)
    {
        switch (ubMcState)
        {
        case MC_CYCLE_FORM_START0:

            mHS2_CLR_HS2_FLAG_FORMREQ;

            if (!mHS2_GET_DIN_OT)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_STARTERR);
                mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
                return;
            }

            mHS2_SET_STATUS1(HS2_STATUS1_FORM_BUSY);
            mHS2_SET_HS2_FLAG_ACK_BUSY;
            mHS2_SET_STATUS0(MC_CYCLE_FORM);
            mHS2_CLR_DOUT0_VALVES;
            mHS2_CLR_DOUT_READY;
            mHS2_SET_DOUT_F_DOWN;
            uwTimer3 = 2000;
            mTIMER_SET_TMR3RUN;
            mMC_SET_STATE(MC_STATE_FORM_DOWN);
            break;

        case MC_CYCLE_FORM_DOWN:

            if (!mHS2_GET_DIN_OT)
            {
                mMC_SET_STATE(MC_STATE_FORM_UT);
            }
            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_UT);
                mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);
            }
            break;

        case MC_CYCLE_FORM_UT:

            if (ubSignal == MC_SIGNAL_FORM_END)
            {
                mMC_SET_STATE(MC_STATE_FORM_UP0);
            }
            break;

        case MC_CYCLE_FORM_UP0:

            mHS2_CLR_DOUT_F_DOWN;
            mHS2_SET_DOUT_F_UP;
            uwTimer3 = 2000;
            mTIMER_SET_TMR3RUN;
            mMC_SET_STATE(MC_STATE_FORM_UP);

            break;

        case MC_CYCLE_FORM_UP:

            if (mHS2_GET_DIN_OT)
            {
                mHS2_CLR_DOUT_UT;
                mHS2_SET_DOUT_READY;
                ubBoostTimeOld = objDir.ubParm_PARM_BOOST;
                mHS2_SET_BOOST_TIME_3_5;
                mHS2_CLR_DOUT_F_UP;
                mHS2_SET_BOOSTREQ_0;
                mHS2_CLR_HS2_FLAG_FORMREQ;
                mHS2_SET_STATUS0(MC_CYCLE_FORM);
                mMC_SET_STATE(MC_STATE_FORM_READY);
            }
            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT);
                mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);
            }
            break;

        case MC_CYCLE_FORM_READY:

            if (mHS2_GET_DIN_OT)
            {
                uwTimer2 = 15;
                mTIMER_SET_TMR2RUN;
                mMC_SET_STATE(MC_STATE_FORM_OT);
            }
            if (ubSignal == MC_SIGNAL_FORM)
            {
                objDir.ubParm_PARM_BOOST = ubBoostTimeOld;
                mMC_SET_STATE(MC_STATE_FORM);
            }
            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT);
                mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);
            }
            break;

        case MC_CYCLE_FORM_OT:

            if (ubSignal == MC_SIGNAL_FORM)
            {
                objDir.ubParm_PARM_BOOST = ubBoostTimeOld;
                mMC_SET_STATE(MC_STATE_FORM);
            }
            else
            {
                if (!mTIMER_GET_TMR2RUN)
                {
                    objDir.ubParm_PARM_BOOST = ubBoostTimeOld;
                    mHS2_SET_STATUS1(HS2_STATUS1_FORM_OK);
                    mHS2_CLR_HS2_FLAG_ACK_BUSY;
                    mTIMER_CLR_TMR3RUN;
                    mMC_SET_STATE(MC_STATE_BASIC_READY);
                }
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
}

static void McycleHomeStateMachine(uint8_t ubSignal)
{
    UNUSED(ubSignal);
    if (mHS2_GET_HS2_FLAG_ECO_POTI)
    {
        switch (ubMcState)
        {
        case MC_CYCLE_HOME_START:

            mHS2_SET_STATUS1(HS2_STATUS1_HOME_BUSY);
            mHS2_CLR_FLAG0_HOMEOK;
            mHS2_SET_HS2_FLAG_ACK_BUSY;
            mHS2_SET_STATUS0(MC_CYCLE_HOME);
            mHS2_CLR_DOUT_READY;
            mHS2_CLR_DOUT0_VALVES;
            mMC_SET_STATE(MC_STATE_HOME_F_UP);
            objDir.uwParm_POS_OT = 0;
            break;

        case MC_CYCLE_HOME_F_UP:

            mHS2_SET_DOUT_F_UP;
            uwTimer3 = 5000;
            mTIMER_SET_TMR3RUN;
            mMC_SET_STATE(MC_STATE_HOME_SEEK_1);
            break;

        case MC_CYCLE_HOME_SEEK_1:

            if (objDir.uwParm_RAMPOS < HS2_REFPOS1)
            {
                mHS2_CLR_DOUT_F_UP;
                mHS2_SET_DOUT_F_DOWN;
                uwTimer3 = 500;
                mTIMER_SET_TMR3RUN;
                mMC_SET_STATE(MC_STATE_HOME_SEEK_2);
            }
            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_HOME_TMOUT_OT);
                mMC_SET_STATE(MC_STATE_HOME_TIMEOUT);
            }
            break;

        case MC_CYCLE_HOME_SEEK_2:

            if (objDir.uwParm_RAMPOS > HS2_REFPOS2)
            {
                mHS2_CLR_DOUT_F_DOWN;
                mHS2_SET_BOOSTREQ_1;
                mMC_SET_STATE(MC_STATE_HOME_READY);
            }
            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_HOME_TMOUT_UT);
                mMC_SET_STATE(MC_STATE_HOME_TIMEOUT);
            }
            break;

        case MC_CYCLE_HOME_READY:

            mHS2_SET_STATUS1(HS2_STATUS1_HOME_OK);
            mHS2_SET_STATUS0(MC_CYCLE_BASIC);
            mHS2_CLR_HS2_FLAG_ACK_BUSY;
            mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
            mHS2_SET_DOUT_NOERROR;
            mHS2_SET_FLAG0_HOMEOK;
            break;

        case MC_CYCLE_HOME_TIMEOUT:

            mHS2_CLR_HS2_FLAG_ACK_BUSY;
            mHS2_SET_STATUS0(MC_CYCLE_BASIC);
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
            mHS2_CLR_DOUT_NOERROR;
            break;

        default:

            mHS2_CLR_HS2_FLAG_ACK_BUSY;
            mHS2_SET_STATUS0(MC_CYCLE_BASIC);
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
            mHS2_CLR_DOUT_NOERROR;
            break;
        }
        return;
    }

    if (mHS2_GET_HS2_FLAG_ECO_BERO)
    {
        switch (ubMcState)
        {
        case MC_CYCLE_HOME_START:

            mHS2_SET_STATUS1(HS2_STATUS1_HOME_BUSY);
            mHS2_CLR_FLAG0_HOMEOK;
            mHS2_SET_HS2_FLAG_ACK_BUSY;
            mHS2_SET_STATUS0(MC_CYCLE_HOME);
            mHS2_CLR_DOUT_READY;
            mHS2_CLR_DOUT0_VALVES;
            mMC_SET_STATE(MC_STATE_HOME_F_UP);
            uwTimer3 = 5000;
            mTIMER_SET_TMR3RUN;
            break;

        case MC_CYCLE_HOME_F_UP:

            mHS2_SET_DOUT_F_UP;
            mMC_SET_STATE(MC_STATE_HOME_F_UP_WAIT);
            break;

        case MC_CYCLE_HOME_F_UP_WAIT:

            if (mHS2_GET_DIN_OT)
            {
                mHS2_CLR_DOUT_F_UP;
                mHS2_SET_BOOSTREQ_0;
                mMC_SET_STATE(MC_STATE_HOME_SEEK_1);
            }
            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_HOME_TMOUT_UT);
                mMC_SET_STATE(MC_STATE_HOME_TIMEOUT);
            }
            break;

        case MC_CYCLE_HOME_SEEK_1:

            if (!mHS2_GET_DIN_OT)
            {
                mHS2_SET_BOOSTREQ_1;
                uwTimer2 = 50;
                mTIMER_SET_TMR2RUN;
                mMC_SET_STATE(MC_STATE_HOME_SEEK_2);
            }
            else
            {
                mMC_SET_STATE(MC_STATE_HOME_READY);
            }
            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_HOME_TMOUT_OT);
                mMC_SET_STATE(MC_STATE_HOME_TIMEOUT);
            }
            break;

        case MC_CYCLE_HOME_SEEK_2:

            if (!mTIMER_GET_TMR2RUN)
            {
                if (mHS2_GET_DIN_OT)
                {
                    mMC_SET_STATE(MC_STATE_HOME_READY);
                }
            }
            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_HOME_TMOUT_OT);
                mMC_SET_STATE(MC_STATE_HOME_TIMEOUT);
            }
            break;

        case MC_CYCLE_HOME_READY:

            mHS2_SET_STATUS1(HS2_STATUS1_HOME_OK);
            mHS2_CLR_HS2_FLAG_ACK_BUSY;
            mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
            mHS2_SET_STATUS0(MC_CYCLE_BASIC);
            mHS2_SET_DOUT_NOERROR;
            mHS2_SET_FLAG0_HOMEOK;
            break;

        case MC_CYCLE_HOME_TIMEOUT:

            mHS2_CLR_DOUT_F_UP;
            mHS2_CLR_DOUT_F_DOWN;
            mHS2_CLR_HS2_FLAG_ACK_BUSY;
            mHS2_SET_STATUS0(MC_CYCLE_BASIC);
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
            mHS2_CLR_DOUT_NOERROR;
            break;

        default:

            mHS2_CLR_HS2_FLAG_ACK_BUSY;
            mHS2_SET_STATUS0(MC_CYCLE_BASIC);
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
            mHS2_CLR_DOUT_NOERROR;
            break;
        }
        return;
    }
}

static void McycleSeekStateMachine(uint8_t ubSignal)
{
    static uint8_t ubCounter = 0;
    uint8_t        ubTmp;

    ubTmp = 0;

    if (!mHS2_GET_FLAG0_PARMOK)
    {
        mMC_SET_STATE(MC_CYCLE_BASIC_LOCKED);
        mHS2_CLR_DOUT_NOERROR;
        mHS2_CLR_DOUT_READY;
        return;
    }

    switch (ubSignal)
    {
    case MC_SIGNAL_SEEK_UD_POS1:

        objDir.uwParm_POS_OT = objDir.uwParm_POS1;
        mHS2_CLR_HS2_FLAG_SEEKPOS1REQ;
        mMC_SET_STATE(MC_STATE_SEEK);
        break;

    case MC_SIGNAL_SEEK_UD_POS2:

        objDir.uwParm_POS_OT = objDir.uwParm_POS2;
        mHS2_CLR_HS2_FLAG_SEEKPOS2REQ;
        mMC_SET_STATE(MC_STATE_SEEK);
        break;

    default:

        break;
    }

    switch (ubMcState)
    {
    case MC_CYCLE_SEEK_START:

        ubCounter++;
        mHS2_CLR_DOUT0_VALVES;
        mHS2_SET_STATUS1(HS2_STATUS1_SEEK_BUSY);
        mHS2_SET_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_SEEK);
        uwTimer3 = 5000;
        mTIMER_SET_TMR3RUN;
        uwTimer2 = 15;
        mTIMER_SET_TMR2RUN;

        if (objDir.uwParm_RAMPOS < objDir.uwParm_POS_OT)
        {
            mHS2_SET_DOUT_F_DOWN;
            mHS2_CLR_DOUT_F_UP;
            mMC_SET_STATE(MC_STATE_SEEK_DOWN);
            break;
        }
        else if (objDir.uwParm_RAMPOS > objDir.uwParm_POS_OT)
        {
            mHS2_SET_DOUT_F_UP;
            mHS2_CLR_DOUT_F_DOWN;
            mMC_SET_STATE(MC_STATE_SEEK_UP);
            break;
        }
        else
        {
            mMC_SET_STATE(MC_STATE_SEEK_END);
            break;
        }

        break;

    case MC_CYCLE_SEEK_DOWN:

        if (!mTIMER_GET_TMR2RUN)
        {
            mHS2_SET_DOUT_F_UP;
        }

        if (1)
        {
            ubTmp = objDir.ubParm_PARM_UT2 - (objDir.ubParm_PARM_UT2 >> 2);
            if (objDir.uwParm_RAMPOS > (objDir.uwParm_POS_OT - (uint16_t)ubTmp))
            {
                mHS2_CLR_DOUT_F_DOWN;
                mHS2_CLR_DOUT_F_UP;
                mHS2_SET_BOOSTREQ_1;
                uwTimer2 = 4;
                mTIMER_SET_TMR2RUN;
                mMC_SET_STATE(MC_STATE_SEEK_END);
            }
            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_SEEK_TMOUT_UT);
                mMC_SET_STATE(MC_STATE_SEEK_TIMEOUT);
            }
        }
        break;

    case MC_CYCLE_SEEK_UP:

        if (!mTIMER_GET_TMR2RUN)
        {
            mHS2_SET_DOUT_F_DOWN;
        }

        if (1)
        {
            ubTmp = objDir.ubParm_PARM_OT2 - (objDir.ubParm_PARM_OT2 >> 2);
            if (objDir.uwParm_RAMPOS < (objDir.uwParm_POS_OT + (uint16_t)ubTmp))
            {
                mHS2_CLR_DOUT_F_UP;
                mHS2_CLR_DOUT_F_DOWN;
                mHS2_SET_BOOSTREQ_0;
                uwTimer2 = 4;
                mTIMER_SET_TMR2RUN;
                mMC_SET_STATE(MC_STATE_SEEK_END);
            }
            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_SEEK_TMOUT_OT);
                mMC_SET_STATE(MC_STATE_SEEK_TIMEOUT);
            }
        }
        break;

    case MC_CYCLE_SEEK_END:

        ubCounter = 0;
        mHS2_SET_STATUS1(HS2_STATUS1_SEEK_OK);
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);
        mHS2_CLR_DOUT_F_UP;
        mHS2_CLR_DOUT_F_DOWN;
        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mMC_SET_STATE(MC_STATE_BASIC_READY);
        mHS2_SET_HS2_FLAG_SEEKFINISH;
        break;

        if (!mTIMER_GET_TMR2RUN)
        {
            if ((objDir.uwParm_RAMPOS >
                 (objDir.uwParm_POS_OT - (uint16_t)objDir.ubParm_PARM_OT2)) &&
                (objDir.uwParm_RAMPOS < (objDir.uwParm_POS_OT + (uint16_t)objDir.ubParm_PARM_UT2)))
            {
                ubCounter = 0;
                mHS2_SET_STATUS1(HS2_STATUS1_SEEK_OK);
                mHS2_SET_STATUS0(MC_CYCLE_BASIC);
                mHS2_CLR_DOUT_F_UP;
                mHS2_CLR_DOUT_F_DOWN;
                mHS2_SET_DOUT_READY;
                mHS2_CLR_HS2_FLAG_ACK_BUSY;
                mMC_SET_STATE(MC_STATE_BASIC_READY);
                mHS2_SET_HS2_FLAG_SEEKFINISH;
            }
            else
            {
                if (ubCounter > 5)
                {
                    mHS2_SET_STATUS1(HS2_STATUS1_SEEK_ERR);
                    mMC_SET_STATE(MC_STATE_SEEK_TIMEOUT);
                }
                mMC_SET_STATE(MC_STATE_SEEK);
            }
        }
        break;

    case MC_CYCLE_SEEK_TIMEOUT:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_NOERROR;
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_NOERROR;
        break;
    }

    return;
}

static void McycleJogStateMachine(uint8_t ubSignal)
{
    switch (ubSignal)
    {
    case MC_SIGNAL_JOG_STOP:

        mHS2_SET_STATUS0(MC_CYCLE_BASIC);
        mMC_SET_STATE(MC_STATE_BASIC_READY);
        break;

    default:

        break;
    }

    if (ubMcCycle != MC_CYCLE_JOG)
        return;

    switch (ubMcState)
    {
    case MC_CYCLE_JOG_START:

        objDir.uwParm_POS_OT = 0;
        mHS2_SET_STATUS0(MC_CYCLE_JOG);
        mHS2_CLR_DOUT0_VALVES;
        mHS2_CLR_DOUT_READY;
        mMC_SET_STATE(MC_STATE_JOG_WAIT);
        break;

    case MC_CYCLE_JOG_WAIT:

        if (mHS2_GET_DIN_START1 && !mHS2_GET_DIN_START2)
        {
            mHS2_CLR_DOUT_F_UP;
            mHS2_SET_DOUT_F_DOWN;
        }
        else if (!mHS2_GET_DIN_START1 && mHS2_GET_DIN_START2)
        {
            mHS2_CLR_DOUT_F_DOWN;
            mHS2_SET_DOUT_F_UP;
        }
        else
        {
            mHS2_CLR_DOUT_F_DOWN;
            mHS2_CLR_DOUT_F_UP;
        }
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_NOERROR;
        break;
    }
    return;
}

static void Asy232ComHandler()
{
    if (Hs2Rs232_RxGotOverrun())
    {
        Hs2Rs232_RxClearOverrun();
        Hs2Rs232_RxReadDataRegister();

        mASY232_CLR_INDEX_COM;
        mASY232_SET_ERR_COM_FLAG;
    }

    if (Hs2Rs232_RxHasByteToRead() && mASY232_GET_RX_FLAG)
    {
        ubComBuffer[mASY232_GET_INDEX_COM] = Hs2Rs232_RxReadDataRegister();

        ubTimer0 = 250;
        mTIMER_SET_TMR0RUN;
        mASY232_SET_INDEX_COM(mASY232_GET_INDEX_COM + 1);

        if (mASY232_GET_INDEX_COM == ASY232_PROT_LENGTH)
        {
            mASY232_CLR_RX_FLAG;
        }
    }

    if (mASY232_GET_INDEX_COM < 4 && mASY232_GET_INDEX_COM && !mTIMER_GET_TMR0RUN &&
        mASY232_GET_RX_FLAG)
    {
        mASY232_CLR_INDEX_COM;
        mASY232_SET_ERR_COM_FLAG;
    }

    if (mASY232_GET_TX_FLAG)
    {
        if (!Hs2Rs232_TxHasByteToSend() && (mASY232_GET_INDEX_COM))
        {
            Hs2Rs232_TxWriteDataRegister(ubComBuffer[ASY232_PROT_LENGTH - mASY232_GET_INDEX_COM]);
            mASY232_SET_INDEX_COM(mASY232_GET_INDEX_COM - 1);
        }
        if (Hs2Rs232_TxIsCompleted() && !mASY232_GET_INDEX_COM)
        {
            mASY232_CLR_TX_FLAG;
            mASY232_SET_RX_FLAG;
        }
    }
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

        if (mHS2_GET_HS2_FULL)
        {
            if (SelftestDout67Ana0())
                break;
            if (SelftestComRS232())
                break;
        }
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
            if (mHS2_GET_HS2_FULL)
            {
                if (SelftestDout67Ana0())
                {
                    uwTimer3 = 1000;
                    mTIMER_SET_TMR3RUN;
                    while (mTIMER_GET_TMR3RUN)
                        ;
                }
            }
            break;
        case 6:
            if (mHS2_GET_HS2_FULL)
            {
                if (SelftestComRS232())
                {
                    uwTimer3 = 1000;
                    mTIMER_SET_TMR3RUN;
                    while (mTIMER_GET_TMR3RUN)
                        ;
                }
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
    ubTimer1 = objDir.ubParm_PARM_BOOST;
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
    ubTimer1 = objDir.ubParm_PARM_BOOST;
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
    ubTimer1 = objDir.ubParm_PARM_BOOST;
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
    ubTimer1 = objDir.ubParm_PARM_BOOST;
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
    objDir.uwParm_RAMPOS = 0;
    uwTimer3             = 50;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
    {
        Hs2ReadAIN0();
    }
    if ((objDir.uwParm_RAMPOS > 2100) || (objDir.uwParm_RAMPOS < 1900))
    {
        return 1;
    }
    Hs2DOut_DOUT6_SET();
    objDir.uwParm_RAMPOS = 0;
    uwTimer3             = 50;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
    {
        Hs2ReadAIN0();
    }
    if (objDir.uwParm_RAMPOS < 3750)
    {
        Hs2DOut_DOUT6_RESET();
        return 1;
    }
    Hs2DOut_DOUT6_RESET();
    objDir.uwParm_RAMPOS = 0;
    uwTimer3             = 50;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
    {
        Hs2ReadAIN0();
    }
    if ((objDir.uwParm_RAMPOS > 2100) || (objDir.uwParm_RAMPOS < 1900))
    {
        return 1;
    }
    Hs2DOut_DOUT7_SET();
    objDir.uwParm_RAMPOS = 0;
    uwTimer3             = 50;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
    {
        Hs2ReadAIN0();
    }
    if (objDir.uwParm_RAMPOS < 3750)
    {
        Hs2DOut_DOUT7_RESET();
        return 1;
    }
    Hs2DOut_DOUT7_RESET();
    objDir.uwParm_RAMPOS = 0;
    uwTimer3             = 50;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
    {
        Hs2ReadAIN0();
    }
    if ((objDir.uwParm_RAMPOS > 2100) || (objDir.uwParm_RAMPOS < 1900))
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

    if (objDir.ubParm_MODE == 0x0F)
        Selftest();

    Hs2InitParameters();
    Hs2MessageHandler(1);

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

        ubDIN0_OLD = objDir.ubParm_DIN0;
        Hs2ReadDINs();
        Hs2ReadAIN0();

        ubSignal = Hs2GetSignal();
        McycleStateMachine(ubSignal);

        ubSignal = Hs2MessageHandler(0);
        if (ubSignal == MC_SIGNAL_RESET)
            goto WarmStart;

        McycleStateMachine(ubSignal);

        Hs2WriteDOUTs();
        Hs2GenerateBoosterSignal();
    }
}

void P0337_30_main()
{
    local_main();
}
