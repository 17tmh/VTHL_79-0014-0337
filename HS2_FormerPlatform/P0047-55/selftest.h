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

#ORG 0x1800
static void Selftest();
#ORG 0x1800
static uint8_t SelftestBoost01();
#ORG 0x1800
static uint8_t SelftestBoost23();
#ORG 0x1800
static uint8_t SelftestDout014();
#ORG 0x1800
static uint8_t SelftestDout235();
#ORG 0x1800
static uint8_t SelftestDout67Ana0();
#ORG 0x1800
static uint8_t SelftestComRS232();

/*------------------------------ Ende: SELFTEST.H -------------------------------------*/