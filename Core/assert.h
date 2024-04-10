/*
 * This header file is an adapter to replace the use of "assert.h" from the c-std-lib. This is
 * possible with gcc, for example. If another compiler is used, its particular behavior in this
 * respect must be investigated!
 *
 * The following holds for gcc:
 * "Directories named by -I are searched *before* the standard system include directories."
 * Therefore we can use
 *   #include <assert.h>
 * and yet this file (and not the one from the c-std-lib) is included if it is located in a
 * directory that is named by -I.
 */

#ifndef ASSERT_H_
#define ASSERT_H_

#include <stdbool.h>
#include <stdint.h>
#include "cmsis_gcc.h"

#ifdef NDEBUG
#define assert(expr) ((void)0U)
#else
#define assert(expr) ASSERT(expr)
#endif

__attribute__((always_inline)) __STATIC_INLINE void ASSERT(bool expr)
{
    if (expr)
    {
        return;
    }

    __disable_irq();
    while (true)
    {
        asm("nop");
    }
}

#endif /* ASSERT_H_ */
