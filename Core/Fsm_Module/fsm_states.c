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

/*  States  Include */
#include "fsm_states.h"

/*  System Includes */
#include <stdlib.h>
#include <stdint.h>
#include "stm32f1xx.h"

/*
***************************************************************************
* PRIVATE Defines
***************************************************************************
*/

/*  Define the Initial State After the Welcome Message   */
#define INITIAL_STATE       (     STATE_MANUAL    )
/*  Maximum Velocity of the Honey Extractor in RPM*/
#define MAX_VELOCITY_RPM    (         1500        )

/*
***************************************************************************
* PRIVATE MACROS
***************************************************************************
*/

#define NUM_GRID_CYCLES(num_grig_cycles)    (1 + num_grig_cycles * 2) 

/*
***************************************************************************
* Global Variables
***************************************************************************
*/

//  Variable to hold the manual set point to the velocity
static uint8_t duty = 10;                                                           
//  Array to hold all the set points  in the automatic mode
static uint8_t buffer[] = {0, 0, 0, 0, 0, 0, 0, 0};   
//  Flag to keep track of the elapsed time
static uint8_t period_elapsed = 0;
//  Real Velocity value
uint16_t real_velocity_rpm = 0;
//  Grid Tick Logger
static uint16_t grid_ticks = 0;


/*
***************************************************************************
* Private Functtion Prototypes
***************************************************************************
*/ 

/**
 * @brief   Check if the encoder was rotated.
 * 
 * @param[out]  variable_to_update  Pointer to the variable to update
 * @param[in]   offset              Value of the increment/decrement
 *
 * @return  None.
 */
static void Check_Encoder_Rotation(uint8_t * variable_to_update, uint8_t offset);

/**
 * @brief   Saves data into the embedded flash memory.
 * 
 * @param[in]   start_adress    Pointer to the variable to update
 * @param[in]   number_of_bytes Value of the increment/decrement
 * @param[in]   buffer_ptr      Value of the increment/decrement
 *
 * @return  None.
 */
static void Write_to_Memory(uint32_t start_adress, uint8_t number_of_bytes, uint8_t *buffer_ptr);

/*
***************************************************************************
* State Handler Functions
***************************************************************************
*/

/*************************** State Init Handler ***************************/
en_FSM_state fsm_STATE_INIT_Handler(void){
    if ((Ui_Get_Resume_State() == BUTTON_PRESSED) || (Ui_Get_Reset_State() == BUTTON_PRESSED)           // Check if any button was pressed or if the delay elapsed
        || (Ui_Get_Stop_State() == BUTTON_PRESSED) || (Ui_Get_EncoderC_State() == BUTTON_PRESSED) 
                                                                        || period_elapsed >= 8)
    {
        // Clear all the events related to the buttons
        Ui_Clear_Resume_State();
        Ui_Clear_Reset_State();
        Ui_Clear_Stop_State();
        Ui_Clear_EncoderC_State();
       
        Ui_Clear_Screen();                             // Clear the screen 

        return INITIAL_STATE;                          // Sets the next state as the predefined 
    }

    return STATE_INIT;                                 // Sets the next state as STATE_INIT
}

/*************************** State Manual Handler ***************************/
en_FSM_state fsm_STATE_MANUAL_Handler(void){
    if ( Ui_Get_EncoderC_State() == BUTTON_PRESSED)       // Check is the Encoder was pressed (Event that triggers the State Auto)
    {
        // Clear all the events related to the buttons
        Ui_Clear_Encoder_State();
        Ui_Clear_Stop_State();
        Ui_Clear_Resume_State();
        Ui_Clear_Reset_State();
        Ui_Clear_EncoderC_State();
        
        Ui_Clear_Screen();                              // Clear the screen 
        
        Ui_Draw_Gid();                                  /* Prepares the screen to the Auto state 
                                                        by drawing the grid*/

        return STATE_AUTO;                              // Sets the next state has STATE_AUTO
    }
        
    else if ( (Ui_Get_Resume_State() == BUTTON_PRESSED)   // Checks if either of the motion buttons were pressed  
            || (Ui_Get_Reset_State() == BUTTON_PRESSED) ) // (event that triggers the State Running MAnual)
    {
        // Clear all the events related to the buttons
        Ui_Clear_Encoder_State();
        Ui_Clear_Stop_State();
        Ui_Clear_Resume_State();
        Ui_Clear_Reset_State();
        Ui_Clear_EncoderC_State();

        Ui_Clear_Screen();                              // Clear the screen 

        return STATE_RUNNING_MANUAL;                    // Sets the next state as STATE_RUNNING_MANUAL
    }
    
    Check_Encoder_Rotation(&duty, 5);       // Checks if the encoder was rotated and updates the duty set poin

    return STATE_MANUAL;                                // Sets the next state as STATE_MANUAL  
}

/*************************** State Auto Handler ***************************/
en_FSM_state fsm_STATE_AUTO_Handler(void){
    static uint8_t auto_variable_index = 0;

    if ( Ui_Get_EncoderC_State() == BUTTON_PRESSED)
    {
        // Clear all the events related to the buttons
        Ui_Clear_Encoder_State();
        Ui_Clear_Stop_State();
        Ui_Clear_Resume_State();
        Ui_Clear_Reset_State();
        Ui_Clear_EncoderC_State();

        Ui_Clear_Screen();                                  // Clear the screen 

        return STATE_MANUAL;                                // Sets the next state as STATE_MANUAL
    }
    
    else if ( (Ui_Get_Stop_State() == BUTTON_PRESSED) && (Ui_Get_EncoderC_State() == BUTTON_PRESSED) ){
        auto_variable_index++;
        auto_variable_index &= 7; // Wrap around to stay within the bounds of the time array
        Ui_Clear_EncoderC_State();
    }

    else if ( Ui_Get_Reset_State() == BUTTON_PRESSED ){
        
    }
    
    Check_Encoder_Rotation(&buffer[auto_variable_index] ,  5);

    return STATE_AUTO;
}

/*************************** State Runnig Manual Handler ***************************/
en_FSM_state fsm_STATE_RUNNING_MANUAL_Handler(void){
    double velociy_set_point = duty / 100 * MAX_VELOCITY_RPM;           /*  Calculates the velocity set point   */

    double error = velociy_set_point - real_velocity_rpm;               /*  Calculates the error to the set point   */

    double percentual_error = 100;                                      /*  Calculates the percentual error*/

    static uint8_t ticks_to_elapse = 0;                                 /*  Variable to hold the number os grid ticks 
                                                                        that must elapse    */
    if(grid_ticks >= ticks_to_elapse)
    {
        if (velociy_set_point != 0)
        {
            percentual_error = error / velociy_set_point * 100;             /*  Calculates the percentual error */
        }

        if( abs(percentual_error) >= 10.0 ){
            Ui_Set_Pin( SSR_PIN, SSR_PORT, SSR_ON);
        }

        else {
            Ui_Set_Pin( SSR_PIN, SSR_PORT, SSR_OFF);
        }

        ticks_to_elapse = NUM_GRID_CYCLES((uint8_t)abs(percentual_error));  /*  Calculates the delay to the next evaluation */
        
        grid_ticks = 0;                                                     /*  Resets the logged number of ticks   */
    }

    if ( Ui_Get_Stop_State() == BUTTON_PRESSED){
        Ui_Clear_Encoder_State();
        Ui_Clear_Stop_State();
        Ui_Clear_Resume_State();
        Ui_Clear_Reset_State();
        Ui_Clear_EncoderC_State();

        Ui_Clear_Screen();

        return STATE_MANUAL;
    }

    return STATE_RUNNING_MANUAL;
}

/*************************** State Runnig Auto Handler ***************************/
en_FSM_state fsm_STATE_RUNNING_AUTO_Handler(void){
    return STATE_RUNNING_AUTO;
}

void FSM_Period_Elapsed(void){
    period_elapsed++;

    period_elapsed &= 0xFF;
}  

void FSM_Register_GridTick(void){
    grid_ticks++;
}

/*
***************************************************************************
* Private Functions
***************************************************************************
*/

static void Check_Encoder_Rotation(uint8_t * variable_to_update, uint8_t offset){
    if ( (Ui_Get_Encoder_State() == ENCODER_ROTATED_RIGHT) && (duty < 100) ){
        (*variable_to_update) += offset;
        Ui_Clear_Encoder_State();
        Ui_Update_Duty_On_Screen(duty);
    }

    else if ( (Ui_Get_Encoder_State() == ENCODER_ROTATED_LEFT) && (duty > 0)){
        (*variable_to_update) -= offset;
        Ui_Clear_Encoder_State();
        Ui_Update_Duty_On_Screen(duty);
    }
}

void Write_to_Memory(uint32_t start_address, uint8_t number_of_bytes, uint8_t *buffer_ptr)
{
    HAL_StatusTypeDef status;
    uint32_t pageError = 0;
    FLASH_EraseInitTypeDef FlashErase;

    HAL_FLASH_Unlock();

    // Calculate number of pages (assuming 1KB pages — adjust for your MCU!)
    uint32_t page_size = 1024;
    uint32_t nb_pages = (number_of_bytes + page_size - 1) / page_size;

    FlashErase.TypeErase   = FLASH_TYPEERASE_PAGES;
    FlashErase.PageAddress = 0x800FC00;
    FlashErase.NbPages     = nb_pages;

    status = HAL_FLASHEx_Erase(&FlashErase, &pageError);

    if (status != HAL_OK)
    {
        HAL_FLASH_Lock();
        return; // Erase failed
    }

    // Write data byte-by-byte
   /*for (uint32_t i = 0; i < number_of_bytes; i++)
    {
        status = HAL_FLASH_Program(FLASH_Type_Program_Byte,
                                   start_address + i,
                                   buffer_ptr[i]);

        if (status != HAL_OK)
        {
            break; // Stop on error
        }
    }*/

    HAL_FLASH_Lock();
}