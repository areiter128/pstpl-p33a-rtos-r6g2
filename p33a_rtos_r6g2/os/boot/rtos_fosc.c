/*
 * @file    rtos_fosc.c
 * @brief   Target device oscillator configuration routines
 * @author  M91406
 * @date    07/08/2019
 * @version 1.0.3
 */

#include <xc_tdal.h> // include target device abstraction layer
#include "../core/system_clocks.h" // include RTOS system clock driver

/***********************************************************************************
 * @ingroup os-layer-library-fosc-public-functions
 * @brief   System oscillator initialization
 * @return  unsigned integer (0=failure, 1=success)
 * 
 * @details
 * This function initializes the internal 8 MHz RC oscillator as the main
 * oscillator and initializes the PLL to operate the CPU at maximum performance 
 * of 100 MHz instruction cycle.
 * 
 **********************************************************************************/
uint32_t osFosc_Initialize(void) 
{
    int retval=1U;
    
    retval &= p33_SystemClock_SetDefaults();
    retval &= rtos_SystemClock_Update();
    return(retval);
}

// _______________________________
// end of file

