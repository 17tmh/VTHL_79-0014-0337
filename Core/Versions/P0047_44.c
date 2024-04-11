#include "P0047_44.h"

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

#define HS2_FW_VERSION_MAJOR 47
#define HS2_FW_VERSION_MINOR 44

uint8_t P0047_44_GetVersionMajor()
{
    return HS2_FW_VERSION_MAJOR;
}
uint8_t P0047_44_GetVersionMinor()
{
    return HS2_FW_VERSION_MINOR;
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

#define ASY232_PROT_LENGTH 5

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
#define HS2_STATUS1_SEEK_OK       49

#define HS2_STATUS1_WHEEL_BUSY     50
#define HS2_STATUS1_WHEEL_TMOUT_UT 51
#define HS2_STATUS1_WHEEL_TMOUT_OT 52
#define HS2_STATUS1_WHEEL_OK       59

#define HS2_BOOST_REQ0 0x01
#define HS2_BOOST_REQ1 0x02
#define HS2_BOOST_REQ2 0x04
#define HS2_BOOST_REQ3 0x08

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
#define mHS2_GET_HS2_FLAG_WHEELREQ   (ubHS2Flags & 0x40)
#define mHS2_SET_HS2_FLAG_WHEELREQ   (ubHS2Flags |= 0x40)
#define mHS2_CLR_HS2_FLAG_WHEELREQ   (ubHS2Flags &= ~0x40)

#define mHS2_GET_HS2_FLAG_SEEKPOS1REQ (ubHS2Flags2 & 0x01)
#define mHS2_SET_HS2_FLAG_SEEKPOS1REQ (ubHS2Flags2 |= 0x01)
#define mHS2_CLR_HS2_FLAG_SEEKPOS1REQ (ubHS2Flags2 &= ~0x01)
#define mHS2_GET_HS2_FLAG_SEEKPOS2REQ (ubHS2Flags2 & 0x02)
#define mHS2_SET_HS2_FLAG_SEEKPOS2REQ (ubHS2Flags2 |= 0x02)
#define mHS2_CLR_HS2_FLAG_SEEKPOS2REQ (ubHS2Flags2 &= ~0x02)

#define HS2_CMD_GETDA_FWREV_MIN 0
#define HS2_CMD_GETDA_FWREV_MAJ 1

#define HS2_MODE_0  0x00
#define HS2_MODE_1  0x01
#define HS2_MODE_2  0x02
#define HS2_MODE_8  0x08
#define HS2_MODE_9  0x09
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
#define mHS2_GET_DOUT_ACK     (objDir.ubParm_DOUT0 & 0x80)
#define mHS2_SET_DOUT_ACK     (objDir.ubParm_DOUT0 |= 0x80)
#define mHS2_CLR_DOUT_ACK     (objDir.ubParm_DOUT0 &= ~0x80)
#define mHS2_CLR_DOUT0_ALL    (objDir.ubParm_DOUT0 = 0x00)
#define mHS2_CLR_DOUT0_VALVES                                                                      \
    mHS2_CLR_DOUT_F_DOWN;                                                                          \
    mHS2_CLR_DOUT_F_UP;                                                                            \
    mHS2_CLR_DOUT_S_DOWN;                                                                          \
    mHS2_CLR_DOUT_S_UP;                                                                            \
    mHS2_CLR_DOUT_DOWN_HP

#define mHS2_GET_DOUT_NOERROR
#define mHS2_SET_DOUT_NOERROR
#define mHS2_CLR_DOUT_NOERROR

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

#define mHS2_GET_DIN_REQ    (objDir.ubParm_DIN0 & 0x01)
#define mHS2_GET_DIN_UDSEL  (objDir.ubParm_DIN0 & 0x02)
#define mHS2_GET_DIN_START1 (objDir.ubParm_DIN0 & 0x04)
#define mHS2_GET_DIN_START2 (objDir.ubParm_DIN0 & 0x08)

#define mHS2_GET_DIN_REQ_OLD    (ubDIN0_OLD & 0x01)
#define mHS2_GET_DIN_UDSEL_OLD  (ubDIN0_OLD & 0x02)
#define mHS2_GET_DIN_START1_OLD (ubDIN0_OLD & 0x04)
#define mHS2_GET_DIN_START2_OLD (ubDIN0_OLD & 0x08)
#define mHS2_CLR_DIN_START2_OLD (ubDIN0_OLD &= ~0x08)

#define mHS2_SET_STATUS0(x) (objDir.ubParm_STATUS0 = x)
#define mHS2_GET_STATUS0    (objDir.ubParm_STATUS0)
#define mHS2_SET_STATUS1(x) (objDir.ubParm_STATUS1 = x)
#define mHS2_GET_STATUS1    (objDir.ubParm_STATUS1)

#define HS2_MSG_SIGNAL_NOP  0
#define HS2_MSG_SIGNAL_INIT 1

#define HS2_MSG_INIT      0
#define HS2_MSG_WAIT_REQ  1
#define HS2_MSG_WAIT_DATA 2
#define HS2_MSG_WAIT_CHK  3
#define HS2_MSG_ACCEPT    4
#define HS2_MSG_CONFIRM   5
#define HS2_MSG_REJECT    6

#define HS2_TELE_POS1  (0 * 4096)
#define HS2_TELE_POS2  (1 * 4096)
#define HS2_TELE_POS3  (2 * 4096)
#define HS2_TELE_POS4  (3 * 4096)
#define HS2_TELE_POS5  (4 * 4096)
#define HS2_TELE_POS6  (5 * 4096)
#define HS2_TELE_TIME2 (6 * 4096)
#define HS2_TELE_SPD1  (7 * 4096)
#define HS2_TELE_SPD2  (8 * 4096)
#define HS2_TELE_SPD3  (9 * 4096)
#define HS2_TELE_SPD4  (10 * 4096)
#define HS2_TELE_SPD5  (11 * 4096)
#define HS2_TELE_SPD6  (12 * 4096)
#define HS2_TELE_AUX1  (13 * 4096)
#define HS2_TELE_AUX2  (14 * 4096)
#define HS2_TELE_CMD   (15 * 4096)

#define HS2_CMD_NOP       0
#define HS2_CMD_RESET     1
#define HS2_CMD_HOME      2
#define HS2_CMD_SEEK1     3
#define HS2_CMD_SEEK2     4
#define HS2_CMD_PUNCH     5
#define HS2_CMD_FORM_ON   6
#define HS2_CMD_FORM_OFF  7
#define HS2_CMD_WHEEL_ON  8
#define HS2_CMD_WHEEL_OFF 9
#define HS2_CMD_JOG_ON    10
#define HS2_CMD_JOG_OFF   11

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

#define MC_STATE_WHEEL          ((MC_CYCLE_WHEEL << 8) | MC_CYCLE_WHEEL_START0)
#define MC_STATE_WHEEL_SEEKPOS5 ((MC_CYCLE_WHEEL << 8) | MC_CYCLE_WHEEL_SEEKPOS5)
#define MC_STATE_WHEEL_STAYPOS5 ((MC_CYCLE_WHEEL << 8) | MC_CYCLE_WHEEL_STAYPOS5)
#define MC_STATE_WHEEL_SEEKPOS2 ((MC_CYCLE_WHEEL << 8) | MC_CYCLE_WHEEL_SEEKPOS2)
#define MC_STATE_WHEEL_OT       ((MC_CYCLE_WHEEL << 8) | MC_CYCLE_WHEEL_OT)
#define MC_STATE_WHEEL_TIMEOUT  ((MC_CYCLE_WHEEL << 8) | MC_CYCLE_WHEEL_TIMEOUT)

#define mMC_SET_STATE(x)                                                                           \
    ubMcCycle = (x >> 8);                                                                          \
    ubMcState = (x & 0x0FF);

#define MC_CYCLE_BASIC      0x00
#define MC_CYCLE_HOME       0x01
#define MC_CYCLE_SEEK       0x02
#define MC_CYCLE_PUNCH      0x03
#define MC_CYCLE_FORM       0x04
#define MC_CYCLE_JOG        0x05
#define MC_CYCLE_reserviert 0x06
#define MC_CYCLE_WHEEL      0x13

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

#define MC_CYCLE_WHEEL_START0   0x00
#define MC_CYCLE_WHEEL_SEEKPOS5 0x01
#define MC_CYCLE_WHEEL_STAYPOS5 0x02
#define MC_CYCLE_WHEEL_SEEKPOS2 0x03
#define MC_CYCLE_WHEEL_OT       0x04
#define MC_CYCLE_WHEEL_TIMEOUT  0x05

#define MC_SIGNAL_NOP          1
#define MC_SIGNAL_RESET        2
#define MC_SIGNAL_LOCK         3
#define MC_SIGNAL_UNLOCK       4
#define MC_SIGNAL_HOME         5
#define MC_SIGNAL_SEEK_UD_POS1 6
#define MC_SIGNAL_SEEK_UD_POS2 7

#define MC_SIGNAL_PUNCH 10
#define MC_SIGNAL_FORM  20

#define MC_SIGNAL_JOG_START 30
#define MC_SIGNAL_JOG_STOP  31
#define MC_SIGNAL_JOG_S_UP  32
#define MC_SIGNAL_JOG_S_DN  33

#define MC_SIGNAL_WHEEL_ON  40
#define MC_SIGNAL_WHEEL_OFF 41

static uint8_t  ubComBuffer[ASY232_PROT_LENGTH];
static uint8_t  ubComCtrl;
static uint8_t  ubTimer0 = 0;
static uint8_t  ubTimer1;
static uint16_t uwTimer2;
static uint16_t uwTimer3;
static uint16_t ubTimer1msPrescale;
static uint8_t  ubTimerFlag;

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

static uint8_t  ubDIN0_OLD;
static uint8_t  ubHS2Flags  = 0;
static uint8_t  ubHS2Flags2 = 0;
static uint16_t uwRS232Data;
static uint16_t uwRS232Checksum;
static uint8_t  ubHS2MsgHandlerState;
static uint8_t  ubMsgCounter;
static uint8_t  ubMcCycle;
static uint8_t  ubMcState;

static uint8_t Asy232Init(uint8_t ubBaudrate);
static void    Asy232ComHandler();
static void    InitCpu();
static void    Hs2InitVariables();
static void    Hs2InitParameters();
static void    Hs2GenerateBoosterSignal();
static void    Hs2ReadDINs();
static void    Hs2WriteDOUTs();
static void    Hs2ReadAIN0();
static uint8_t Hs2GetSignal();
static uint8_t Hs2ParameterCheck();
static void    Hs2ParmSet1();
static void    Hs2ParmSet2();
static void    Hs2ParmSet3();
static uint8_t Hs2MessageHandler(uint8_t ubSignal);

static void McycleStateMachine(uint8_t ubSignal);
static void McycleBasicStateMachine(uint8_t ubSignal);
static void McyclePunchStateMachine(uint8_t ubSignal);
static void McycleFormStateMachine(uint8_t ubSignal);
static void McycleWheelStateMachine(uint8_t ubSignal);
static void McycleHomeStateMachine(uint8_t ubSignal);
static void McycleSeekStateMachine(uint8_t ubSignal);
static void McycleJogStateMachine(uint8_t ubSignal);

static void    Selftest();
static uint8_t SelftestBoost01();
static uint8_t SelftestBoost23();
static uint8_t SelftestDout014();
static uint8_t SelftestDout235();
static uint8_t SelftestDout67Ana0();
static uint8_t SelftestComRS232();

static uint8_t Asy232Init(uint8_t ubBaudrate)
{
    return 0;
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

    if (mASY232_GET_INDEX_COM < ASY232_PROT_LENGTH && mASY232_GET_INDEX_COM &&
        !mTIMER_GET_TMR0RUN && mASY232_GET_RX_FLAG)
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
    switch (objDir.ubParm_MODE & 0x07)
    {
    case HS2_MODE_0:

        Hs2ParmSet1();
        mHS2_SET_FLAG0_PARMOK;
        mHS2_SET_ENABLE_BOOSTER;
        break;

    case HS2_MODE_1:

        Hs2ParmSet2();
        mHS2_SET_FLAG0_PARMOK;
        mHS2_SET_ENABLE_BOOSTER;
        break;

    case HS2_MODE_2:

        Hs2ParmSet3();
        mHS2_SET_FLAG0_PARMOK;
        mHS2_SET_ENABLE_BOOSTER;
        break;

    default:

        Hs2ParmSet1();
        mHS2_SET_FLAG0_PARMOK;
        mHS2_CLR_ENABLE_BOOSTER;
        break;
    }

    if (objDir.ubParm_MODE & 0x08)
    {
        Hs2ParmSet3();
        mHS2_SET_FLAG0_PARMOK;
        mHS2_CLR_ENABLE_BOOSTER;
    }

    ubDIN0_OLD          = 0;
    objDir.ubParm_DOUT0 = 0;
    ubHS2Flags          = 0;
    return;
}

static void Hs2ParmSet1()
{
    objDir.ubParm_PARM_OT1  = 64;
    objDir.ubParm_PARM_UT1  = 84;
    objDir.ubParm_PARM_OT2  = 26;
    objDir.ubParm_PARM_UT2  = 18;
    objDir.ubParm_UTREACHED = 60;

    objDir.uwParm_POS1  = 120;
    objDir.uwParm_POS2  = 200;
    objDir.uwParm_POS5  = 400;
    objDir.uwParm_POS6  = 240;
    objDir.ubParm_TIME2 = 100;

    return;
}

static void Hs2ParmSet2()
{
    objDir.ubParm_PARM_OT1  = 131;
    objDir.ubParm_PARM_UT1  = 164;
    objDir.ubParm_PARM_OT2  = 49;
    objDir.ubParm_PARM_UT2  = 33;
    objDir.ubParm_UTREACHED = 120;

    objDir.uwParm_POS1  = 240;
    objDir.uwParm_POS2  = 400;
    objDir.uwParm_POS5  = 800;
    objDir.uwParm_POS6  = 480;
    objDir.ubParm_TIME2 = 100;

    return;
}

static void Hs2ParmSet3()
{
    objDir.ubParm_PARM_OT1  = 90;
    objDir.ubParm_PARM_UT1  = 123;
    objDir.ubParm_PARM_OT2  = 49;
    objDir.ubParm_PARM_UT2  = 33;
    objDir.ubParm_UTREACHED = 90;

    objDir.uwParm_POS1  = 240;
    objDir.uwParm_POS2  = 400;
    objDir.uwParm_POS5  = 800;
    objDir.uwParm_POS6  = 480;
    objDir.ubParm_TIME2 = 100;

    return;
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

    if (objDir.ubParm_DOUT0 & 0x04)
        Hs2DOut_DOUT2_SET();
    else
        Hs2DOut_DOUT2_RESET();

    if (objDir.ubParm_DOUT0 & 0x08)
        Hs2DOut_DOUT3_SET();
    else
        Hs2DOut_DOUT3_RESET();

    if (objDir.ubParm_DOUT0 & 0x10)
        Hs2DOut_DOUT4_SET();
    else
        Hs2DOut_DOUT4_RESET();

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

        if (mHS2_GET_HS2_FLAG_FORMREQ || (mHS2_GET_HS2_FLAG_WHEELREQ && mHS2_GET_DIN_START2))
        {
            mHS2_CLR_DIN_START2_OLD;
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
        if (objDir.ubParm_TIME2 == 0)
        {
            ubSig = MC_SIGNAL_WHEEL_ON;
            mHS2_SET_HS2_FLAG_WHEELREQ;
        }
        else
        {
            ubSig = MC_SIGNAL_FORM;
            mHS2_SET_HS2_FLAG_FORMREQ;
        }
    }

    if (!mHS2_GET_DIN_START2 && mHS2_GET_DIN_START2_OLD)
    {
        if (objDir.ubParm_TIME2 == 0)
        {
            ubSig = MC_SIGNAL_WHEEL_OFF;
            mHS2_CLR_HS2_FLAG_WHEELREQ;
        }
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

        case HS2_BOOST_REQ2:

            mHS2_CLR_BOOSTREQ_2;
            Hs2BoostOut_BOOST2_SET();
            break;

        case HS2_BOOST_REQ3:

            mHS2_CLR_BOOSTREQ_3;
            Hs2BoostOut_BOOST3_SET();
            break;

        default:
            objDir.ubParm_BOOSTREQ = 0;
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
    case HS2_MODE_1:
    case HS2_MODE_2:

        if (objDir.uwParm_POS2 - objDir.uwParm_POS1 < 160)
            return (1);
        if (objDir.uwParm_POS5 - objDir.uwParm_POS2 < 240)
            return (1);
        if (objDir.uwParm_POS6 - objDir.uwParm_POS2 < 80)
            return (1);
        if (objDir.uwParm_POS5 - objDir.uwParm_POS6 < 120)
            return (1);

        break;

    case HS2_MODE_0:
    case HS2_MODE_14:

        if (objDir.uwParm_POS2 - objDir.uwParm_POS1 < 80)
            return (1);
        if (objDir.uwParm_POS5 - objDir.uwParm_POS2 < 120)
            return (1);
        if (objDir.uwParm_POS6 - objDir.uwParm_POS2 < 40)
            return (1);
        if (objDir.uwParm_POS5 - objDir.uwParm_POS6 < 60)
            return (1);

        break;

    default:

        break;
    }

    return (0);
}

static uint8_t Hs2MessageHandler(uint8_t ubSignal)
{
    switch (ubSignal)
    {
    case HS2_MSG_SIGNAL_INIT:

        ubHS2MsgHandlerState = HS2_MSG_INIT;
        break;

    case HS2_MSG_SIGNAL_NOP:

        break;

    default:

        ubHS2MsgHandlerState = HS2_MSG_INIT;
        break;
    }

    ubSignal = MC_SIGNAL_NOP;

    if ((mHS2_GET_DIN_REQ && !mHS2_GET_DIN_REQ_OLD) || (objDir.ubParm_MODE & 0x8))
        goto HS2_MSG_WAIT_REQ_ACTION;

    switch (ubHS2MsgHandlerState)
    {
    case HS2_MSG_INIT:

        if (!(objDir.ubParm_MODE & 0x8))
            mHS2_CLR_DOUT_ACK;

        ubHS2MsgHandlerState = HS2_MSG_WAIT_REQ;
        break;

    case HS2_MSG_WAIT_REQ:

        if ((mHS2_GET_DIN_REQ && !mHS2_GET_DIN_REQ_OLD) || (objDir.ubParm_MODE & 0x8))
        {
        HS2_MSG_WAIT_REQ_ACTION:
            mASY232_CLR_COM_CTRL;
            mASY232_SET_RX_FLAG;
            uwRS232Checksum = 0;
            Asy232Init(ASY_BAUD_9600_8_20MHZ);
            if (!(objDir.ubParm_MODE & 0x8))
                mHS2_CLR_DOUT_ACK;
            ubHS2MsgHandlerState = HS2_MSG_WAIT_DATA;
        }
        break;

    case HS2_MSG_WAIT_DATA:

        if (mASY232_GET_ERR_COM_FLAG)
            ubHS2MsgHandlerState = HS2_MSG_INIT;

        if (!mASY232_GET_RX_FLAG && !mASY232_GET_ERR_COM_FLAG)
        {
            uwRS232Data = (uint16_t)ubComBuffer[2];
            uwRS232Data <<= 8;
            uwRS232Data |= (uint16_t)ubComBuffer[3];
            mASY232_CLR_COM_CTRL;
            mASY232_SET_RX_FLAG;
            ubHS2MsgHandlerState = HS2_MSG_WAIT_CHK;
        }
        break;

    case HS2_MSG_WAIT_CHK:

        if (mASY232_GET_ERR_COM_FLAG)
            ubHS2MsgHandlerState = HS2_MSG_INIT;

        if (!mASY232_GET_RX_FLAG && !mASY232_GET_ERR_COM_FLAG)
        {
            uwRS232Checksum = (uint16_t)ubComBuffer[2];
            uwRS232Checksum <<= 8;
            uwRS232Checksum |= (uint16_t)ubComBuffer[3];
            if (uwRS232Data == uwRS232Checksum)
            {
                ubHS2MsgHandlerState = HS2_MSG_ACCEPT;
            }
            else
            {
                ubHS2MsgHandlerState = HS2_MSG_REJECT;
            }
        }
        break;

    case HS2_MSG_ACCEPT:

        if (uwRS232Data >= HS2_TELE_CMD)

        {
            uwRS232Data -= HS2_TELE_CMD;

            switch ((uint8_t)uwRS232Data)
            {
            case HS2_CMD_RESET:

                ubSignal             = MC_SIGNAL_RESET;
                ubHS2MsgHandlerState = HS2_MSG_CONFIRM;
                break;

            case HS2_CMD_HOME:

                ubSignal             = MC_SIGNAL_HOME;
                ubHS2MsgHandlerState = HS2_MSG_CONFIRM;
                break;

            case HS2_CMD_SEEK1:

                ubSignal             = MC_SIGNAL_SEEK_UD_POS1;
                ubHS2MsgHandlerState = HS2_MSG_CONFIRM;
                break;

            case HS2_CMD_SEEK2:

                ubSignal             = MC_SIGNAL_SEEK_UD_POS2;
                ubHS2MsgHandlerState = HS2_MSG_CONFIRM;
                break;

            case HS2_CMD_PUNCH:

                ubSignal             = MC_SIGNAL_PUNCH;
                ubHS2MsgHandlerState = HS2_MSG_CONFIRM;
                break;

            case HS2_CMD_FORM_ON:

                ubSignal             = MC_SIGNAL_FORM;
                ubHS2MsgHandlerState = HS2_MSG_CONFIRM;
                break;

            case HS2_CMD_WHEEL_ON:
                ubSignal             = MC_SIGNAL_WHEEL_ON;
                ubHS2MsgHandlerState = HS2_MSG_CONFIRM;
                break;

            case HS2_CMD_WHEEL_OFF:
                ubSignal             = MC_SIGNAL_WHEEL_OFF;
                ubHS2MsgHandlerState = HS2_MSG_CONFIRM;
                break;

            case HS2_CMD_JOG_ON:

                ubSignal             = MC_SIGNAL_JOG_START;
                ubHS2MsgHandlerState = HS2_MSG_CONFIRM;
                break;

            case HS2_CMD_JOG_OFF:

                ubSignal             = MC_SIGNAL_JOG_STOP;
                ubHS2MsgHandlerState = HS2_MSG_CONFIRM;
                break;

            default:

                ubHS2MsgHandlerState = HS2_MSG_REJECT;
                break;
            }
        }

        else if (uwRS232Data >= HS2_TELE_TIME2)
        {
            objDir.ubParm_TIME2 = (uint8_t)(uwRS232Data - HS2_TELE_TIME2);
            if (Hs2ParameterCheck())
                mHS2_CLR_FLAG0_PARMOK;
            else
                mHS2_SET_FLAG0_PARMOK;
            ubHS2MsgHandlerState = HS2_MSG_CONFIRM;
        }

        else if (uwRS232Data >= HS2_TELE_POS6)
        {
            objDir.uwParm_POS6 = uwRS232Data - HS2_TELE_POS6;
            if (Hs2ParameterCheck())
                mHS2_CLR_FLAG0_PARMOK;
            else
                mHS2_SET_FLAG0_PARMOK;
            ubHS2MsgHandlerState = HS2_MSG_CONFIRM;
        }

        else if (uwRS232Data >= HS2_TELE_POS5)
        {
            objDir.uwParm_POS5 = uwRS232Data - HS2_TELE_POS5;
            if (Hs2ParameterCheck())
                mHS2_CLR_FLAG0_PARMOK;
            else
                mHS2_SET_FLAG0_PARMOK;
            ubHS2MsgHandlerState = HS2_MSG_CONFIRM;
        }

        else if (uwRS232Data >= HS2_TELE_POS2)
        {
            objDir.uwParm_POS2 = uwRS232Data - HS2_TELE_POS2;
            if (Hs2ParameterCheck())
                mHS2_CLR_FLAG0_PARMOK;
            else
                mHS2_SET_FLAG0_PARMOK;
            ubHS2MsgHandlerState = HS2_MSG_CONFIRM;
        }

        else if (uwRS232Data >= HS2_TELE_POS1)
        {
            objDir.uwParm_POS1 = uwRS232Data - HS2_TELE_POS1;
            if (Hs2ParameterCheck())
                mHS2_CLR_FLAG0_PARMOK;
            else
                mHS2_SET_FLAG0_PARMOK;
            ubHS2MsgHandlerState = HS2_MSG_CONFIRM;
        }

        else
        {
            ubHS2MsgHandlerState = HS2_MSG_REJECT;
        }

        break;

    case HS2_MSG_CONFIRM:

        mHS2_SET_DOUT_ACK;
        ubHS2MsgHandlerState = HS2_MSG_WAIT_REQ;
        ubMsgCounter++;
        break;

    case HS2_MSG_REJECT:

        mHS2_CLR_DOUT_ACK;
        ubHS2MsgHandlerState = HS2_MSG_INIT;
        break;
    }

    if (ubSignal == MC_SIGNAL_RESET)
    {
        mHS2_SET_DOUT_ACK;
        Hs2WriteDOUTs();
        uwTimer2 = 20;
        mTIMER_SET_TMR2RUN;
        while (mTIMER_GET_TMR2RUN)
            ;
    }

    return (ubSignal);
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

        McycleHomeStateMachine(ubSignal);
        break;

    case MC_CYCLE_SEEK:

        McycleSeekStateMachine(ubSignal);
        break;

    case MC_CYCLE_PUNCH:

        McyclePunchStateMachine(ubSignal);
        break;

    case MC_CYCLE_FORM:

        McycleFormStateMachine(ubSignal);
        break;

    case MC_CYCLE_WHEEL:

        McycleWheelStateMachine(ubSignal);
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

        mHS2_CLR_DOUT0_VALVES;
        mHS2_CLR_DOUT_READY;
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

        if (mHS2_GET_FLAG0_PARMOK)
        {
            mMC_SET_STATE(MC_STATE_BASIC_READY);
        }

        switch (ubSignal)
        {
        case MC_SIGNAL_HOME:

            mMC_SET_STATE(MC_STATE_HOME);
            break;

        case MC_SIGNAL_SEEK_UD_POS1:

            objDir.uwParm_POS_OT = objDir.uwParm_POS1;
            mMC_SET_STATE(MC_STATE_SEEK);
            break;

        case MC_SIGNAL_SEEK_UD_POS2:

            objDir.uwParm_POS_OT = objDir.uwParm_POS2;
            mMC_SET_STATE(MC_STATE_SEEK);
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

        case MC_SIGNAL_WHEEL_ON:

            mMC_SET_STATE(MC_STATE_WHEEL);
            break;

        case MC_SIGNAL_SEEK_UD_POS1:

            objDir.uwParm_POS_OT = objDir.uwParm_POS1;
            mMC_SET_STATE(MC_STATE_SEEK);
            break;

        case MC_SIGNAL_SEEK_UD_POS2:

            objDir.uwParm_POS_OT = objDir.uwParm_POS2;
            mMC_SET_STATE(MC_STATE_SEEK);
            break;

        case MC_SIGNAL_JOG_START:

            mMC_SET_STATE(MC_STATE_JOG);
            break;

        default:

            break;
        }

        if (mHS2_GET_FLAG0_PARMOK && mHS2_GET_FLAG0_HOMEOK)
        {
            if (objDir.uwParm_RAMPOS <= objDir.uwParm_POS6)
            {
                mHS2_SET_DOUT_READY;
            }
            else
            {
                mHS2_CLR_DOUT_READY;
            }
        }

        if (mHS2_GET_FLAG0_PARMOK)
        {
            if (!mTIMER_GET_TMR3RUN && !mHS2_GET_HS2_FLAG_OTTIMER && !mHS2_GET_HS2_FLAG_OTCORR)
            {
                uwTimer3 = 2000;
                mTIMER_SET_TMR3RUN;
                mHS2_SET_HS2_FLAG_OTTIMER;
            }

            if (!mTIMER_GET_TMR3RUN && mHS2_GET_HS2_FLAG_OTTIMER && !mHS2_GET_HS2_FLAG_OTCORR)
            {
                mHS2_CLR_HS2_FLAG_OTTIMER;

                if (objDir.uwParm_POS_OT == objDir.uwParm_POS1)
                {
                    if (objDir.uwParm_RAMPOS >
                            (objDir.uwParm_POS_OT +
                             ((uint16_t)objDir.ubParm_PARM_UT2 + (objDir.ubParm_PARM_UT2 >> 1))) ||
                        objDir.uwParm_RAMPOS <
                            (objDir.uwParm_POS_OT -
                             ((uint16_t)objDir.ubParm_PARM_OT2 + (objDir.ubParm_PARM_OT2 >> 1))))
                    {
                        mMC_SET_STATE(MC_STATE_SEEK);
                        mHS2_SET_HS2_FLAG_OTCORR;
                        McycleSeekStateMachine(MC_SIGNAL_SEEK_UD_POS1);
                    }
                }
                if (objDir.uwParm_POS_OT == objDir.uwParm_POS2)
                {
                    if (objDir.uwParm_RAMPOS >
                            objDir.uwParm_POS_OT + (uint16_t)objDir.ubParm_PARM_UT2 ||
                        objDir.uwParm_RAMPOS <
                            objDir.uwParm_POS_OT - (uint16_t)objDir.ubParm_PARM_OT2)
                    {
                        mMC_SET_STATE(MC_STATE_SEEK);
                        mHS2_SET_HS2_FLAG_OTCORR;
                        McycleSeekStateMachine(MC_SIGNAL_SEEK_UD_POS2);
                    }
                }
            }
        }
        else
        {
            mHS2_CLR_HS2_FLAG_OTCORR;
            mHS2_SET_HS2_FLAG_OTTIMER;
        }

        break;

    default:

        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_READY;
        break;
    }

    return;
}

static void McycleWheelStateMachine(uint8_t ubSignal)
{
    switch (ubSignal)
    {
    default:

        break;
    }

    switch (ubMcState)
    {
    case MC_CYCLE_WHEEL_START0:

        mHS2_CLR_HS2_FLAG_WHEELREQ;

        if (!mHS2_GET_FLAG0_PARMOK)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PARMERR);
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
            mHS2_CLR_DOUT_READY;
            return;
        }

        mHS2_SET_STATUS1(HS2_STATUS1_WHEEL_BUSY);
        mHS2_SET_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_WHEEL);
        mHS2_CLR_DOUT0_VALVES;
        mHS2_SET_DOUT_READY;
        mHS2_SET_DOUT_DOWN_HP;
        mHS2_SET_DOUT_S_DOWN;
        uwTimer3 = 2000;
        mTIMER_SET_TMR3RUN;
        uwTimer2 = 20;
        mTIMER_SET_TMR2RUN;
        mMC_SET_STATE(MC_STATE_WHEEL_SEEKPOS5);

        if (ubSignal == MC_SIGNAL_WHEEL_OFF)
        {
            mHS2_CLR_DOUT_S_DOWN;
            mHS2_SET_DOUT_S_UP;
            uwTimer3 = 2000;
            mTIMER_SET_TMR3RUN;
            mMC_SET_STATE(MC_STATE_WHEEL_SEEKPOS2);
        }

        break;

    case MC_CYCLE_WHEEL_SEEKPOS5:

        if (ubSignal == MC_SIGNAL_WHEEL_OFF)
        {
            mHS2_CLR_DOUT_S_DOWN;
            mHS2_SET_DOUT_S_UP;
            uwTimer3 = 2000;
            mTIMER_SET_TMR3RUN;
            mMC_SET_STATE(MC_STATE_WHEEL_STAYPOS5);
        }

        if (!mTIMER_GET_TMR3RUN)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_WHEEL_TMOUT_UT);
            mMC_SET_STATE(MC_STATE_WHEEL_TIMEOUT);
            break;
        }

        if (objDir.uwParm_RAMPOS > objDir.uwParm_POS5 - (uint16_t)objDir.ubParm_PARM_UT2)
        {
            mHS2_SET_DOUT_UT;
            mHS2_CLR_DOUT_S_DOWN;

            mMC_SET_STATE(MC_STATE_WHEEL_STAYPOS5);
        }

        if (ubSignal == MC_SIGNAL_WHEEL_OFF)
        {
            mHS2_CLR_DOUT_DOWN_HP;
            mHS2_CLR_DOUT_S_DOWN;
            mHS2_SET_DOUT_S_UP;
            uwTimer3 = 2000;
            mTIMER_SET_TMR3RUN;
            mMC_SET_STATE(MC_STATE_WHEEL_SEEKPOS2);
        }

        break;

    case MC_CYCLE_WHEEL_STAYPOS5:

        if (ubSignal == MC_SIGNAL_WHEEL_OFF)
        {
            mHS2_CLR_DOUT_DOWN_HP;
            mHS2_CLR_DOUT_S_DOWN;
            mHS2_SET_DOUT_S_UP;
            uwTimer3 = 2000;
            mTIMER_SET_TMR3RUN;
            mMC_SET_STATE(MC_STATE_WHEEL_SEEKPOS2);
        }
        break;

    case MC_CYCLE_WHEEL_SEEKPOS2:

        if (!mTIMER_GET_TMR3RUN)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_WHEEL_TMOUT_OT);
            mMC_SET_STATE(MC_STATE_WHEEL_TIMEOUT);
            break;
        }

        if (objDir.uwParm_RAMPOS < objDir.uwParm_POS6)
        {
            mHS2_CLR_DOUT_UT;

            mHS2_CLR_HS2_FLAG_WHEELREQ;
            mHS2_SET_STATUS0(MC_CYCLE_WHEEL);
        }

        if (objDir.uwParm_RAMPOS < objDir.uwParm_POS_OT + objDir.ubParm_PARM_OT2)
        {
            mHS2_SET_BOOSTREQ_2;
            mHS2_CLR_DOUT_S_UP;
            mHS2_CLR_DOUT_DOWN_HP;
            mMC_SET_STATE(MC_STATE_WHEEL_OT);
        }

        if (ubSignal == MC_SIGNAL_WHEEL_ON)
        {
            mMC_SET_STATE(MC_STATE_WHEEL);
            break;
        }

        break;

    case MC_CYCLE_WHEEL_OT:

        if (ubSignal == MC_SIGNAL_WHEEL_ON)
        {
            mMC_SET_STATE(MC_STATE_WHEEL);
            break;
        }
        else
        {
            mHS2_SET_STATUS1(HS2_STATUS1_WHEEL_OK);
            mHS2_CLR_HS2_FLAG_ACK_BUSY;
            mTIMER_CLR_TMR3RUN;
            mMC_SET_STATE(MC_STATE_BASIC_READY);
        }

        break;

    case MC_CYCLE_WHEEL_TIMEOUT:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_WHEEL);
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_READY;
        mHS2_CLR_FLAG0_HOMEOK;

        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_READY;
        mHS2_CLR_FLAG0_HOMEOK;
        break;
    }
    return;
}

static void McyclePunchStateMachine(uint8_t ubSignal)
{
    switch (ubMcState)
    {
    case MC_CYCLE_PUNCH_START0:

        mHS2_CLR_DOUT_UT;
        mHS2_CLR_HS2_FLAG_PUNCHREQ;
        mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_BUSY);

        if (!mHS2_GET_FLAG0_PARMOK)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PARMERR);
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
            mHS2_CLR_DOUT_READY;
            return;
        }

        mHS2_CLR_DOUT0_VALVES;
        mHS2_SET_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_PUNCH);
        mHS2_CLR_DOUT_READY;
        mHS2_CLR_DOUT_F_UP;
        mHS2_SET_DOUT_DOWN_HP;
        mHS2_SET_DOUT_F_DOWN;
        mHS2_SET_BOOSTREQ_0;
        uwTimer2 = 10;
        mTIMER_SET_TMR2RUN;
        uwTimer3 = 1000;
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
            if (!mHS2_GET_FLAG0_HLTEST)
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

        if (objDir.uwParm_RAMPOS > (objDir.uwParm_POS5 - objDir.ubParm_UTREACHED))
            mHS2_SET_DOUT_UT;

        if (objDir.uwParm_RAMPOS > objDir.uwParm_POS5 - (uint16_t)objDir.ubParm_PARM_UT1)
        {
            mHS2_SET_DOUT_F_UP;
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

        if (objDir.uwParm_RAMPOS > (objDir.uwParm_POS5 - objDir.ubParm_UTREACHED))
            mHS2_SET_DOUT_UT;

        if (objDir.uwParm_RAMPOS < objDir.uwParm_POS5 - (uint16_t)objDir.ubParm_PARM_UT1)
        {
            if (!mHS2_GET_FLAG0_HLTEST)
                mHS2_CLR_DOUT_F_UP;

            mHS2_CLR_DOUT_DOWN_HP;
            mMC_SET_STATE(MC_STATE_PUNCH_UP);
        }
        if (!mTIMER_GET_TMR3RUN)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UT);
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);
        }
        break;

    case MC_CYCLE_PUNCH_UP:

        if (objDir.uwParm_RAMPOS < objDir.uwParm_POS_OT + objDir.ubParm_PARM_OT1)
        {
            mHS2_CLR_DOUT_DOWN_HP;
            if (mHS2_GET_FLAG0_HLTEST)
                mHS2_CLR_DOUT_F_UP;
        }
        if (objDir.uwParm_RAMPOS < objDir.uwParm_POS6)
        {
            mHS2_CLR_DOUT_DOWN_HP;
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

        if (objDir.uwParm_RAMPOS < objDir.uwParm_POS_OT + objDir.ubParm_PARM_OT1)
        {
            if (mHS2_GET_FLAG0_HLTEST)
                mHS2_CLR_DOUT_F_UP;
            mMC_SET_STATE(MC_STATE_PUNCH_OT);
        }
        if (ubSignal == MC_SIGNAL_PUNCH)
        {
            mMC_SET_STATE(MC_STATE_PUNCH);
            break;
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
            mMC_SET_STATE(MC_STATE_PUNCH);
            break;
        }
        else
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_OK);
            mHS2_CLR_HS2_FLAG_ACK_BUSY;
            mHS2_SET_STATUS0(MC_CYCLE_BASIC);

            mTIMER_CLR_TMR3RUN;
            mHS2_CLR_HS2_FLAG_OTTIMER;

            mMC_SET_STATE(MC_STATE_BASIC_READY);
        }
        break;

    case MC_CYCLE_PUNCH_TIMEOUT:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_PUNCH);
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_READY;
        mHS2_CLR_FLAG0_HOMEOK;
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_READY;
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

        if (!mHS2_GET_FLAG0_PARMOK)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PARMERR);
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
            mHS2_CLR_DOUT_READY;
            return;
        }

        mHS2_SET_STATUS1(HS2_STATUS1_FORM_BUSY);
        mHS2_SET_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_FORM);
        mHS2_CLR_DOUT0_VALVES;
        mHS2_CLR_DOUT_READY;
        mHS2_SET_DOUT_DOWN_HP;
        mHS2_SET_DOUT_S_DOWN;

        uwTimer3 = 0x07D0;
        mTIMER_SET_TMR3RUN;
        uwTimer2 = 0x11;
        mTIMER_SET_TMR2RUN;
        mMC_SET_STATE(MC_STATE_FORM_START1_WAIT);
        break;

    case MC_CYCLE_FORM_START1_WAIT:

        if (!mTIMER_GET_TMR2RUN)
        {
            mMC_SET_STATE(MC_STATE_FORM_START1);
        }
        break;

    case MC_CYCLE_FORM_START1:

        if (objDir.uwParm_RAMPOS > objDir.uwParm_POS_OT + (uint16_t)objDir.ubParm_PARM_OT2)
        {
            mMC_SET_STATE(MC_STATE_FORM_DOWN);
        }
        if (!mTIMER_GET_TMR3RUN)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_UT);
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);
        }
        break;

    case MC_CYCLE_FORM_DOWN:

        if (objDir.uwParm_RAMPOS > objDir.uwParm_POS5 - (uint16_t)objDir.ubParm_PARM_UT2)
        {
            mHS2_SET_DOUT_UT;
            mHS2_CLR_DOUT_S_DOWN;
            mHS2_SET_BOOSTREQ_3;
            uwTimer2 = (uint16_t)objDir.ubParm_TIME2;
            mTIMER_SET_TMR2RUN;
            mMC_SET_STATE(MC_STATE_FORM_UT_WAIT);
        }
        if (!mTIMER_GET_TMR3RUN)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_UT);
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);
            break;
        }
        break;

    case MC_CYCLE_FORM_UT_WAIT:

        if (!mTIMER_GET_TMR2RUN)
        {
            mHS2_SET_DOUT_S_UP;

            uwTimer3 = 0x07d0;
            mTIMER_SET_TMR3RUN;
            ubMcState = MC_CYCLE_FORM_UT;
        }
        break;

    case MC_CYCLE_FORM_UT:

        if (objDir.uwParm_RAMPOS < objDir.uwParm_POS5 - (uint16_t)objDir.ubParm_PARM_UT2)
        {
            mMC_SET_STATE(MC_STATE_FORM_UP);
        }
        if (!mTIMER_GET_TMR3RUN)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT);
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);
            break;
        }
        break;

    case MC_CYCLE_FORM_UP:

        if (objDir.uwParm_RAMPOS < objDir.uwParm_POS6)
        {
            mHS2_CLR_DOUT_UT;
            mHS2_SET_DOUT_READY;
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

        if (objDir.uwParm_RAMPOS < objDir.uwParm_POS_OT + objDir.ubParm_PARM_OT2)
        {
            mHS2_SET_BOOSTREQ_2;
            mHS2_CLR_DOUT_S_UP;
            mHS2_CLR_DOUT_DOWN_HP;
            mMC_SET_STATE(MC_STATE_FORM_OT);
        }
        if (ubSignal == MC_SIGNAL_FORM)
        {
            mHS2_SET_BOOSTREQ_2;
            mHS2_CLR_DOUT_S_UP;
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
        mHS2_SET_STATUS0(MC_CYCLE_FORM);
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_READY;
        mHS2_CLR_FLAG0_HOMEOK;
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_READY;
        mHS2_CLR_FLAG0_HOMEOK;
        break;
    }
    return;
}

static void McycleHomeStateMachine(uint8_t ubSignal)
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

        mHS2_SET_DOUT_DOWN_HP;
        mHS2_SET_DOUT_F_UP;
        uwTimer2 = 50;
        mTIMER_SET_TMR2RUN;
        mMC_SET_STATE(MC_STATE_HOME_F_UP_WAIT);
        break;

    case MC_CYCLE_HOME_F_UP_WAIT:

        if (!mTIMER_GET_TMR2RUN)
        {
            mHS2_CLR_DOUT_F_UP;
            mHS2_SET_DOUT_S_UP;
            uwTimer3 = 5000;
            mTIMER_SET_TMR3RUN;
            mMC_SET_STATE(MC_STATE_HOME_SEEK_1);
        }
        break;

    case MC_CYCLE_HOME_SEEK_1:

        if (objDir.uwParm_RAMPOS < HS2_REFPOS1)
        {
            mHS2_CLR_DOUT_S_UP;
            mHS2_SET_DOUT_S_DOWN;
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
            mHS2_CLR_DOUT_S_DOWN;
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
        mHS2_CLR_DOUT_S_DOWN;
        mHS2_CLR_DOUT_S_UP;
        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_CLR_DOUT_DOWN_HP;
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);

        mHS2_SET_FLAG0_HOMEOK;
        break;

    case MC_CYCLE_HOME_TIMEOUT:

        mHS2_CLR_DOUT_DOWN_HP;
        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_READY;
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_READY;
        break;
    }
    return;
}

static void McycleSeekStateMachine(uint8_t ubSignal)
{
    if (!mHS2_GET_FLAG0_PARMOK)
    {
        mMC_SET_STATE(MC_CYCLE_BASIC_LOCKED);
        mHS2_CLR_DOUT_NOERROR;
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

        mHS2_CLR_DOUT0_VALVES;
        mHS2_SET_STATUS1(HS2_STATUS1_SEEK_BUSY);
        mHS2_SET_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_SEEK);

        uwTimer3 = 5000;
        mTIMER_SET_TMR3RUN;
        if (!mHS2_GET_HS2_FLAG_OTCORR)
        {
            mHS2_CLR_DOUT_READY;
        }

        if (objDir.uwParm_RAMPOS < objDir.uwParm_POS_OT)
        {
            mHS2_SET_DOUT_DOWN_HP;
            mHS2_SET_DOUT_S_DOWN;
            mHS2_CLR_DOUT_S_UP;
            mMC_SET_STATE(MC_STATE_SEEK_DOWN);
            break;
        }
        else if (objDir.uwParm_RAMPOS > objDir.uwParm_POS_OT)
        {
            mHS2_SET_DOUT_DOWN_HP;
            mHS2_SET_DOUT_S_UP;
            mHS2_CLR_DOUT_S_DOWN;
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

        if (objDir.uwParm_RAMPOS > (objDir.uwParm_POS_OT - (uint16_t)objDir.ubParm_PARM_UT2))
        {
            mHS2_CLR_DOUT_S_DOWN;
            mHS2_SET_BOOSTREQ_3;
            mMC_SET_STATE(MC_STATE_SEEK_END);
        }
        if (!mTIMER_GET_TMR3RUN)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_SEEK_TMOUT_UT);
            mMC_SET_STATE(MC_STATE_SEEK_TIMEOUT);
        }
        break;

    case MC_CYCLE_SEEK_UP:

        if (objDir.uwParm_RAMPOS < (objDir.uwParm_POS_OT + (uint16_t)objDir.ubParm_PARM_OT2))
        {
            mHS2_CLR_DOUT_S_UP;
            mHS2_SET_BOOSTREQ_2;
            mMC_SET_STATE(MC_STATE_SEEK_END);
        }
        if (!mTIMER_GET_TMR3RUN)
        {
            mHS2_SET_STATUS1(HS2_STATUS1_SEEK_TMOUT_OT);
            mMC_SET_STATE(MC_STATE_SEEK_TIMEOUT);
        }

        break;

    case MC_CYCLE_SEEK_END:

        mHS2_SET_STATUS1(HS2_STATUS1_SEEK_OK);
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);
        mHS2_CLR_DOUT_DOWN_HP;
        mHS2_CLR_DOUT_S_UP;
        mHS2_CLR_DOUT_S_DOWN;
        mHS2_SET_DOUT_READY;
        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mTIMER_CLR_TMR3RUN;
        mMC_SET_STATE(MC_STATE_BASIC_READY);
        mHS2_SET_HS2_FLAG_SEEKFINISH;
        if (mHS2_GET_HS2_FLAG_OTCORR)
            mHS2_CLR_HS2_FLAG_OTCORR;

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
            mHS2_CLR_DOUT_S_UP;
            mHS2_SET_DOUT_S_DOWN;
            mHS2_SET_DOUT_DOWN_HP;
        }
        else if (!mHS2_GET_DIN_START1 && mHS2_GET_DIN_START2)
        {
            mHS2_CLR_DOUT_S_DOWN;
            mHS2_SET_DOUT_S_UP;
            mHS2_SET_DOUT_DOWN_HP;
        }
        else
        {
            mHS2_CLR_DOUT_S_DOWN;
            mHS2_CLR_DOUT_S_UP;
            mHS2_CLR_DOUT_DOWN_HP;
        }
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_READY;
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
        if (SelftestComRS232())
            break;
    }
    while (1)
        ;
}

static uint8_t SelftestBoost01()
{
    return 0;
}
static uint8_t SelftestBoost23()
{
    return 0;
}
static uint8_t SelftestDout014()
{
    mHS2_SET_DOUT_ACK;
    Hs2WriteDOUTs();
    uwTimer2 = 100;
    mTIMER_SET_TMR2RUN;
    while (mTIMER_GET_TMR2RUN)
        ;
    Hs2ReadDINs();
    if (!mHS2_GET_DIN_REQ)
        return 1;
    mHS2_CLR_DOUT_ACK;
    Hs2WriteDOUTs();
    uwTimer2 = 100;
    mTIMER_SET_TMR2RUN;
    while (mTIMER_GET_TMR2RUN)
        ;
    Hs2ReadDINs();
    if (mHS2_GET_DIN_REQ)
        return 1;
    while (1)
    {
        Hs2ReadDINs();
        if (!mHS2_GET_DIN_REQ)
        {
            mHS2_SET_DOUT_F_DOWN;
            mHS2_SET_DOUT_F_UP;
            mHS2_SET_DOUT_S_DOWN;
            mHS2_SET_DOUT_S_UP;
            mHS2_SET_DOUT_DOWN_HP;
            mHS2_SET_DOUT_UT;
            mHS2_SET_DOUT_READY;
            mHS2_SET_DOUT_ACK;
        }
        else
        {
            mHS2_CLR_DOUT0_ALL;
        }
        Hs2WriteDOUTs();
        uwTimer2 = 500;
        mTIMER_SET_TMR2RUN;
        while (mTIMER_GET_TMR2RUN)
            ;
    }
}
static uint8_t SelftestDout235()
{
    return 0;
}
static uint8_t SelftestDout67Ana0()
{
    return 0;
}
static uint8_t SelftestComRS232()
{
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
    Hs2MessageHandler(HS2_MSG_SIGNAL_INIT);
    Asy232Init(ASY_BAUD_9600_8_20MHZ);
    Hs2ReadDINs();
    if (objDir.ubParm_MODE == 0x0F)
        Selftest();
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

    while (1)
    {
        ubDIN0_OLD = objDir.ubParm_DIN0;
        Hs2ReadDINs();
        Hs2ReadAIN0();

        ubSignal = Hs2GetSignal();
        McycleStateMachine(ubSignal);
        Hs2WriteDOUTs();
        ubSignal = Hs2MessageHandler(HS2_MSG_SIGNAL_NOP);
        if (ubSignal == MC_SIGNAL_RESET)
            goto WarmStart;
        McycleStateMachine(ubSignal);
        Hs2WriteDOUTs();

        Hs2GenerateBoosterSignal();
    }
}

void P0047_44_main()
{
    local_main();
}
