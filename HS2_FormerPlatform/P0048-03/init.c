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

void HwInitPic16f628()
{
    output_b(0x08);
    setup_counters(RTCC_INTERNAL, RTCC_DIV_0);
    port_b_pullups(0);

    set_tris_a(0xFF);
    set_tris_b(0xC0);

    CMCON = 0x07; // Comparatoreingänge alle DIN's

    set_timer0(73);
    enable_interrupts(GLOBAL);
    enable_interrupts(INT_TIMER0);
}

//----------------------- Ende: INIT.C ----------------------------------------
