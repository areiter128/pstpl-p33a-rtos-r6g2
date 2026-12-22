/**
 * @file    {{FILE}}
 * @brief   Application task '{{NAME}}'
 * @date    {{DATE}}
 */

#include <xc.h> // include processor files - each processor file is guarded.  
#include <stdint.h> // include standard integer data types
#include <stdbool.h> // include standard boolean data types

#include "{{TASKS_HEADER}}" // include application task configuration header file (e.g. TASK_PERIOD_{{SYMBOL}})
#include "{{HEADER_FILE}}" // include header file of the task
{{#FUNCTIONS}}

/****************************************************************************************************
 * @fn      int {{FUNCTION}}(void)
 * @brief   {{LABEL}} function of task '{{NAME}}'
 * @details {{DESCRIPTION}}
 * @return  1: success, 0: failure
 *****************************************************************************************************/
int {{FUNCTION}}(void)
{
    int retval = 1;

    // TODO: {{LABEL}} code of task '{{NAME}}'

    return (retval);
}
{{/FUNCTIONS}}

// __________________________
// end of file
