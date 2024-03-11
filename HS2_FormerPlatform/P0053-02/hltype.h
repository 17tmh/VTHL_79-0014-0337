/*********************************************************************
 *
 * Modul	: HLTYPE.H
 * Autor	: Bert Brahmer, H+L hydraulic, D71277 Rutesheim
 * Inhalt	: Datentypen und Deklarationen
 *
 * Datum    : 12.02.02
 *            Skalare Datentypen
 *            Zugriff auf BYTE/WORD der naechst groesseren Skalaren
 *            .. abhaengig von Little / Big endian
 *
 * Datum    : 25.06.02/Bra
 *            Unterstützung für CCS PIC-C
 *
 *********************************************************************
*/

#ifdef CCS_PIC_C
typedef unsigned  int8 UBYTE;
typedef   signed  int8 SBYTE;
typedef unsigned int16 UWORD;
typedef   signed int16 SWORD;
typedef unsigned int32 UDWORD;
typedef   signed int32 SDWORD;
#else
typedef unsigned  char UBYTE;
typedef   signed  char SBYTE;
typedef unsigned short UWORD;
typedef   signed short SWORD;
typedef unsigned long UDWORD;
typedef   signed long SDWORD;
#endif
//
// Macros zum Zugriff auf Teile von Maschinenworten
// Konvention: BYTE0 = lsb ... BYTE1 und folgende = höherwertig
//             WORD0 = lsb ... WORD1  = höherwertig
//
// LITTLE_ENDIAN: das Byte an der niedersten Byte-Speicheradresse ist LSB
// BIG_ENDIAN:    das Byte an der niedersten Byte-Speicheradresse ist MSB
//
// Compiler/Prozessorabhaengig muss entweder HLTYPE_LITTLE_ENDIAN oder
// HLTYPE_BIG_ENDIAN #definiert werden.
//
#ifdef HLTYPE_LITTLE_ENDIAN

#define mBYTE0_OF_WORD(x)      (*((UBYTE *)(&x)+0))
#define mBYTE1_OF_WORD(x)      (*((UBYTE *)(&x)+1))

#define mBYTE0_OF_DWORD(x)     (*((UBYTE *)(&x)+0))
#define mBYTE1_OF_DWORD(x)     (*((UBYTE *)(&x)+1))
#define mBYTE2_OF_DWORD(x)     (*((UBYTE *)(&x)+2))
#define mBYTE3_OF_DWORD(x)     (*((UBYTE *)(&x)+3))

#define mWORD0_OF_DWORD(x)     (*((UWORD *)(&x)+0))
#define mWORD1_OF_DWORD(x)     (*((UWORD *)(&x)+1))

#endif

#ifdef HLTYPE_BIG_ENDIAN

#define mBYTE0_OF_WORD(x)      (*((UBYTE *)(&x)+1))
#define mBYTE1_OF_WORD(x)      (*((UBYTE *)(&x)+0))

#define mBYTE0_OF_DWORD(x)     (*((UBYTE *)(&x)+3))
#define mBYTE1_OF_DWORD(x)     (*((UBYTE *)(&x)+2))
#define mBYTE2_OF_DWORD(x)     (*((UBYTE *)(&x)+1))
#define mBYTE3_OF_DWORD(x)     (*((UBYTE *)(&x)+0))

#define mWORD0_OF_DWORD(x)     (*((UWORD *)(&x)+1))
#define mWORD1_OF_DWORD(x)     (*((UWORD *)(&x)+0))


#endif


#define mGET_BIT0(x)            (x &  0x01)
#define mGET_BIT1(x)            (x &  0x02)
#define mGET_BIT2(x)            (x &  0x04)
#define mGET_BIT3(x)            (x &  0x08)
#define mGET_BIT4(x)            (x &  0x10)
#define mGET_BIT5(x)            (x &  0x20)
#define mGET_BIT6(x)            (x &  0x40)
#define mGET_BIT7(x)            (x &  0x80)

#define mSET_BIT0(x)            (x |= 0x01)
#define mSET_BIT1(x)            (x |= 0x02)
#define mSET_BIT2(x)            (x |= 0x04)
#define mSET_BIT3(x)            (x |= 0x08)
#define mSET_BIT4(x)            (x |= 0x10)
#define mSET_BIT5(x)            (x |= 0x20)
#define mSET_BIT6(x)            (x |= 0x40)
#define mSET_BIT7(x)            (x |= 0x80)

#define mCLR_BIT0(x)            (x &= ~0x01)
#define mCLR_BIT1(x)            (x &= ~0x02)
#define mCLR_BIT2(x)            (x &= ~0x04)
#define mCLR_BIT3(x)            (x &= ~0x08)
#define mCLR_BIT4(x)            (x &= ~0x10)
#define mCLR_BIT5(x)            (x &= ~0x20)
#define mCLR_BIT6(x)            (x &= ~0x40)
#define mCLR_BIT7(x)            (x &= ~0x80)

/**************** Ende: HLTYPE.H **************************************/

