/* 
 * @file    system_clocks.h
 * @brief   Operating system system clock settings (external clock frequency, clock tree update)
 * @author  M91406
 *
 * @date    February 7, 2026, 3:48 AM
 */

#ifndef SYSTEM_CLOCKS_H
#define	SYSTEM_CLOCKS_H

#include <xc_tdal.h>

extern volatile P33A_SYSTEM_CLOCK_t p33_SystemClock;

extern int rtos_SystemClock_SetExternalClockFrequency(uint_t frequencyHz);
extern int rtos_SystemClock_Update(void);


#endif	/* SYSTEM_CLOCKS_H */

