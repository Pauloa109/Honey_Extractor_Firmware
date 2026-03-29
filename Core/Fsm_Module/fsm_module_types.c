/********************************************************************************
  * @file   fsm_module_types.c
  * @brief  his file contains all the function to connect the modules to the 
  * Hardware
  ******************************************************************************/


/*
***************************************************************************
* Includes
***************************************************************************
*/

#include "fsm_module_types.h"


/*
***************************************************************************
* Public Functtion 
***************************************************************************
*/ 

et_Return FSM_Config(ty_FSM_State_Handler *handler_ptr)
{
    if (handler_ptr == NULL)
        return RETURN_NULL_PTR;

    #define GENERATE_ARRAY(STATE) \
        handler_ptr[(uint8_t)STATE] = fsm_##STATE##_Handler;
    FOREACH_STATE(GENERATE_ARRAY)
    #undef GENERATE_ARRAY

    return RETURN_OK;
}

