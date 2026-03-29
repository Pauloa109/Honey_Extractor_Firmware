/********************************************************************************
  * @file   fsm_module.c
  * @brief  his file contains all the function to control the fsm_module
  ******************************************************************************/

/*
***************************************************************************
* Includes
***************************************************************************
*/

#include <stdlib.h>
#include <stdint.h>
#include "fsm.h"

/*
***************************************************************************
* Global Variables
***************************************************************************
*/

static st_fsm fsm;

/*
***************************************************************************
* Private Functions Prototypes
***************************************************************************
*/

static ty_FSM_State_Handler FSM_Error_Handler(void);

/*
***************************************************************************
* Public Functions
***************************************************************************
*/

et_Return FSM_Initialize(void){
    fsm.stateHandler = malloc(NUMBER_STATES * sizeof(ty_FSM_State_Handler));

    if (fsm.stateHandler == NULL) {
        return RETURN_NOT_ALOCATED;                                             // Memory allocation failed
    }
    
    FSM_Config(fsm.stateHandler);                                   // Initializes the state handler array with the handler functions
    
    fsm.errorHandler = FSM_Error_Handler;                                       // Set the error handler funtion pointer                                
    
    fsm.current_state = STATE_INIT;                                             // Sett the initial state

    return RETURN_OK;
}

void FSM_EncodeFSM(){
    if (fsm.current_state >= NUMBER_STATES || fsm.current_state < 0){           // Checks for errors
        fsm.errorHandler();
    }

    else
        fsm.current_state = fsm.stateHandler[(uint8_t) fsm.current_state]();    // Encodes the FSM 
} 

/*
***************************************************************************
* Private Functions
***************************************************************************
*/

static ty_FSM_State_Handler FSM_Error_Handler(void){
    
    return STATE_INIT;                                                          // Reinitializes the FSM to the inital state
}
