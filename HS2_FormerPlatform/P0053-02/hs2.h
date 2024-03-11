/*********************************************************************
 *
 * Modul	: HS2.H
 * Autor	: Bert Brahmer, H+L hydraulic, D71277 Rutesheim
 * Inhalt	: Hauptmodul für HS2
 *
 * Datum    : 26.02.02/Bra (in Arbeit)
 *            Programmgerüst.
 *
 *********************************************************************
*/



	// Es folgen die globalen Variablen

UBYTE   ubParm_MODE;         // 01: Dil Switch
UBYTE   ubParm_DIN0;         // 02: Digitale Eingänge
UBYTE   ubParm_DOUT0;        // 03: Digitale Ausgänge (nur Rücklesen)
UBYTE   ubParm_BOOSTREQ;     // 04: BOOST Output
UBYTE   ubParm_PARM_BOOST;   // 05: Boost Time in ms
UWORD   uwParm_RAMPOS;       // 06: Ana0
UBYTE	ubDIN0_OLD;	         // 08: Vorgänger für Flankenerkennung
UBYTE   ubHS2Flags;

UBYTE   ubDilSwitch;

#define mHS2_GET_HS2_FULL   	( ubHS2Flags  &  0x01 )
#define mHS2_SET_HS2_FULL   	( ubHS2Flags |=  0x01 )
#define mHS2_CLR_HS2_FULL   	( ubHS2Flags &= ~0x01 )


#define HS2_BOOST_REQ0         0x01     // 22.07.02/Bra
#define HS2_BOOST_REQ1         0x02     // 22.07.02/Bra
#define HS2_BOOST_REQ2         0x04     // 22.07.02/Bra
#define HS2_BOOST_REQ3         0x08     // 22.07.02/Bra

#define HS2_MAX_OBJECTS        0x08


#define HS2_CMD_GETDA_FWREV_MIN	0
#define HS2_CMD_GETDA_FWREV_MAJ	1


#define HS2_MODE_0          0x00
#define HS2_MODE_1          0x01
#define HS2_MODE_2          0x02
#define HS2_MODE_3          0x03
#define HS2_MODE_14         0x0E
#define HS2_MODE_15         0x0F

#define mHS2_GET_DIN0   	(ubParm_DIN0  &  0x01)
#define mHS2_SET_DIN0   	(ubParm_DIN0 |=  0x01)
#define mHS2_CLR_DIN0   	(ubParm_DIN0 &= ~0x01)
#define mHS2_GET_DIN1   	(ubParm_DIN0  &  0x02)
#define mHS2_SET_DIN1   	(ubParm_DIN0 |=  0x02)
#define mHS2_CLR_DIN1   	(ubParm_DIN0 &= ~0x02)
#define mHS2_GET_DIN2   	(ubParm_DIN0  &  0x04)
#define mHS2_SET_DIN2   	(ubParm_DIN0 |=  0x04)
#define mHS2_CLR_DIN2   	(ubParm_DIN0 &= ~0x04)
#define mHS2_GET_DIN3   	(ubParm_DIN0  &  0x08)
#define mHS2_SET_DIN3   	(ubParm_DIN0 |=  0x08)
#define mHS2_CLR_DIN3   	(ubParm_DIN0 &= ~0x08)
#define mHS2_GET_DIN4   	(ubParm_DIN0  &  0x10)
#define mHS2_SET_DIN4   	(ubParm_DIN0 |=  0x10)
#define mHS2_CLR_DIN4   	(ubParm_DIN0 &= ~0x10)
#define mHS2_GET_DIN5   	(ubParm_DIN0  &  0x20)
#define mHS2_SET_DIN5   	(ubParm_DIN0 |=  0x20)
#define mHS2_CLR_DIN5   	(ubParm_DIN0 &= ~0x20)

#define mHS2_GET_DIN0_OLD   (ubDIN0_OLD  &  0x01)
#define mHS2_SET_DIN0_OLD   (ubDIN0_OLD |=  0x01)
#define mHS2_CLR_DIN0_OLD   (ubDIN0_OLD &= ~0x01)
#define mHS2_GET_DIN1_OLD   (ubDIN0_OLD  &  0x02)
#define mHS2_SET_DIN1_OLD   (ubDIN0_OLD |=  0x02)
#define mHS2_CLR_DIN1_OLD   (ubDIN0_OLD &= ~0x02)
#define mHS2_GET_DIN2_OLD   (ubDIN0_OLD  &  0x04)
#define mHS2_SET_DIN2_OLD   (ubDIN0_OLD |=  0x04)
#define mHS2_CLR_DIN2_OLD   (ubDIN0_OLD &= ~0x04)
#define mHS2_GET_DIN3_OLD   (ubDIN0_OLD  &  0x08)
#define mHS2_SET_DIN3_OLD   (ubDIN0_OLD |=  0x08)
#define mHS2_CLR_DIN3_OLD   (ubDIN0_OLD &= ~0x08)
#define mHS2_GET_DIN4_OLD   (ubDIN0_OLD  &  0x10)
#define mHS2_SET_DIN4_OLD   (ubDIN0_OLD |=  0x10)
#define mHS2_CLR_DIN4_OLD   (ubDIN0_OLD &= ~0x10)
#define mHS2_GET_DIN5_OLD   (ubDIN0_OLD  &  0x20)
#define mHS2_SET_DIN5_OLD   (ubDIN0_OLD |=  0x20)
#define mHS2_CLR_DIN5_OLD   (ubDIN0_OLD &= ~0x20)

#define mHS2_GET_DOUT0   	(ubParm_DOUT0  &  0x01)
#define mHS2_SET_DOUT0   	(ubParm_DOUT0 |=  0x01)
#define mHS2_CLR_DOUT0   	(ubParm_DOUT0 &= ~0x01)
#define mHS2_GET_DOUT1   	(ubParm_DOUT0  &  0x02)
#define mHS2_SET_DOUT1   	(ubParm_DOUT0 |=  0x02)
#define mHS2_CLR_DOUT1   	(ubParm_DOUT0 &= ~0x02)
#define mHS2_GET_DOUT2   	(ubParm_DOUT0  &  0x04)
#define mHS2_SET_DOUT2   	(ubParm_DOUT0 |=  0x04)
#define mHS2_CLR_DOUT2   	(ubParm_DOUT0 &= ~0x04)
#define mHS2_GET_DOUT3   	(ubParm_DOUT0  &  0x08)
#define mHS2_SET_DOUT3   	(ubParm_DOUT0 |=  0x08)
#define mHS2_CLR_DOUT3   	(ubParm_DOUT0 &= ~0x08)
#define mHS2_GET_DOUT4	    (ubParm_DOUT0  &  0x10)
#define mHS2_SET_DOUT4	    (ubParm_DOUT0 |=  0x10)
#define mHS2_CLR_DOUT4	    (ubParm_DOUT0 &= ~0x10)
#define mHS2_GET_DOUT5		(ubParm_DOUT0  &  0x20)
#define mHS2_SET_DOUT5		(ubParm_DOUT0 |=  0x20)
#define mHS2_CLR_DOUT5		(ubParm_DOUT0 &= ~0x20)
#define mHS2_GET_DOUT6		(ubParm_DOUT0  &  0x40)
#define mHS2_SET_DOUT6		(ubParm_DOUT0 |=  0x40)
#define mHS2_CLR_DOUT6		(ubParm_DOUT0 &= ~0x40)
#define mHS2_GET_DOUT7	    (ubParm_DOUT0  &  0x80)
#define mHS2_SET_DOUT7	    (ubParm_DOUT0 |=  0x80)
#define mHS2_CLR_DOUT7	    (ubParm_DOUT0 &= ~0x80)
#define mHS2_CLR_DOUT0_ALL	(ubParm_DOUT0  =  0x00)
#define mHS2_CLR_DOUT0_VALVES	 	mHS2_CLR_DOUT0; \
									mHS2_CLR_DOUT1; \
									mHS2_CLR_DOUT2; \
									mHS2_CLR_DOUT3; \
									mHS2_CLR_DOUT4; \


#define mHS2_SET_ENABLE_BOOSTER ( ENBOOST = 0 )
#define mHS2_CLR_ENABLE_BOOSTER ( ENBOOST = 1 )

#define mHS2_GET_BOOSTREQ_0     (ubParm_BOOSTREQ &   0x01)
#define mHS2_SET_BOOSTREQ_0     (ubParm_BOOSTREQ |=  0x01)
#define mHS2_CLR_BOOSTREQ_0     (ubParm_BOOSTREQ &= ~0x01)

#define mHS2_GET_BOOSTREQ_1     (ubParm_BOOSTREQ &   0x02)
#define mHS2_SET_BOOSTREQ_1     (ubParm_BOOSTREQ |=  0x02)
#define mHS2_CLR_BOOSTREQ_1     (ubParm_BOOSTREQ &= ~0x02)

#define mHS2_GET_BOOSTREQ_2     (ubParm_BOOSTREQ &   0x04)
#define mHS2_SET_BOOSTREQ_2     (ubParm_BOOSTREQ |=  0x04)
#define mHS2_CLR_BOOSTREQ_2     (ubParm_BOOSTREQ &= ~0x04)

#define mHS2_GET_BOOSTREQ_3     (ubParm_BOOSTREQ &   0x08)
#define mHS2_SET_BOOSTREQ_3     (ubParm_BOOSTREQ |=  0x08)
#define mHS2_CLR_BOOSTREQ_3     (ubParm_BOOSTREQ &= ~0x08)


//Port defines

#ifdef P16F874

#ifdef full

    #define DIN0                porte0
    #define DIN1                porte1
    #define DIN2                porte2

#else

    #define DIN0                porte0   //porta0 für fehlerhafte Platine
    #define DIN1                porte1   //porta1
    #define DIN2                porte2   //porta2

#endif

    #define DIN3                porta4
    #define DIN4                porta5
    #define DIN5                portc0

    #define DOUT0               portd5
    #define DOUT1               portd4
    #define DOUT2               portd7
    #define DOUT3               portd6
    #define DOUT4               portb4
    #define DOUT5               portb5
    #define DOUT6               portd0
    #define DOUT7               portd1

    #define ENBOOST             portd3
    #define BOOST0              portb2
    #define BOOST1              portb3
    #define BOOST2              portb1
    #define BOOST3              portb0

    #define SWITCH_BIT1         portc5
    #define SWITCH_BIT2         portc4
    #define SWITCH_BIT3         portc3
    #define SWITCH_BIT4         portc2
#endif

#ifdef P16F877

#ifdef full

    #define DIN0                porte0
    #define DIN1                porte1
    #define DIN2                porte2

#else

    #define DIN0                porte0  //porta0 bei fehlerhafter Platine
    #define DIN1                porte1  //porta1
    #define DIN2                porte2  //porta2

#endif

    #define DIN3                porta4
    #define DIN4                porta5
    #define DIN5                portc0

    #define DOUT0               portd5
    #define DOUT1               portd4
    #define DOUT2               portd7
    #define DOUT3               portd6
    #define DOUT4               portb4
    #define DOUT5               portb5
    #define DOUT6               portd0
    #define DOUT7               portd1

    #define ENBOOST             portd3
    #define BOOST0              portb2
    #define BOOST1              portb3
    #define BOOST2              portb1
    #define BOOST3              portb0

    #define SWITCH_BIT1         portc5
    #define SWITCH_BIT2         portc4
    #define SWITCH_BIT3         portc3
    #define SWITCH_BIT4         portc2
#endif

#ifdef P16F628
    #define DIN0                porta1
    #define DIN1                porta2

    #define DOUT0               portb5
    #define DOUT1               portb4
    #define DOUT4               portb2

    #define ENBOOST             portb3
    #define BOOST0              portb0
    #define BOOST1              portb1

    #define SWITCH_BIT1         porta3
    #define SWITCH_BIT2         porta4
#endif


void Hs2InitVariables( void);
void Hs2InitParameter( void);
void Hs2GenerateBoosterSignal( void );
void Hs2ReadDINs( void );
void Hs2ReadAIN0( void );
void Hs2WriteDOUTs( void );
void Hs2ProcessDinDout( void);

