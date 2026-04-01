/********************************************************************************
  * @file   fsm_module_config.h
  * @brief  his file contains all the function prototypes for
  *          the fsm_module.c file
  ******************************************************************************/

#ifndef __FSM_MODULE_CONFIG_H__
#define __FSM_MODULE_CONFIG_H__

/*
***************************************************************************
* Includes
***************************************************************************
*/

/*  System Returns  */
#include "../Inc/Returns.h"

/*  Fsm States  */
#include "fsm_states.h"

/*
***************************************************************************
* Function types
***************************************************************************
*/

/*  State Handler Function Pointer  */
typedef en_FSM_state (*t_FSM_State_Handler)(void);
/*  Error Handler Function Pointer  */
typedef t_FSM_State_Handler (*t_FSM_Error_Handler)(void);
/*  Delay Function Pointer  */
typedef void (*t_SM_Delay)(uint32_t ms);
/*
***************************************************************************
* Structt types
***************************************************************************
*/

/*  Config Struct */
typedef struct{
  en_FSM_state current_state;

  t_FSM_State_Handler *stateHandler;
  t_FSM_Error_Handler errorHandler;

  t_SM_Delay delayHandler;

}st_fsm;

/*
***************************************************************************
* Public Function
***************************************************************************
*/

/**
 * @brief   Configures the State Handler in the correct order.
 * 
 * @param[out]  handler_ptr  Pointer to the State Handler array
 *
 * @return  Indicates if the process was done successfully .
 * @retval  RET_OK  All went well
 */
et_Return FSM_Config(t_FSM_State_Handler *handler_ptr);

#endif /* __FSM_MODULE_CONFIG_H__ */