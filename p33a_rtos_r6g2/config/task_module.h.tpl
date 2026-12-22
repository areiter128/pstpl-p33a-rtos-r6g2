/**
 * @file    {{FILE}}
 * @brief   Application task '{{NAME}}'
 * @date    {{DATE}}
 * @details
 *  Task module created by MPLAB PowerSmart. The functions of the task are
 *  called by the scheduler of the RTOS as registered in the task list of the
 *  RTOS configuration page; they return 1 on success and 0 on failure.
 */

// This is a guard condition so that contents of this file are not included
// more than once.  
#ifndef {{GUARD}}
#define	{{GUARD}}

{{#FUNCTIONS}}
extern int {{FUNCTION}}(void); ///< {{LABEL}} function of task '{{NAME}}'
{{/FUNCTIONS}}

#endif	/* {{GUARD}} */

// __________________________
// end of file
