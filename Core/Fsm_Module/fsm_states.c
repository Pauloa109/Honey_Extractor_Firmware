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

/*  States  */
#include "fsm_states.h"

/*  Ui  */
#include "../Ui_Module/Ui.h"

/*
***************************************************************************
* Defines
***************************************************************************
*/

/*
***************************************************************************
* Global Variables
***************************************************************************
*/

static uint8_t duty = 10;
static uint8_t time[] = {0, 0, 0, 0, 0, 0, 0, 0};
static uint8_t period_elapsed = 0;

/*
***************************************************************************
* Private Functtion Prototypes
***************************************************************************
*/ 

static void Check_encoder_rotation(uint8_t * vari_to_update, uint8_t offset);

/*
***************************************************************************
* State Handlers
***************************************************************************
*/

en_FSM_state fsm_STATE_INIT_Handler(void){
    if ((Ui_GetResumeState() == BUTTON_PRESSED) || (Ui_GetResetState() == BUTTON_PRESSED) || 
                    (Ui_GetStopState() == BUTTON_PRESSED) || (Ui_GetEncoderCState() == BUTTON_PRESSED) || period_elapsed >= 8)
    {
        Ui_ClearResumeState();
        Ui_ClearResetState();
        Ui_ClearStopState();
        Ui_ClearEncoderCState();
       
        Ui_Clear_Screen();

        return STATE_MANUAL;
    }

    return STATE_INIT;
}

en_FSM_state fsm_STATE_MANUAL_Handler(void){
    if ( Ui_GetEncoderCState() == BUTTON_PRESSED)
    {
        Ui_ClearEncoderState();
        Ui_ClearStopState();
        Ui_ClearResumeState();
        Ui_ClearResetState();
        Ui_ClearEncoderCState();
        
        Ui_Clear_Screen();
        
        Ui_Draw_Gid();

        return STATE_AUTO;
    }
        
    else if ( (Ui_GetResumeState() == BUTTON_PRESSED) || (Ui_GetResetState() == BUTTON_PRESSED) )
    {
        Ui_ClearEncoderState();
        
        Ui_ClearStopState();
        Ui_ClearResumeState();
        Ui_ClearResetState();
        Ui_ClearEncoderCState();

        Ui_Clear_Screen();

        return STATE_RUNNING_MANUAL;
    }
    
    Check_encoder_rotation(&duty, 5);

    return STATE_MANUAL;
}

en_FSM_state fsm_STATE_AUTO_Handler(void){
    static uint8_t auto_variable_index = 0;

    if ( Ui_GetEncoderCState() == BUTTON_PRESSED){
        Ui_ClearEncoderState();
        
        Ui_ClearStopState();
        Ui_ClearResumeState();
        Ui_ClearResetState();
        Ui_ClearEncoderCState();
        Ui_Clear_Screen();
        return STATE_MANUAL;
    }
    
    else if ( (Ui_GetStopState() == BUTTON_PRESSED) && (Ui_GetEncoderCState() == BUTTON_PRESSED) ){
        auto_variable_index++;
        auto_variable_index &= 7; // Wrap around to stay within the bounds of the time array
        Ui_ClearEncoderCState();
    }

    else if ( Ui_GetResetState() == BUTTON_PRESSED ){
        
    }

    return STATE_AUTO;
}

en_FSM_state fsm_STATE_RUNNING_MANUAL_Handler(void){
    return STATE_RUNNING_MANUAL;
}

en_FSM_state fsm_STATE_RUNNING_AUTO_Handler(void){
    return STATE_RUNNING_AUTO;
}

void FSM_Set_Period_Elapsed(void){
    period_elapsed = 1;
}  

/*
***************************************************************************
* Private Functions
***************************************************************************
*/

static void Check_encoder_rotation(uint8_t * vari_to_update, uint8_t offset){
    if ( (Ui_GetEncoderState() == ENCODER_ROTATED_RIGHT) && (duty < 100) ){
        (*vari_to_update) += offset;
        Ui_ClearEncoderState();
        Ui_Update_Duty_On_Screen(duty);
    }

    else if ( (Ui_GetEncoderState() == ENCODER_ROTATED_LEFT) && (duty > 0)){
        (*vari_to_update) -= offset;
        Ui_ClearEncoderState();
        Ui_Update_Duty_On_Screen(duty);
    }

}