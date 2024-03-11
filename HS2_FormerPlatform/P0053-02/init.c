/*********************************************************************
 *
 * Modul    : Init.C
 * Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
 * Inhalt   : Routiene zur Prozessor Initialisierung
 *
 * Datum    : 22.10.02/Hai 
 *            Version für PIC16F874
 *
 *********************************************************************
*/
#ifdef P16F628

void HwInitPic16f628( void )
{
    output_b( 0x08 );
    setup_counters( RTCC_INTERNAL, RTCC_DIV_4 );
    port_b_pullups( 0 );

    set_tris_a( 0xFF );
    set_tris_b( 0xC0 );

    CMCON = 0x07;    // Comparatoreingänge alle DIN's

    set_timer0( 8 );
    enable_interrupts( GLOBAL );
    enable_interrupts( INT_TIMER0 );
}

#endif

#ifdef P16F874

void HwInitPic16f874( void )
{
    output_d( 0x08 );
    output_b( 0x00 );
    setup_counters( RTCC_INTERNAL, RTCC_DIV_4 );
    port_b_pullups( 0 );

    set_tris_a( 0xFF );
    set_tris_b( 0xC0 );
    set_tris_c( 0xFF );
    set_tris_d( 0x00 );
    set_tris_e( 0x07 );
#ifdef full    
    ADCON1 = 0x85;    // mit AD/Wandler
    ADCON0 = 0x81;    // Hier keine Verwendung   
#else
    ADCON1 = 0x06;    // Eingänge alle DIN's    
#endif
    set_timer0( 8 );
    enable_interrupts( GLOBAL );
    enable_interrupts( INT_TIMER0 );
}

#endif

#ifdef P16F877

void HwInitPic16f874( void )
{
    output_d( 0x08 );
    output_b( 0x00 );
    setup_counters( RTCC_INTERNAL, RTCC_DIV_4 );
    port_b_pullups( 0 );

    set_tris_a( 0xFF );
    set_tris_b( 0xC0 );
    set_tris_c( 0xFF );
    set_tris_d( 0x00 );
    set_tris_e( 0x07 );
#ifdef full    
    ADCON1 = 0x85;    // mit AD/Wandler
    ADCON0 = 0x81;    // Hier keine Verwendung   
#else
    ADCON1 = 0x06;    // Eingänge alle DIN's    
#endif
    set_timer0( 8 );
    enable_interrupts( GLOBAL );
    enable_interrupts( INT_TIMER0 );
}

#endif

//----------------------- Ende: INIT.C ----------------------------------------
