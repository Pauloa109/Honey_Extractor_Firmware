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

/*  System Includes*/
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

/*  State Handler Function Prototypes */
#define GENERATE_STATE_HANDLER(STATE) \
    en_FSM_state fsm_##STATE##_Handler(void);

FOREACH_STATE(GENERATE_STATE_HANDLER)

#undef GENERATE_STATE_HANDLER

void FSM_Period_Elapsed(void);

#endif /* __FSM_STATES_H__ */