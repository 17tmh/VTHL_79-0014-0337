//-------------------------------------------------------------------
//
// Modul    : Init.C
// Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
// Inhalt   : Routiene zur Prozessor Initialisierung
//
// Datum    : 02.07.02/Hai (in Arbeit)
//            Version für PIC16F874
//
//-------------------------------------------------------------------

//------------------------------------------------------------------
//
//  Funktion    : void HwInitPic16f877( void )
//  Parameter   : -
//  Return      : -
//
// Prozessor HW Init
//
//------------------------------------------------------------------
void HwInitPic16f877(void)
{
    output_d(0x08);
    output_b(0x00);
    setup_counters(RTCC_INTERNAL, RTCC_DIV_4);
    port_b_pullups(0);

    set_tris_a(0xFF);
    set_tris_b(0xC0);
    set_tris_c(0xFF);
    set_tris_d(0x00);
    set_tris_e(0x07);
    ADCON1 = 0x85;
    ADCON0 = 0x81;
    set_timer0(8);
    enable_interrupts(GLOBAL);
    enable_interrupts(INT_TIMER0);
}

//----------------------- Ende: INIT.C ----------------------------------------
