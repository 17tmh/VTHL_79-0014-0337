/*********************************************************************
 *
 * Modul	: SELFTEST.H
 * Autor	: Daniel Haiber, H+L hydraulic, D71277 Rutesheim
 * Inhalt	: Deklarationen und Definitionen für Selftest.C
 *
 * Datum    : 13.08.02/Hai
 *
 *
 *********************************************************************
 */

// ERRORCODES BOOSTER

// ERRORCODES NORMAL EA's

// ERRORCODES ANALOG

// ERRORCODES COM RS232

static void    Selftest();
static uint8_t SelftestBoost01();
static uint8_t SelftestBoost23();
static uint8_t SelftestDout014();
static uint8_t SelftestDout235();
static uint8_t SelftestDout67Ana0();
static uint8_t SelftestComRS232();

/*------------------------------ Ende: SELFTEST.H -------------------------------------*/