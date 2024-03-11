 /*********************************************************************
 *
 * Modul    : HS2.C
 * Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
 * Inhalt   : Hauptmodul für HS2
 *
 * Datum    : 22.10.02/Hai 
 *            
 *
 *********************************************************************
*/

//#include <16F874.h>
//#fuses HS,NOWDT,PROTECT                   // Fuses o.k. ? Für Seriencode: PROTECT !
//#use delay(clock=20000000)


//#define CCS_PIC_C 1

//#ifdef  CCS_PIC_C
//#define HLTYPE_LITTLE_ENDIAN 1              // Variablen: Low-High Byte Folge
//#endif

//#include "hltype.h"


//#define THIS_IS_HS2 1
//#include "hs2.h"




//*********************************************************************
//
//  Funktion    : void InitVariables( void)
//  Parameter   : -
//  Return      : -
//
//  Initialisierung der Variablen.
//
//*********************************************************************
void Hs2InitVariables()
{
    UBYTE *ubPtr;
    UBYTE ubCnt;


    ubTimer0 = 0;                        	// TIMER Variablen Init
    ubTimer1 = 0;
    uwTimer2 = 0;
    uwTimer3 = 0;
    ubTimer1msPrescale = 0;
    ubTimerFlag = 0;

    ubDIN0_OLD = 0;                         // HS2 Variablen Init
    ubPtr = & ubParm_MODE;                  // X Bytes HOST parameter löschen
    ubCnt = HS2_MAX_OBJECTS;
    while ( ubCnt-- )
        *ubPtr++ = 0;

    mHS2_CLR_ENABLE_BOOSTER;          		// Default: aus
    ubParm_PARM_BOOST = 4 * 5;          	// Default: 4 ms * 5 kHz

    ubDIN0_OLD          = 0;
    ubParm_DOUT0        = 0;
	ubHS2Flags			= 0;
    return;
}



//*********************************************************************
//
//  Funktion    : void InitParameters( void)
//  Parameter   : -
//  Return      : -
//
//  Initialisierung der Maschinenparameter
//
//*********************************************************************
void Hs2InitParameters()
{
    switch( ubParm_MODE )
    {
        case HS2_MODE_0:						

            mHS2_SET_ENABLE_BOOSTER;          	// Hier EIN-geschaltet - default mode
            break;

        case HS2_MODE_1:						
                
            ubParm_PARM_BOOST = 3 * 5;          // Boosttime: 3 ms * 5 kHz
            mHS2_SET_ENABLE_BOOSTER;          	// Hier EIN-geschaltet - default mode
            break;
            
        case HS2_MODE_2:						

            ubParm_PARM_BOOST = 5 * 5;          // Boosttime: 5 ms * 5 kHz
            mHS2_SET_ENABLE_BOOSTER;          	// Hier EIN-geschaltet - default mode
            break;            

        case HS2_MODE_3:						

            ubParm_PARM_BOOST = 5 * 5;          // Boosttime: 5 ms * 5 kHz
            mHS2_SET_ENABLE_BOOSTER;          	// Hier EIN-geschaltet - default mode
            break;            
#ifdef P16F874
        case HS2_MODE_15:						

            Selftest( );
            break;
#endif
#ifdef P16F877
        case HS2_MODE_15:						

            Selftest( );
            break;
#endif
        default:

            mHS2_CLR_ENABLE_BOOSTER;          	// Hier AUS-geschaltet - default mode
            break;
    }

    return;
}

//*********************************************************************
//
//  Funktion    : void Hs2ReadDINs( void )
//  Parameter   : -
//  Return      : -
//
//  Digitale Eingänge lesen und im Processabbild abspeichern
//
//*********************************************************************
void Hs2ReadDINs( void )
{
    //Dil-Switch einlesen
    if( SWITCH_BIT1 )
        ( ubDilSwitch |= 0x01  );
    else
        ( ubDilSwitch &= ~0x01 );

    if( SWITCH_BIT2 )
        ( ubDilSwitch |= 0x02  );
    else
        ( ubDilSwitch &= ~0x02 );

#ifdef P16F874        

    if( SWITCH_BIT3 )
        ( ubDilSwitch |= 0x04  );
    else
        ( ubDilSwitch &= ~0x04 );

    if( SWITCH_BIT4 )
        ( ubDilSwitch |= 0x08  );
    else
        ( ubDilSwitch &= ~0x08 );
        
#endif        
#ifdef P16F877        

    if( SWITCH_BIT3 )
        ( ubDilSwitch |= 0x04  );
    else
        ( ubDilSwitch &= ~0x04 );

    if( SWITCH_BIT4 )
        ( ubDilSwitch |= 0x08  );
    else
        ( ubDilSwitch &= ~0x08 );
        
#endif        

    //DINs einlesen

    if( DIN0 )
        ( ubParm_DIN0 |= 0x01  );
    else
        ( ubParm_DIN0 &= ~0x01 );

    if( DIN1 )
        ( ubParm_DIN0 |= 0x02  );
    else
        ( ubParm_DIN0 &= ~0x02 );
        
#ifdef P16F874                

    if( DIN2 )
        ( ubParm_DIN0 |= 0x04  );
    else
        ( ubParm_DIN0 &= ~0x04 );

    if( DIN3 )
        ( ubParm_DIN0 |= 0x08  );
    else
        ( ubParm_DIN0 &= ~0x08 );

    if( DIN4 )
        ( ubParm_DIN0 |= 0x10  );
    else
        ( ubParm_DIN0 &= ~0x10 );

    if( DIN5 )
        ( ubParm_DIN0 |= 0x20  );
    else
        ( ubParm_DIN0 &= ~0x20 );
        
#endif
#ifdef P16F877                

    if( DIN2 )
        ( ubParm_DIN0 |= 0x04  );
    else
        ( ubParm_DIN0 &= ~0x04 );

    if( DIN3 )
        ( ubParm_DIN0 |= 0x08  );
    else
        ( ubParm_DIN0 &= ~0x08 );

    if( DIN4 )
        ( ubParm_DIN0 |= 0x10  );
    else
        ( ubParm_DIN0 &= ~0x10 );

    if( DIN5 )
        ( ubParm_DIN0 |= 0x20  );
    else
        ( ubParm_DIN0 &= ~0x20 );
        
#endif
        
}

//*********************************************************************
//
//  Funktion    : void Hs2ReadAIN0( void )
//  Parameter   : -
//  Return      : -
//
//  Analogeingang AIN0 lesen ( neuer Wert steht nach 4 Aufrufen
//  zur Verfügung )
//
//*********************************************************************
void Hs2ReadAIN0( void )
{
#if ! defined    P16F628
    static UWORD uwBuf[4];

    if( ! adgo )                                // Wandlung beendet ?
    {
        uwBuf[3]  = uwBuf[2];                   // FIFO buffer - the hard way
        uwBuf[2]  = uwBuf[1];                   // ohne Pointer oder Zeiger
        uwBuf[1]  = uwBuf[0];
        uwBuf[0]  = (( UWORD ) ADRESH) << 8;
        uwBuf[0] +=  ( UWORD ) ADRESL;
        adgo = 1;                               // Nächste Wandlung starten
        uwParm_RAMPOS = uwBuf[0] + uwBuf[1] + uwBuf[2] + uwBuf[3];  // Gleitender Mittelwert
    }
#endif    

}


//*********************************************************************
//
//  Funktion    : void Hs2WriteDOUTs( void )
//  Parameter   : -
//  Return      : -
//
//  Digitale Ausgange entsprechend Processabbild setzen
//
//*********************************************************************
void Hs2WriteDOUTs( void )
{
    disable_interrupts( GLOBAL);                        

    if( ubParm_DOUT0 & 0x01 )
        DOUT0 = 1;
    else
        DOUT0 = 0;

    if( ubParm_DOUT0 & 0x02 )
        DOUT1 = 1;
    else
        DOUT1 = 0;
        
#ifdef P16F874        

    if( ubParm_DOUT0 & 0x04 )
        DOUT2 = 1;
    else
        DOUT2 = 0;

    if( ubParm_DOUT0 & 0x08 )
        DOUT3 = 1;
    else
        DOUT3 = 0;
        
#endif        
#ifdef P16F877        

    if( ubParm_DOUT0 & 0x04 )
        DOUT2 = 1;
    else
        DOUT2 = 0;

    if( ubParm_DOUT0 & 0x08 )
        DOUT3 = 1;
    else
        DOUT3 = 0;
        
#endif        

    if( ubParm_DOUT0 & 0x10 )
        DOUT4 = 1;
    else
        DOUT4 = 0;

#ifdef P16F874        

    if( ubParm_DOUT0 & 0x20 )
        DOUT5 = 1;
    else
        DOUT5 = 0;

    if( ubParm_DOUT0 & 0x40 )
        DOUT6 = 1;
    else
        DOUT6 = 0;

    if( ubParm_DOUT0 & 0x80 )
        DOUT7 = 1;
    else
        DOUT7 = 0;

#endif
#ifdef P16F877        

    if( ubParm_DOUT0 & 0x20 )
        DOUT5 = 1;
    else
        DOUT5 = 0;

    if( ubParm_DOUT0 & 0x40 )
        DOUT6 = 1;
    else
        DOUT6 = 0;

    if( ubParm_DOUT0 & 0x80 )
        DOUT7 = 1;
    else
        DOUT7 = 0;

#endif

    enable_interrupts( GLOBAL);                    

}




//*********************************************************************
//
//  Funktion    : void Hs2GenerateBoosterSignal( void )
//  Parameter   : -
//  Return      : -
//
//  Bearbeitung Boostanforderungen
//
//
//*********************************************************************
void Hs2GenerateBoosterSignal( void )
{
    disable_interrupts( GLOBAL);                        

    if( ! mTIMER_GET_TMR1RUN && ubParm_BOOSTREQ )
    {
        switch( ubParm_BOOSTREQ )
        {
            case HS2_BOOST_REQ0:

                mHS2_CLR_BOOSTREQ_0;
                BOOST0 = 1;
                break;

            case HS2_BOOST_REQ1:

                mHS2_CLR_BOOSTREQ_1;
                BOOST1 = 1;
                break;
#ifdef P16F874
            case HS2_BOOST_REQ2:

                mHS2_CLR_BOOSTREQ_2;
                BOOST2 = 1;
                break;

            case HS2_BOOST_REQ3:

                mHS2_CLR_BOOSTREQ_3;
                BOOST3 = 1;
                break;
#endif
#ifdef P16F877
            case HS2_BOOST_REQ2:

                mHS2_CLR_BOOSTREQ_2;
                BOOST2 = 1;
                break;

            case HS2_BOOST_REQ3:

                mHS2_CLR_BOOSTREQ_3;
                BOOST3 = 1;
                break;
#endif
            default:
                ubParm_BOOSTREQ = 0;
                break;

        }
        ubTimer1 = ubParm_PARM_BOOST;
        mTIMER_SET_TMR1RUN;
    }

    enable_interrupts( GLOBAL);                     
}

//*********************************************************************
//
//  Funktion    : void Hs2ProcessDinDout( void )
//  Parameter   : -
//  Return      : -
//
//  Verarbeitung der Eingangssignale und setzen der Ausgänge
//
//
//*********************************************************************
void Hs2ProcessDinDout( void )
{
    if( ! mHS2_GET_DIN0_OLD  &&    mHS2_GET_DIN0 )
    {
        if( ! ubParm_BOOSTREQ && ! mTIMER_GET_TMR0RUN )
        {
            mHS2_SET_BOOSTREQ_0;
            mHS2_SET_DOUT0; 
            ubTimer0 = 50;
            mTIMER_SET_TMR0RUN;           
        }
        else
        {
            mHS2_CLR_DIN0;
        }
    }
    if(   mHS2_GET_DIN0_OLD  &&  ! mHS2_GET_DIN0 )
    {
        mHS2_CLR_DOUT0;
    }
        
    if( ! mHS2_GET_DIN1_OLD && mHS2_GET_DIN1 )
    {
        if( ! ubParm_BOOSTREQ  && ! mTIMER_GET_TMR0RUN )
        {        
            mHS2_SET_BOOSTREQ_1;
            mHS2_SET_DOUT1;
            ubTimer0 = 50;
            mTIMER_SET_TMR0RUN;                       
        }
        else
        {
            mHS2_CLR_DIN1;
        }        
        
    }
    if(   mHS2_GET_DIN1_OLD  &&  ! mHS2_GET_DIN1 )
    {
        mHS2_CLR_DOUT1;
    }
      
#ifdef P16F874              
        
    if( ! mHS2_GET_DIN2_OLD && mHS2_GET_DIN2 )
    {
        if( ! ubParm_BOOSTREQ && ! mTIMER_GET_TMR0RUN )
        {        
            mHS2_SET_BOOSTREQ_2;
            mHS2_SET_DOUT2;
            ubTimer0 = 50;
            mTIMER_SET_TMR0RUN;                       
        }
        else
        {
            mHS2_CLR_DIN2;
        }                
    }
    if(   mHS2_GET_DIN2_OLD  &&  ! mHS2_GET_DIN2 )
    {
        mHS2_CLR_DOUT2;
    }
        
    if( ! mHS2_GET_DIN3_OLD && mHS2_GET_DIN3 )
    {
        if( ! ubParm_BOOSTREQ && ! mTIMER_GET_TMR0RUN )
        {        
            mHS2_SET_BOOSTREQ_3;
            mHS2_SET_DOUT3;
            ubTimer0 = 50;
            mTIMER_SET_TMR0RUN;           
        }
        else
        {
            mHS2_CLR_DIN3;
        }                
    }
    if(   mHS2_GET_DIN3_OLD  &&  ! mHS2_GET_DIN3 )
    {
        mHS2_CLR_DOUT3;
    }
     
#endif     
                    
    return;    
}   

//------------------------------ Ende:HS2.C -------------------------------------
