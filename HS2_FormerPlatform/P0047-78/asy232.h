//------------------------------------------------------------------
//
// Modul	: Asy232.H
// Autor	: Daniel Haiber, H+L hydraulic, D71277 Rutesheim
// Inhalt	: Defines und Deklarationen für Modul Asy232.C
//
// Datum    : 27.06.02/Hai (in Arbeit)
//
// Datum    : 31.07.02/Bra P0047-02
//
//------------------------------------------------------------------

//------------ Konstanten ------------------------------------------------

#define ASY_BAUD_1200_8_20MHZ  0
#define ASY_BAUD_9600_8_20MHZ  1
#define ASY_BAUD_19200_8_20MHZ 2
#define ASY_BAUD_38400_8_20MHZ 3

#define ASY232_RECEIVED_4BYTE 0 /* Wurden bis P0047-53 gar nicht benutzt !!! */
#define ASY232_TIMEOUT        1 /* Wurden bis P0047-53 gar nicht benutzt !!! */
#define ASY232_OVERRUN        2 /* Wurden bis P0047-53 gar nicht benutzt !!! */

#define mASY232_SET_INDEX_COM(x) (ubComCtrl = (ubComCtrl & 0xF0) | (0x0F & x))
#define mASY232_SET_RX_FLAG      (ubComCtrl |= 0x10)
#define mASY232_SET_TX_FLAG      (ubComCtrl |= 0x20)
#define mASY232_SET_ERR_COM_FLAG (ubComCtrl |= 0x40)
// #define mASY232_SET_RX_COMP_FLAG    ( ubComCtrl |=  0x80 )	// Beudeutung unklar, nicht
// verwendet ?!

#define mASY232_GET_INDEX_COM    (ubComCtrl & 0x0F)
#define mASY232_GET_RX_FLAG      (ubComCtrl & 0x10)
#define mASY232_GET_TX_FLAG      (ubComCtrl & 0x20)
#define mASY232_GET_ERR_COM_FLAG (ubComCtrl & 0x40)
// #define mASY232_GET_RX_COMP_FLAG    ( ubComCtrl  &  0x80 )

#define mASY232_CLR_INDEX_COM    (ubComCtrl &= ~0x0F)
#define mASY232_CLR_RX_FLAG      (ubComCtrl &= ~0x10)
#define mASY232_CLR_TX_FLAG      (ubComCtrl &= ~0x20)
#define mASY232_CLR_ERR_COM_FLAG (ubComCtrl &= ~0x40)
// #define mASY232_CLR_RX_COMP_FLAG    ( ubComCtrl &= ~0x80 )
#define mASY232_CLR_COM_CTRL (ubComCtrl = 0x00)

#define mASY232_CLR_REC_INT_FLAG(x) (x = RCREG)

#define ASY232_PROT_LENGTH 0x05 /* Fanuc PUNCH READER */

#define mASY232_AKTIVATE_RX                                                                        \
    spen = 1;                                                                                      \
    oerr = 0;                                                                                      \
    ferr = 0;                                                                                      \
    cren = 1;                                                                                      \
    txen = 0;                                                                                      \
    rcie = 0

#define mASY232_AKTIVATE_TX                                                                        \
    cren = 0;                                                                                      \
    txen = 1

#define ASY_FLAG_RECEIVE                                                                           \
    ASY_FLAGS, 0;                                                                                  \
    Receive active
#define ASY_FLAG_TRANSMIT                                                                          \
    ASY_FLAGS, 1;                                                                                  \
    Transmit active

//------------ Variablen -------------------------------------------------

uint8_t ubComBuffer[5]; // Gleichzeitig RX- und TX-Buffer   P0047-70
uint8_t ubComCtrl;      // Bit[3..0] = Buffer Pointer
                        // Bit 4     = RX mode
                        // Bit 5     = TX mode
                        // Bit 6     = ERROR Flag

//------------ Prototypen ------------------------------------------------

static uint8_t Asy232Init(uint8_t ubBaudrate);
static uint8_t Asy232ComHandler();

//------------------- Ende: ASY232.H -------------------------------------
