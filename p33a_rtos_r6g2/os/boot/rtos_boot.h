/*
 * @file    boot.c
 * @brief   Target device boot routines
 * @author  M91406
 * @date    06/18/2021
 * @version 1.0.6
 */

#ifndef OS_EXECUTION_INTERFACE_HEADER_H
#define	OS_EXECUTION_INTERFACE_HEADER_H

#include <stdint.h> // include standard integer data types
#include <stdbool.h> // include standard boolean data types

/* LIST DEFAULT SYSTEM COMPONENT INITIALIZATION MODULES */
extern uint16_t osDsp_Initialize(void); 
extern uint16_t osFosc_Initialize(void);
extern uint16_t osGpio_Initialize(void);
extern uint16_t osPmd_Initialize(void);
extern uint16_t osTimer_Initialize (void);
extern uint16_t osTimer_Enable (bool interruptEnable, uint8_t interruptPriority);

#endif /* OS_EXECUTION_INTERFACE_HEADER_H */

// __________________________
// end of file
