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

#define ASY232_RECEIVED_4BYTE 0
#define ASY232_TIMEOUT        1
#define ASY232_OVERRUN        2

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

//------------ Variablen -------------------------------------------------

int8 ubComBuffer[ASY232_PROT_LENGTH]; // Gleichzeitig RX- und TX-Buffer
int8 ubComCtrl;                       // Bit[3..0] = Buffer Pointer
                                      // Bit 4     = RX mode
                                      // Bit 5     = TX mode
                                      // Bit 6     = ERROR Flag

//------------ Prototypen ------------------------------------------------

int8 Asy232Init(int8 ubBaudrate);
int8 Asy232ComHandler(void);

// int8 Asy232getRXstatus( void );
// int8 Asy232rxByte( int8 * ubRXbyte );
// int8 Asy232rx4Byte( int8 * ubBuffer );
// int8 Asy232txBytes( int8 * ubRXstring, int8 ublength );

//------------------- Ende: ASY232.H -------------------------------------
