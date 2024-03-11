//--------------------------------------------------------------------------------
// Modul    : HS2FANUC.H
// Autor    : Bert Brahmer, H+L hydraulic, D71277 Rutesheim
// Inhalt   : Hauptmodul für HS2
//

// Datum    : 26.10.03/Bra P0047-70 Fanuc PUNCH READER
//            Hs2MessageHandler() aus HS2.C extrahiert
//
//--------------------------------------------------------------------------------

#define HS2_MSG_SIGNAL_NOP  0 /* Normal operation */
#define HS2_MSG_SIGNAL_INIT 1 /* Init and start RX */

#define HS2_MSG_INIT      0 // P0047-70
#define HS2_MSG_WAIT_REQ  1 // P0047-70
#define HS2_MSG_WAIT_DATA 2 // P0047-70
#define HS2_MSG_WAIT_CHK  3 // P0047-70
#define HS2_MSG_ACCEPT    4 // P0047-70
#define HS2_MSG_CONFIRM   5 // P0047-70
#define HS2_MSG_REJECT    6 // P0047-70

#define HS2_TELE_POS1  (0 * 4096)  /* POS1 */
#define HS2_TELE_POS2  (1 * 4096)  /* POS2 */
#define HS2_TELE_POS3  (2 * 4096)  /* POS3: future HRE */
#define HS2_TELE_POS4  (3 * 4096)  /* POS4: future HRE  */
#define HS2_TELE_POS5  (4 * 4096)  /* POS5 */
#define HS2_TELE_POS6  (5 * 4096)  /* POS6 */
#define HS2_TELE_TIME2 (6 * 4096)  /* TIME2 */
#define HS2_TELE_SPD1  (7 * 4096)  /* SPEED1: future HRE */
#define HS2_TELE_SPD2  (8 * 4096)  /* SPEED2: future HRE */
#define HS2_TELE_SPD3  (9 * 4096)  /* SPEED3: future HRE */
#define HS2_TELE_SPD4  (10 * 4096) /* SPEED4: future HRE */
#define HS2_TELE_SPD5  (11 * 4096) /* SPEED5: future HRE */
#define HS2_TELE_SPD6  (12 * 4096) /* SPEED6: future HRE */
#define HS2_TELE_AUX1  (13 * 4096) /* reserve */
#define HS2_TELE_AUX2  (14 * 4096) /* reserve */
#define HS2_TELE_CMD   (15 * 4096) /* Kommando */

#define HS2_CMD_NOP       0 /* Mit: HS2_TELE_CMD */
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

uint8_t ubHS2MsgHandlerState;
uint8_t ubMsgCounter;

static uint8_t Hs2MessageHandler(uint8_t ubSignal);

//------------------------------ Ende:HS2FANUC.C -------------------------------------
