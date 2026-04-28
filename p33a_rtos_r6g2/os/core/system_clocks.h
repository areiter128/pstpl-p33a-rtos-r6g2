/* 
 * File:   system_clocks.h
 * Author: M91406
 *
 * Created on February 7, 2026, 3:48 AM
 */

#ifndef SYSTEM_CLOCKS_H
#define	SYSTEM_CLOCKS_H

#include <xc_tdal.h>

extern volatile P33A_SYSTEM_CLOCK_t p33_SystemClock;

extern int rtos_SystemClock_SetExternalClockFrequency(uint_t frequencyHz);
extern int rtos_SystemClock_Update(void);


#endif	/* SYSTEM_CLOCKS_H */

