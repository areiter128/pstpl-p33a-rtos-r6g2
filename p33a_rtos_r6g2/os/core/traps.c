/*
 * @file    exceptions.c
 * @brief   Real time operating system low-level exception handlers
 * @author  M91406
 * @date    01/12/2022
 * @version 1.0.6
 */

#include <xc.h> // include processor files - each processor file is guarded.  
#include <stdint.h> // include standard integer types header file
#include <stdbool.h> // include standard boolean types header file

#include "inlines.h" // include exception event call inline function header file
#include "traps.h"   // include traps header file

/**********************************************************************************
 * @ingroup os-layer-exc-properties-public-variables
 * @brief   Defining support flag for primary and secondary DMA interrupt vectors 
 *********************************************************************************/
//#if ((__HAS_DMA__) || (__HAS_DMAV2__))
//  #define TRAP_DMA_SUPPORT			true  ///< Device supports DMA
//#else
//  #define TRAP_DMA_SUPPORT			false ///< Device does not support DMA
//#endif

// Private function call prototypes
static inline void DefaultCpuException(TRAP_ID_t trapId);

// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// Public Functions
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

/**************************************************************************************************
 * @ingroup os-layer-exc-functions-public
 * @brief   Configures the software-configurable traps
 * @param   accumulatorA_OverflowTrapEnable   Flag of type Boolean enabling/disabling accumulator A trap at 1.31 overflow
 * @param   accumulatorB_OverflowTrapEnable   Flag of type Boolean enabling/disabling accumulator B trap at 1.31 overflow
 * @param   accumulatorCatastrophicOverflowTrapEnable   Flag of type Boolean enabling/disabling catastrophic accumulator trap at 9.31 overflow
 * 
 * @details
 *  This routine sets the DSP-specific traps for overflow-events of accumulator A and B. 
 * 
 *************************************************************************************************/
int Exceptions_SoftTrapsInitialize(
            bool accumulatorA_OverflowTrapEnable, 
            bool accumulatorB_OverflowTrapEnable, 
            bool accumulatorCatastrophicOverflowTrapEnable)
{
    INTCON4 = 0x00000000;
    _OVATE = accumulatorA_OverflowTrapEnable; // Enable Accumulator A Overflow Trap Enable bit
    _OVBTE = accumulatorB_OverflowTrapEnable; // Enable Accumulator B Overflow Trap Enable bit
    _COVTE = accumulatorCatastrophicOverflowTrapEnable; // Enable Catastrophic Overflow Trap Enable bit
    
    return(1);
}

/**************************************************************************************************
 * @brief basic framework for trap handler routine
 * @details
 *  These routines are used if INTCON2bits.ALTIVT = 1. All trap service routines in this 
 *  file simply ensure that device continuously executes code within the trap service 
 *  routine. 
 *  Users may modify the basic framework provided here to suit to the needs of their 
 *  application. 
 *
 *************************************************************************************************/
void __attribute__((interrupt, no_auto_psv, weak)) _BusErrorTrap(void) {
    DefaultCpuException(TRAP_BUS_ERROR_TRAP_ERROR); // Call default trap handler
}
void __attribute__((interrupt, no_auto_psv, weak)) _IllegalInstructionTrap(void) {
    DefaultCpuException(TRAP_ILLEGAL_INSTUCTION_TRAP_ERROR); // Call default trap handler
}
void __attribute__((interrupt, no_auto_psv, weak)) _AddressErrorTrap(void) {
    DefaultCpuException(TRAP_ADDRESS_ERROR); // Call default trap handler
}
void __attribute__((interrupt, no_auto_psv, weak)) _StackErrorTrap(void) {
    DefaultCpuException(TRAP_STACK_ERROR); // Call default trap handler
}
void __attribute__((interrupt, no_auto_psv, weak)) _MathErrorTrap(void) {
    DefaultCpuException(TRAP_MATH_ERROR); // Call default trap handler
}
void __attribute__((interrupt, no_auto_psv, weak)) _GeneralTrap(void) {
    DefaultCpuException(TRAP_GENERAL_TRAP_ERROR); // Call default trap handler
}


// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// Private Functions
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

/**************************************************************************************************
 * @ingroup os-layer-exc-functions-private
 * @brief   Centralized trap handler routine
 * 
 * @details
 *  This routine is used as centralized trap handler for all traps. Each trap is identified 
 *  and logged by a unique trap ID and all CPU interrupt status bits and CPU interrupt vectors
 *  are captured.
 * 
 *  The captured information is then pushed to the public function @ref (ExceptionHandler).
 *  Users may override this public function to tailor the trap vector response as needed in
 *  user code.
 *
 *************************************************************************************************/
static inline void DefaultCpuException(TRAP_ID_t trapId)
{
    static CPU_EXCEPTION_t cpuEx;
    
    // Capture Trap logger values
    cpuEx.TrapId = trapId; // Capture Trap ID
    cpuEx.TrapCount++; // Capture occurrence 

    // Capture RTOS active task status
    cpuEx.TaskInfo = taskManager.TaskInfo;

    // Capture CPU interrupt status flags
    cpuEx.CpuStatus.RCON.value    = RCON;
    cpuEx.CpuStatus.INTTREG.value = INTTREG;
    cpuEx.CpuStatus.INTCON1.value = INTCON1;
    cpuEx.CpuStatus.INTCON2.value = INTCON2;
    cpuEx.CpuStatus.INTCON3.value = INTCON3;
    cpuEx.CpuStatus.INTCON4.value = INTCON4;
    cpuEx.CpuStatus.INTCON5.value = INTCON5;
    cpuEx.CpuStatus.IVTBASE.value = IVTBASE;
    cpuEx.CpuStatus.IVTCREG.value = IVTCREG;
    
    // Hand over captured exception to Exception Handler
    InvokeCpuException(cpuEx);
    
    Nop(); // Place breakpoint here to capture trap
    Nop(); // use Call Stack output window to trace trap back to source
    Nop();
    Nop();
    
    return;
}

// ________________________________
// end of file
