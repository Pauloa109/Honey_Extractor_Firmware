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
typedef en_FSM_state (*ty_FSM_State_Handler)(void);

typedef void (*ty_SM_Delay)(uint32_t ms);
/*
***************************************************************************
* Structt types
***************************************************************************
*/

/*  Config Struct */
typedef struct{
  en_FSM_state current_state;

  ty_FSM_State_Handler *stateHandler;
  ty_FSM_State_Handler errorHandler;

  ty_SM_Delay delayHandler;

}st_fsm;

/*
***************************************************************************
* Public Function
***************************************************************************
*/

et_Return FSM_Config(ty_FSM_State_Handler *handler_ptr);

#endif /* __FSM_MODULE_CONFIG_H__ */