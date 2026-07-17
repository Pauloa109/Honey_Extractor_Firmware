/********************************************************************************
  * @file   fsm_states.h
  * @brief  This file contains all the states for the FSM 
  ******************************************************************************/

#ifndef __FSM_STATES_H__
#define __FSM_STATES_H__

/*
***************************************************************************
* Includes
***************************************************************************
*/

/*  Ui  Include */
#include "../Ui_Module/Ui.h"

/*  System Includes */
#include "stdio.h"
#include "stdint.h"

/*
***************************************************************************
* State Table 
***************************************************************************
*/

/*  State Table */
#define FOREACH_STATE(STATE)                \
    STATE(STATE_INIT)                       \
    STATE(STATE_MANUAL)                     \
    STATE(STATE_AUTO)                       \
    STATE(STATE_RUNNING_MANUAL)             \
    STATE(STATE_RUNNING_AUTO)


#define GENERATE_ENUM(NAME) NAME,
/*  State Enum */
typedef enum{
    FOREACH_STATE(GENERATE_ENUM)
    NUMBER_STATES
}en_FSM_state;

#undef GENERATE_ENUM

/*
***************************************************************************
* Public Functions
***************************************************************************
*/

extern float ki;
extern float kp;


/**
 * @brief   State handler function.
 * 
 * @return  Indicates the next state value.
 */
#define GENERATE_STATE_HANDLER(STATE)           \
    en_FSM_state fsm_##STATE##_Handler(void);

FOREACH_STATE(GENERATE_STATE_HANDLER)

#undef GENERATE_STATE_HANDLER

/**
* @brief   Increments the Period Elapsed Flag.
* 
* @return  None.
*/
void FSM_Period_Elapsed(void);

void FSM_Second_elapsed(void);

void FSM_Register_GridTick(void);

void FSM_Clear_TimeLastPulse(void);

#endif /* __FSM_STATES_H__ */