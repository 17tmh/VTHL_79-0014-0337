//////// Standard Header file for the PIC16F874 device ////////////////
#device PIC16F874
#nolist
//////// Program memory: 4096x14  Data RAM: 192  Stack: 8
//////// I/O: 33   Analog Pins: 8
//////// Data EEPROM: 256
//////// C Scratch area: 20   ID Location: 2000
//////// Fuses: LP,XT,HS,RC,NOWDT,WDT,NOPUT,PUT,PROTECT,PROTECT_5%
//////// Fuses: PROTECT_50%,NOPROTECT,LVP,NOLVP,CPD,NOCPD,WRT,NOWRT,BROWNOUT
//////// Fuses: NOBROWNOUT
//////// 


//*******************************************************
//   declare SFR address                                *
//*******************************************************

//BANK0

#BYTE   TMR0     =  0x01
#BYTE   PCL      =  0x02
#BYTE   STATUS   =  0x03
#BYTE   FSR      =  0x04
#BYTE   PORTA    =  0x05
#BYTE   PORTB    =  0x06
#BYTE   PORTC    =  0x07
#BYTE   PORTD    =  0x08
#BYTE   PORTE    =  0x09
#BYTE   PCLATH   =  0x0A
#BYTE   INTCON   =  0x0B
#BYTE   PIR1     =  0x0C
#BYTE   PIR2     =  0x0D
#BYTE   TMR1L    =  0x0E
#BYTE   TMR1H    =  0x0F
#BYTE   T1CON    =  0x10
#BYTE   TMR2     =  0x11
#BYTE   T2CON    =  0x12
#BYTE   SSPBUF   =  0x13
#BYTE   SSPCON   =  0x14
#BYTE   CCPR1L   =  0x15
#BYTE   CCPR1H   =  0x16
#BYTE   CCP1CON  =  0x17
#BYTE   RCSTA    =  0x18
#BYTE   TXREG    =  0x19
#BYTE   RCREG    =  0x1A
#BYTE   CCPR2L   =  0x1B
#BYTE   CCPR2H   =  0x1C
#BYTE   CCP2CON  =  0x1D
#BYTE   ADRESH   =  0x1E
#BYTE   ADCON0   =  0x1F
 
//BANK1
 
#BYTE   OPTION_REG = 0x81
#BYTE   PCL        = 0x82
#BYTE   STATUS     = 0x83
#BYTE   FSR        = 0x84
#BYTE   TRISA      = 0x85
#BYTE   TRISB      = 0x86
#BYTE   TRISC      = 0x87
#BYTE   TRISD      = 0x88
#BYTE   TRISE      = 0x89
#BYTE   PCLATH     = 0x8A
#BYTE   INTCON     = 0x8B
#BYTE   PIE1       = 0x8C
#BYTE   PIE2       = 0x8D
#BYTE   PCON       = 0x8E

#BYTE   SSPCON2    = 0x91
#BYTE   PR2        = 0x92
#BYTE   SSPADD     = 0x93
#BYTE   SSPSTAT    = 0x94

#BYTE   TXSTA      = 0x98
#BYTE   SPBRG      = 0x99

#BYTE   ADRESL     = 0x9E
#BYTE   ADCON1     = 0x9F


#BIT	trisa0	  =	TRISA.0		
#BIT    trisa1	  = TRISA.1		
#BIT    trisa2	  = TRISA.2		
#BIT	trisa3	  = TRISA.3		
#BIT	trisa4    = TRISA.4		
#BIT	trisa5	  = TRISA.5		
#BIT	trisa6	  =	TRISA.6		
#BIT	trisa7	  =	TRISA.7	

#BIT    porta0    = PORTA.0	
#BIT    porta1    = PORTA.1
#BIT    porta2    = PORTA.2	
#BIT    porta3    = PORTA.3	
#BIT    porta4    = PORTA.4	
#BIT    porta5    = PORTA.5	
#BIT    porta6    = PORTA.6	
#BIT    porta7    = PORTA.7	

#BIT	trisb0	  =	TRISB.0		
#BIT    trisb1	  = TRISB.1		
#BIT    trisb2	  = TRISB.2		
#BIT	trisb3	  = TRISB.3		
#BIT	trisb4    = TRISB.4		
#BIT	trisb5	  = TRISB.5		
#BIT	trisb6	  =	TRISB.6		
#BIT	trisb7	  =	TRISB.7	

#BIT    portb0    = PORTB.0	
#BIT    portb1    = PORTB.1
#BIT    portb2    = PORTB.2	
#BIT    portb3    = PORTB.3	
#BIT    portb4    = PORTB.4	
#BIT    portb5    = PORTB.5	
#BIT    portb6    = PORTB.6	
#BIT    portb7    = PORTB.7		

#BIT	trisc0	  =	TRISC.0		
#BIT    trisc1	  = TRISC.1		
#BIT    trisc2	  = TRISC.2		
#BIT	trisc3	  = TRISC.3		
#BIT	trisc4    = TRISC.4		
#BIT	trisc5	  = TRISC.5		
#BIT	trisc6	  =	TRISC.6		
#BIT	trisc7	  =	TRISC.7		

#BIT    portc0    = PORTC.0	
#BIT    portc1    = PORTC.1
#BIT    portc2    = PORTC.2	
#BIT    portc3    = PORTC.3	
#BIT    portc4    = PORTC.4	
#BIT    portc5    = PORTC.5	
#BIT    portc6    = PORTC.6	
#BIT    portc7    = PORTC.7	

#BIT	trisd0	  =	TRISD.0		
#BIT    trisd1	  = TRISD.1		
#BIT    trisd2	  = TRISD.2		
#BIT	trisd3	  = TRISD.3		
#BIT	trisd4    = TRISD.4		
#BIT	trisd5	  = TRISD.5		
#BIT	trisd6	  =	TRISD.6		
#BIT	trisd7	  =	TRISD.7		

#BIT    portd0    = PORTD.0	
#BIT    portd1    = PORTD.1
#BIT    portd2    = PORTD.2	
#BIT    portd3    = PORTD.3	
#BIT    portd4    = PORTD.4	
#BIT    portd5    = PORTD.5	
#BIT    portd6    = PORTD.6	
#BIT    portd7    = PORTD.7	

#BIT	trise0	  =	TRISE.0		
#BIT    trise1	  = TRISE.1		
#BIT    trise2	  = TRISE.2		
#BIT	trise3	  = TRISE.3		
#BIT	trise4    = TRISE.4		
#BIT	trise5	  = TRISE.5		
#BIT	trise6	  =	TRISE.6		
#BIT	trise7	  =	TRISE.7	

#BIT    porte0    = PORTE.0	
#BIT    porte1    = PORTE.1
#BIT    porte2    = PORTE.2	
#BIT    porte3    = PORTE.3	
#BIT    porte4    = PORTE.4	
#BIT    porte5    = PORTE.5	
#BIT    porte6    = PORTE.6	
#BIT    porte7    = PORTE.7	

#BIT    spen      = RCSTA.7
#BIT    oerr      = RCSTA.1
#BIT    ferr      = RCSTA.2
#BIT    cren      = RCSTA.4

#BIT    rcie      = PIE1.5
#BIT	rcif      = PIR1.5	
#BIT    trmt      = TXSTA.1  
#BIT    txen      = TXSTA.5  
#BIT    adgo      = ADCON0.2
#BIT    addone    = ADCON0.0
#BIT    bank      = STATUS.5

#define BANK0   bank = 0  
#define BANK1   bank = 1  



////////////////////////////////////////////////////////////////// I/O
// Discrete I/O Functions: SET_TRIS_x(), OUTPUT_x(), INPUT_x(),
//                         PORT_B_PULLUPS(), INPUT(),
//                         OUTPUT_LOW(), OUTPUT_HIGH(),
//                         OUTPUT_FLOAT(), OUTPUT_BIT()
// Constants used to identify pins in the above are:

#define PIN_A0  40
#define PIN_A1  41
#define PIN_A2  42
#define PIN_A3  43
#define PIN_A4  44
#define PIN_A5  45

#define PIN_B0  48
#define PIN_B1  49
#define PIN_B2  50
#define PIN_B3  51
#define PIN_B4  52
#define PIN_B5  53
#define PIN_B6  54
#define PIN_B7  55

#define PIN_C0  56
#define PIN_C1  57
#define PIN_C2  58
#define PIN_C3  59
#define PIN_C4  60
#define PIN_C5  61
#define PIN_C6  62
#define PIN_C7  63

#define PIN_D0  64
#define PIN_D1  65
#define PIN_D2  66
#define PIN_D3  67
#define PIN_D4  68
#define PIN_D5  69
#define PIN_D6  70
#define PIN_D7  71

#define PIN_E0  72
#define PIN_E1  73
#define PIN_E2  74

////////////////////////////////////////////////////////////////// Useful defines
#define FALSE 0
#define TRUE 1

#define BYTE int
#define BOOLEAN short int

#define getc getch
#define fgetc getch
#define getchar getch
#define putc putchar
#define fputc putchar
#define fgets gets
#define fputs puts

////////////////////////////////////////////////////////////////// Control
// Control Functions:  RESET_CPU(), SLEEP(), RESTART_CAUSE()
// Constants returned from RESTART_CAUSE() are:
#define WDT_FROM_SLEEP  0     
#define WDT_TIMEOUT     8     
#define MCLR_FROM_SLEEP 16    
#define NORMAL_POWER_UP 24    


////////////////////////////////////////////////////////////////// Timer 0
// Timer 0 (AKA RTCC)Functions: SETUP_COUNTERS() or SETUP_TIMER0(),
//                              SET_TIMER0() or SET_RTCC(),
//                              GET_TIMER0() or GET_RTCC()
// Constants used for SETUP_TIMER0() are:
#define RTCC_INTERNAL   0
#define RTCC_EXT_L_TO_H 32
#define RTCC_EXT_H_TO_L 48

#define RTCC_DIV_2      0
#define RTCC_DIV_4      1
#define RTCC_DIV_8      2
#define RTCC_DIV_16     3
#define RTCC_DIV_32     4
#define RTCC_DIV_64     5
#define RTCC_DIV_128    6
#define RTCC_DIV_256    7


#define RTCC_8_BIT      0     

// Constants used for SETUP_COUNTERS() are the above
// constants for the 1st param and the following for
// the 2nd param:

////////////////////////////////////////////////////////////////// WDT
// Watch Dog Timer Functions: SETUP_WDT() or SETUP_COUNTERS() (see above)
//                            RESTART_WDT()
//
#define WDT_18MS        8   
#define WDT_36MS        9   
#define WDT_72MS       10   
#define WDT_144MS      11   
#define WDT_288MS      12   
#define WDT_576MS      13   
#define WDT_1152MS     14   
#define WDT_2304MS     15   

////////////////////////////////////////////////////////////////// Timer 1
// Timer 1 Functions: SETUP_ubTimer1, GET_TIMER1, SET_TIMER1
// Constants used for SETUP_ubTimer1() are:
//      (or (via |) together constants from each group)
#define T1_DISABLED         0
#define T1_INTERNAL         0x85
#define T1_EXTERNAL         0x87
#define T1_EXTERNAL_SYNC    0x83

#define T1_CLK_OUT          8

#define T1_DIV_BY_1         0
#define T1_DIV_BY_2         0x10
#define T1_DIV_BY_4         0x20
#define T1_DIV_BY_8         0x30

////////////////////////////////////////////////////////////////// Timer 2
// Timer 2 Functions: SETUP_ubTimer2, GET_TIMER2, SET_TIMER2
// Constants used for SETUP_ubTimer2() are:
#define T2_DISABLED         0
#define T2_DIV_BY_1         4
#define T2_DIV_BY_4         5
#define T2_DIV_BY_16        6

////////////////////////////////////////////////////////////////// CCP
// CCP Functions: SETUP_CCPx, SET_PWMx_DUTY
// CCP Variables: CCP_x, CCP_x_LOW, CCP_x_HIGH
// Constants used for SETUP_CCPx() are:
#define CCP_OFF                         0
#define CCP_CAPTURE_FE                  4
#define CCP_CAPTURE_RE                  5
#define CCP_CAPTURE_DIV_4               6
#define CCP_CAPTURE_DIV_16              7
#define CCP_COMPARE_SET_ON_MATCH        8
#define CCP_COMPARE_CLR_ON_MATCH        9
#define CCP_COMPARE_INT                 0xA
#define CCP_COMPARE_RESET_TIMER         0xB
#define CCP_PWM                         0xC
#define CCP_PWM_PLUS_1                  0x1c
#define CCP_PWM_PLUS_2                  0x2c
#define CCP_PWM_PLUS_3                  0x3c
long CCP_1;
#byte   CCP_1    =                      0x15        
#byte   CCP_1_LOW=                      0x15        
#byte   CCP_1_HIGH=                     0x16        
long CCP_2;
#byte   CCP_2    =                      0x1B        
#byte   CCP_2_LOW=                      0x1B        
#byte   CCP_2_HIGH=                     0x1C        

////////////////////////////////////////////////////////////////// PSP
// PSP Functions: SETUP_PSP, PSP_INPUT_FULL(), PSP_OUTPUT_FULL(),
//                PSP_OVERFLOW(), INPUT_D(), OUTPUT_D()
// PSP Variables: PSP_DATA
// Constants used in SETUP_PSP() are:
#define PSP_ENABLED                     0x10
#define PSP_DISABLED                    0

#byte   PSP_DATA=                       8

////////////////////////////////////////////////////////////////// SPI
// SPI Functions: SETUP_SPI, SPI_WRITE, SPI_READ, SPI_DATA_IN
// Constants used in SETUP_SSP() are:
#define SPI_MASTER       0x20
#define SPI_SLAVE        0x24
#define SPI_L_TO_H       0
#define SPI_H_TO_L       0x10
#define SPI_CLK_DIV_4    0
#define SPI_CLK_DIV_16   1
#define SPI_CLK_DIV_64   2
#define SPI_CLK_T2       3
#define SPI_SS_DISABLED  1

#define SPI_SAMPLE_AT_END 0x8000
#define SPI_XMIT_L_TO_H  0x4000

////////////////////////////////////////////////////////////////// ADC
// ADC Functions: SETUP_ADC(), SETUP_ADC_PORTS() (aka SETUP_PORT_A),
//                SET_ADC_CHANNEL(), READ_ADC()
// Constants used in SETUP_ADC_PORTS() are:
#define NO_ANALOGS             0x86         // None
#define ALL_ANALOG             0x80         // RA0 RA1 RA2 RA3 RA5 RE0 RE1 RE2 Ref=Vdd
#define ANALOG_RA3_REF         0x81         // RA0 RA1 RA2 RA5 RE0 RE1 RE2 Ref=RA3
#define A_ANALOG               0x82         // RA0 RA1 RA2 RA3 RA5 Ref=Vdd
#define A_ANALOG_RA3_REF       0x83         // RA0 RA1 RA2 RA5 Ref=RA3
#define RA0_RA1_RA3_ANALOG     0x84         // RA0 RA1 RA3 Ref=Vdd
#define RA0_RA1_ANALOG_RA3_REF 0x85         // RA0 RA1 Ref=RA3

#define ANALOG_RA3_RA2_REF              0x88   // RA0 RA1 RA5 RE0 RE1 RE2 Ref=RA2,RA3
#define ANALOG_NOT_RE1_RE2              0x89   // RA0 RA1 RA2 RA3 RA5 RE0 Ref=Vdd
#define ANALOG_NOT_RE1_RE2_REF_RA3      0x8A   // RA0 RA1 RA2 RA5 RE0 Ref=RA3
#define ANALOG_NOT_RE1_RE2_REF_RA3_RA2  0x8B   // RA0 RA1 RA5 RE0 Ref=RA2,RA3
#define A_ANALOG_RA3_RA2_REF            0x8C   // RA0 RA1 RA5 Ref=RA2,RA3
#define RA0_RA1_ANALOG_RA3_RA2_REF      0x8D   // RA0 RA1 Ref=RA2,RA3
#define RA0_ANALOG                      0x8E   // RA0
#define RA0_ANALOG_RA3_RA2_REF          0x8F   // RA0 Ref=RA2,RA3
// Constants used for SETUP_ADC() are:
#define ADC_OFF                0
#define ADC_CLOCK_DIV_2        1
#define ADC_CLOCK_DIV_8     0x41
#define ADC_CLOCK_DIV_32    0x81
#define ADC_CLOCK_INTERNAL  0xc1

////////////////////////////////////////////////////////////////// INT
// Interrupt Functions: ENABLE_INTERRUPTS(), DISABLE_INTERRUPTS(),
//                      EXT_INT_EDGE()
//
// Constants used in EXT_INT_EDGE() are:
#define L_TO_H              0x40
#define H_TO_L                 0
// Constants used in ENABLE/DISABLE_INTERRUPTS() are:
#define GLOBAL                    0x0BC0
#define INT_RTCC                  0x0B20
#define INT_RB                    0x0B08
#define INT_EXT                   0x0B10
#define INT_AD                    0x8C40
#define INT_TBE                   0x8C10
#define INT_RDA                   0x8C20
#define INT_TIMER1                0x8C01
#define INT_TIMER2                0x8C02
#define INT_CCP1                  0x8C04
#define INT_CCP2                  0x8D01
#define INT_SSP                   0x8C08
#define INT_PSP                   0x8C80
#define INT_BUSCOL                0x8D08
#define INT_EEPROM                0x8D10
#define INT_TIMER0                0x0B20

#list
