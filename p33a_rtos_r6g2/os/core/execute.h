/* Microchip Technology Inc. and its subsidiaries.  You may use this software 
 * and any derivatives exclusively with Microchip products. 
 * 
 * THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS".  NO WARRANTIES, WHETHER 
 * EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED 
 * WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A 
 * PARTICULAR PURPOSE, OR ITS INTERACTION WITH MICROCHIP PRODUCTS, COMBINATION 
 * WITH ANY OTHER PRODUCTS, OR USE IN ANY APPLICATION. 
 *
 * IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
 * INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND 
 * WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS 
 * BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE.  TO THE 
 * FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS 
 * IN ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF 
 * ANY, THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
 *
 * MICROCHIP PROVIDES THIS SOFTWARE CONDITIONALLY UPON YOUR ACCEPTANCE OF THESE 
 * TERMS. 
 */

/**
 * @file    execute.h
 * @author  M91406
 * @brief   RTOS execution engine header file 
 * @date    01/12/2022
 */

// This is a guard condition so that contents of this file are not included
// more than once.  
#ifndef RTOS_EXECUTION_TYPEDEF_H
#define	RTOS_EXECUTION_TYPEDEF_H

#include "os.h" // include RTOS configuration header file
#include "taskmgr.h" // include task manager type definition header file

#if (RTOS_6G2_CAPTURE_PROFILE == true)
  #if __DEBUG
    extern int ptrTaskProfileArray;
    extern int arrTaskProfile[RTOS_6G2_CAPTURE_BUF_SIZE];
    extern int arrTaskTime[RTOS_6G2_CAPTURE_BUF_SIZE];
    extern int arrCpuLoad[RTOS_6G2_CAPTURE_BUF_SIZE];
  #endif
#endif
// ================================================================================


/**
 * @addtogroup rtos-settings
 * @{
 * 
 * @details
 *  This section includes the global task execution scheduler peripheral assignments.
 *  The main task scheduler time base requires a timer interrupt to separate high-priority
 *  from low-priority task execution. The high priority task timer interrupt is configured here.
 */
    
#if (1U == RTOS_6G2_EXECUTION_TIMER)
    
    #define _OsTimerInterrupt       _T1Interrupt ///< Interrupt service routine label 
    #define _OSTIMER_IP             _T1IP        ///< Interrupt priority register
    #define _OSTIMER_IE             _T1IE        ///< Interrupt enable bit
    #define _OSTIMER_IF             _T1IF        ///< Interrupt flag bit
    #define _OSTIMER_PER            PR1          ///< Timer period register
    #define _OSTIMER_TMRCAP         TMR1         ///< Timer period counter register
    
#elif (2U == RTOS_6G2_EXECUTION_TIMER)
    
    #define _OsTimerInterrupt       _T2Interrupt ///< Interrupt service routine label 
    #define _OSTIMER_IP             _T2IP        ///< Interrupt priority register
    #define _OSTIMER_IE             _T2IE        ///< Interrupt enable bit
    #define _OSTIMER_IF             _T2IF        ///< Interrupt flag bit
    #define _OSTIMER_PER            PR2          ///< Timer period register
    #define _OSTIMER_TMRCAP         TMR2         ///< Timer period counter register

#elif (3U == RTOS_6G2_EXECUTION_TIMER)
    
    #define _OsTimerInterrupt       _T3Interrupt ///< Interrupt service routine label 
    #define _OSTIMER_IP             _T3IP        ///< Interrupt priority register
    #define _OSTIMER_IE             _T3IE        ///< Interrupt enable bit
    #define _OSTIMER_IF             _T3IF        ///< Interrupt flag bit
    #define _OSTIMER_PER            PR3          ///< Timer period register
    #define _OSTIMER_TMRCAP         TMR3         ///< Timer period counter register

#else
    #error "selected timer instance not available for RTOS task scheduling"
#endif
    
#define _OSTICK_MILLISECOND    (int)(1.0 / RTOS_6G2_EXECUTION_PERIOD)
    
/** @} */ // end of group rtos-settings ~~~~~~~~~~

/**
 * @ingroup rtos-macros
 * @brief   Global task execution scheduler conversion macros
 * 
 * @details
 *  Conversion macros are used to convert user settings defined in physical quantities into 
 *  binary (integer) numbers, which will be written to registers and variables and/or used 
 *  in calculations throughout the firmware.
 */

#define RTOS_6G2_EXEC_PER (uint32_t)(((CPU_FREQUENCY / 2.0) * RTOS_6G2_EXECUTION_PERIOD)-1) ///< Operating System Timer execution period
/**
 * @ingroup rtos-macros
 * @brief   Approximate number of CPU cycles of one iteration of the high-priority queue wait loop
 * @details
 *  The high-priority queue timeout is detected by counting the iterations of the wait loop in rtos_Execute()
 *  (the OS timer interrupt, which would increment a tick counter, is the monitored instance itself). The timeout
 *  in [sec] is converted into loop iterations using this value; it may be overridden in the project settings.
 */
#ifndef RTOS_6G2_HPQ_SPIN_CYCLES
#define RTOS_6G2_HPQ_SPIN_CYCLES  8.0
#endif

#define RTOS_6G2_HPQ_TIMEOUT (uint32_t)((RTOS_6G2_EXEC_HPQ_TIMEOUT * (float)CPU_FREQUENCY) / RTOS_6G2_HPQ_SPIN_CYCLES) ///< High-priority queue timeout threshold in iterations of the wait loop
#define RTOS_6G2_LPQ_TIMEOUT (uint32_t)(RTOS_6G2_EXEC_LPQ_TIMEOUT / RTOS_6G2_EXECUTION_PERIOD) ///< Low-priority queue timeout threshold in OS timer ticks


// Expose access to RTOS taskManager object
extern OS_TASK_MANAGER_t __attribute__((persistent, __section__(".liveval"))) taskManager;

#endif	/* RTOS_EXECUTION_TYPEDEF_H */

// ________________________________
// end of file
