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
 * @file    apptask.h
 * @author  M91406
 * @brief   Header file providing type declarations of a user task object
 * @date    01/12/2022
 * @details
 *   Revision history: 
 *    1.0     initial release
 */

// This is a guard condition so that contents of this file are not included
// more than once.  
#ifndef RTOS_APPTASK_TYPEDEF_H
#define	RTOS_APPTASK_TYPEDEF_H

#include <xc_tdal.h> // include target device abstraction layer

/***********************************************************************************
 * @ingroup os-layer-core-exe-properties-public-data-types-objects
 * @brief   Application task classification enumeration of execution priorities.
 * @details
 *  The real time operating system supports two preemptive execution priority
 *  levels. This enumeration defines priority levels on which each application
 *  task should be executed.
 *
 ***********************************************************************************/
enum APPTASK_CLASS_e {
    
    TASK_PRIORITY_NONE = 0x0000U,  ///<  Task execution priority is level #0 (no priority assignment)
    TASK_PRIORITY_LOW  = 0x0001U,  ///<  Task execution priority is level #1 (low priority)
	TASK_PRIORITY_HIGH = 0x0002U   ///<  Task execution priority is level #2 (high priority)
       
};  ///< Application task classifications enumeration
typedef enum APPTASK_CLASS_e APPTASK_CLASS_t;  ///< Application task classifications enumeration data type

/***********************************************************************************
 * @ingroup	os-layer-core-exe-properties-public-data-types-objects
 * @extends	APPLICATION_TASK_s
 * @brief	Application task execution status
 *
 * @details
 *  The application task execution status is a common status word of 
 *  which the low-word is covering status bits, which are set and 
 *  cleared automatically by the RTOS. 
 *
 *  The high-word provides control bits allowing user code to influence
 *  the execution of the application task, such as temporarily enable/disable 
 *  the execution without disrupting the overall task scheduling.
 *
 **********************************************************************************/
struct APPTASK_STATUS_s {
    
	bool Busy          : 1; ///< Bit 0:  Status bit indicating the task is busy
	unsigned           : 1; ///< Bit 1:  (reserved)
	unsigned           : 1; ///< Bit 2:  (reserved)
	unsigned           : 1; ///< Bit 3:  (reserved)
	unsigned           : 1; ///< Bit 4:  (reserved)
	unsigned           : 1; ///< Bit 5:  (reserved)
	unsigned           : 1; ///< Bit 6:  (reserved)
	unsigned           : 1; ///< Bit 7:  (reserved)

	unsigned           : 1; ///< Bit 8:  (reserved)
	unsigned           : 1; ///< Bit 9:  (reserved)
	unsigned           : 1; ///< Bit 10: (reserved)
	unsigned           : 1; ///< Bit 11: (reserved)
	unsigned           : 1; ///< Bit 12: (reserved)
	unsigned           : 1; ///< Bit 13: (reserved)
	unsigned           : 1; ///< Bit 14: (reserved)
	bool Enabled       : 1; ///< Bit 15: Control bit enabling the execution of the task execute function

    #if (WORD_SIZE > 16U)   ///< Fill upper double word on 32-bit devices
    unsigned : 16;          ///< Bits <31:16>: (reserved)
    #endif
    
}; ///<  Application task status bit-field
typedef struct APPTASK_STATUS_s APPTASK_STATUS_t; ///<  Application task status bit-field data type

/***********************************************************************************
 * @ingroup os-layer-core-exe-properties-public-data-types-objects
 * @extends APPLICATION_TASK_s
 * @brief 	Task API Access Function Pointer List
 * @details
 *  Each application task must provide a main function (EXECUTE) to be periodically 
 *  called by the task scheduler. In addition, the task scheduler offers function
 *  pointers to the following, optional functions, which will be called at specific
 *  points in time during the firmware execution:
 * 
 *   - Initialize:
 * 
 *     Initialize functions are called in one consecutive sequence when the 
 *     RTOS has completed its boot sequence and before it drops in periodic
 *     task execution. It is recommended to create a dedicated initialization
 *     functions to each application task in which its peripheral resources 
 *     and data objects will be initialized.
 * 
 *   - Start:
 * 
 *     Start functions are called in one consecutive sequence right after 
 *     the initialization functions have successfully  been executed. The
 *     separation of initialization and start of application tasks allows
 *     to solve dependencies between tasks, when task must be started in 
 *     a specific order. The execution order is determined by their order 
 *     of appearance in the common task queue.
 * 
 *   - Stop: 
 * 
 *     By registering a Stop function, other tasks gain access to call 
 *     this function through the task scheduler. When the Stop function 
 *     is exposed, application tasks can start and stop this task, allowing
 *     more flexible cross-task entanglement.
 * 
 *     Registered Stop functions will be called in one, consecutive sequence
 *     before the RTOS initiates a CPU reset.
 * 
 *   - Dispose:
 *
 *     In comparison to a Stop function, a Dispose function must clear 
 *     all resources occupied by the task. Registered Stop functions will 
 *     be called in one, consecutive sequence before the RTOS initiates a 
 *     CPU reset.
 * 
 *  If no additional functions are provided by the application task, this 
 *  pointer must be initialized with NULL.
 *       
 **********************************************************************************/
struct APPTASK_FPTR_s {
    
    int (*Initialize)(void);    ///< Function pointer to INITIALIZE routine
    int (*Start)(void);         ///< Function pointer to START routine
    int (*Execute)(void);       ///< Function pointer to EXECUTE routine
    int (*Stop)(void);          ///< Function pointer to STOP routine
    int (*Dispose)(void);       ///< Function pointer to DISPOSE routine
        
}__attribute__((aligned));      ///< Task API Access Function Pointer List
typedef struct APPTASK_FPTR_s APPTASK_FPTR_t; ///<  Task API Access Function Pointer List data type

/***********************************************************************************
 * @ingroup os-layer-core-exe-properties-public-data-types-objects
 * @extends APPLICATION_TASK_s
 * @brief 	Function pointers to application task exception event handlers
 * @details
 *  By registering an user-defined Exception Handler function, the RTOS 
 *  will call the registered function when one of the function calls 
 *  Initialize, Start, Execute, Stop or Dispose returns an error.
 * 
 *  If no Exception Handler functions is provided by the application task, 
 *  this pointer must be initialized with NULL.
 **********************************************************************************/
struct APPTASK_EVENTS_s {
    
    int (*Exception)(void);   ///< Function pointer to user-defined EXCEPTION handling routine
        
}__attribute__((aligned)); ///<  Function pointer list of user-defined EXCEPTION handling routines
typedef struct APPTASK_EVENTS_s APPTASK_EVENTS_t; ///<  Function pointer to user-defined EXCEPTION handling routine data type

/***********************************************************************************
 * @ingroup os-layer-core-exe-properties-public-data-types-objects
 * @extends APPLICATION_TASK_s
 * @brief 	Application Task execution time base settings and counter buffers
 * @details
 *  Each task is scheduled on its individual time base. Tasks can be scheduled 
 *  with their individual execution rate and startup offset. The Counter will
 *  be incremented by the task scheduler main timer interrupt. 
 *  Offset and period can be used to distribute the execution time of each 
 *  application task limiting the risk of task collisions and related scheduling 
 *  conflicts on cooperative priority levels.
 **********************************************************************************/
struct APPTASK_EXECUTION_s {
    
	int_t Counter;  ///< Execution period counter (read only; signed: tasks overdue have negative values)
	int_t Period;   ///< Task execution period defined in multiples of OS task execution base clock ticks (e.g. 100us)
	int_t Offset;   ///< Task execution period offset defined in multiples of OS task execution base clock ticks (e.g. 100us)
        
}; ///<  Task Scheulder Timebase Buffers
typedef struct APPTASK_EXECUTION_s APPTASK_EXECUTION_t; ///< Task Scheulder Timebase Buffer data type

/***********************************************************************************
 * @ingroup os-layer-core-exe-properties-public-data-types-objects
 * @extends APPLICATION_TASK_s
 * @brief 	Application task execution statistics data buffer
 * @details 
 *  If the configuration flag RTOS_6G2_CAPTURE_STATISTICS is enabled, the 
 *  task scheduler will start capturing the individual execution time, the 
 *  average execution time and the maximum execution time of each application 
 *  task managed by the task scheduler.
 **********************************************************************************/
struct APPTASK_STATISTICS_s {
    
    uint_t ExecTime; ///< Execution time in CPU ticks of the most recent task execution (read only)
	uint_t AvgTime;  ///< Moving average execution time of the task object (read only)
	uint_t MaxTime;  ///< Maximum execution time of the task object (latched tracking, reset in software)
        
}; ///<  Application task execution statistics data buffer
typedef struct APPTASK_STATISTICS_s APPTASK_STATISTICS_t; ///< Application task execution statistics data buffer data type

/***********************************************************************************
 * @ingroup os-layer-core-exe-properties-public-data-types-objects
 * @extends APPLICATION_TASK_s
 * @brief 	Application task execution properties
 * @details
 *  This data type encapsulates all required properties of an individual 
 *  application task, covering the application task execution time base,
 *  priority level, assigned task ID and its most recent return value.
 * 
 *  Users must configure the task execution period and offset and the
 *  execution priority level of the task. 
 * 
 *  The task scheduler is assigning the task ID and is continuously 
 *  updating the time base counter and return value while executing the task.
 *  If task execution is skipped (disabled), the runtime parameters will
 *  be frozen to step in at the right point in time to keep the originally 
 *  scheduled timing profile.
 * 
 *  These properties are exposed to allow diagnostics firmware module to 
 *  observe the state and return value of a specific application task.
 **********************************************************************************/
struct APPTASK_PROPERTIES_s {

    APPTASK_EXECUTION_t  TimeBase;      ///< Execution time settings of the application task object
    APPTASK_CLASS_t      Priority;      ///< Execution priority class of the application task object (low priority, high priority)
    uint_t               TaskID;        ///< READ ONLY: Application task identifier asigned by the RTOS
    int                  ReturnValue;   ///< READ ONLY: Application task latest return value
    
}; ///<  Application task execution properties
typedef struct APPTASK_PROPERTIES_s APPTASK_PROPERTIES_t; ///< Application task execution properties data type

#endif	/* RTOS_APPTASK_TYPEDEF_H */

// _______________________
// end of file
