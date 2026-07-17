/********************************************************************************
  * @file   fsm_module_types.c
  * @brief  his file contains all the function to connect the modules to the 
  * Hardware
  ******************************************************************************/


/*****************************************************************************/
/** Includes                                                                 */
/*****************************************************************************/

/*  States  Include */
#include "fsm_states.h"
/*  System Includes */
#include <stdlib.h>
#include <stdio.h>

#include <string.h>

#include "tim.h"

#include "Memory.h"

/*****************************************************************************/
/** Private Defines                                                          */
/*****************************************************************************/

/*  Define the Initial State After the Welcome Message   */
#define INITIAL_STATE           ( STATE_MANUAL )
/*  Maximum Velocity of the Honey Extractor in RPM  */
#define MAX_VELOCITY_RPM            ( 400 )
/*  Number of ticks to verify the velocity  */
#define MAX_TICKS_TO_ELAPSE         ( 32 )
/*  Number of ticks to verify the velocity  */
#define MIN_TICKS_TO_ELAPSE         ( 4 )
/*  Delay in seconds to update rpm  */
#define TIME_TO_UPDATE_RPM          ( 1 )

/*****************************************************************************/
/** PRIVATE MACROS                                                           */
/*****************************************************************************/

#define NUM_GRID_CYCLES(num_grig_cycles)    ( num_grig_cycles * 2) 

/*****************************************************************************/
/** Private Const Variables                                                  */                         
/*****************************************************************************/

float ki = 0.35;
float kp = 3;

/*****************************************************************************/
/** Private Global Variables                                                 */                         
/*****************************************************************************/

//  Variable to hold the manual set point to the velocity
volatile uint16_t velocity_set_point = 100;                                                           
//  Array to hold all the set points  in the automatic mode
uint16_t buffer[8];  

uint16_t status_buffer[8];
//  Flag to keep track of the elapsed time
static uint8_t period_elapsed = 0;

static uint8_t minute_elapsed = 0;

//  Grid Tick Logger
static uint16_t grid_ticks = 0;

static uint8_t auto_variable_index = 0;

static uint8_t status_index = 0;

static uint8_t stop_pressed = BUTTON_UNPRESSED;
/*****************************************************************************/ 
/** Private Functtion Prototypes                                             */                     
/*****************************************************************************/ 

/**
 * @brief   Check if the encoder was rotated.
 * 
 * @param[out]  variable_to_update  Pointer to the variable to update
 * @param[in]   offset              Value of the increment/decrement
 *
 * @return  None.
 */
static void Check_Encoder_Rotation(volatile uint16_t *variable_to_update, uint8_t offset, const char *text_ptr, uint16_t max, uint16_t min);

static void Prepare_Screen_ManualState(void);

static void Prepare_Screen_AutoState(void);

static uint8_t Update_Velocity(uint16_t *velocity, uint8_t offset);

/*****************************************************************************/
/** State Handler Functions                                                  */
/*****************************************************************************/

/* State Init Handler. */
en_FSM_state fsm_STATE_INIT_Handler(void)
{
    if ((Ui_Get_Resume_State() == BUTTON_PRESSED)   || 
        (Ui_Get_Reset_State() == BUTTON_PRESSED)    ||
        (Ui_Get_Stop_State() == BUTTON_PRESSED)     ||  /* Check if any button was pressed or if the delay elapsed. */
        (Ui_Get_EncoderC_State() == BUTTON_PRESSED) || 
        period_elapsed >= 8                            )
    {
        Prepare_Screen_ManualState(); 
        
        Read_from_Memory(0x0801FC00, sizeof(buffer), buffer);

        memcpy(status_buffer, buffer, sizeof(buffer));
        return INITIAL_STATE;                           /* Sets the next state as the predefined */
    }

    return STATE_INIT;                                  /* Sets the next state as STATE_INIT */
}

en_FSM_state fsm_STATE_MANUAL_Handler(void)
{
    if ( Ui_Get_EncoderC_State() == BUTTON_PRESSED)       // Check is the Encoder was pressed (Event that triggers the State Auto)
    {
        Prepare_Screen_AutoState();
        return STATE_AUTO;                                // Sets the next state has STATE_AUTO
    }
        
    else if ( (Ui_Get_Resume_State() == BUTTON_PRESSED)   // Checks if either of the motion buttons were pressed  
            || (Ui_Get_Reset_State() == BUTTON_PRESSED) ) 
    {
        // Clear all the events related to the buttons
        Ui_Clear_Encoder_State();
        Ui_Clear_Stop_State();
        Ui_Clear_Resume_State();
        Ui_Clear_Reset_State();
        Ui_Clear_EncoderC_State();

        Ui_Clear_Screen();                                // Clear the screen 

        Check_Encoder_Rotation((volatile uint16_t *)&velocity_set_point, 5, "RPM", 450, 80);   // Checks if the encoder was rotated and updates the velocity_set_point set poin
        HAL_TIM_Base_Start(&htim2);

        Ui_Draw_test("A Rodar", 100, 5);                    // Show the message "A Rodar!" on the screen
    
        HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_3);
        //HAL_Delay(100);

        __HAL_TIM_SET_COUNTER(&htim2, 0);

        grid_ticks = 0;
        Ui_Clear_Velocity_Set_Point();
        return STATE_RUNNING_MANUAL;                     // Sets the next state as STATE_RUNNING_MANUAL
    }
    
    Check_Encoder_Rotation((volatile uint16_t *)&velocity_set_point, 5, "RPM", 450, 80);      // Checks if the encoder was rotated and updates the velocity_set_point set poin

    return STATE_MANUAL;                                // Sets the next state as STATE_MANUAL  
}

/*************************** State Auto Handler ***************************/
en_FSM_state fsm_STATE_AUTO_Handler(void)
{
    static uint8_t buffer_changed = 0;

    if (Ui_Get_Stop_State() == BUTTON_PRESSED)
    {
        stop_pressed ^= 1;
        Ui_Clear_Stop_State();

        if (stop_pressed == BUTTON_UNPRESSED)
        {
            Ui_Set_Pin(STOPLED_PIN, STOPLED_PORT, LED_OFF);
        }

        else
        {
            Ui_Set_Pin(STOPLED_PIN, STOPLED_PORT, LED_ON);
        }
    }

    if ( (stop_pressed == BUTTON_PRESSED) && (Ui_Get_EncoderC_State() == BUTTON_PRESSED) ){
        auto_variable_index++;
        auto_variable_index &= 7; // Wrap around to stay within the bounds of the time array

        buffer_changed = 1;

        Ui_Clear_EncoderC_State();
        
        Ui_Clear_Grid();
        
        Ui_Draw_Gid();
        Ui_Populate_Gid(buffer); 
        Ui_Draw_Highlighted_Cell(buffer, auto_variable_index);
    }

    else if ( Ui_Get_EncoderC_State() == BUTTON_PRESSED) 
    {
        Prepare_Screen_ManualState();
        
        if (buffer_changed)
        {
            buffer_changed = 0;
            Write_to_Memory(0x0801FC00, buffer, sizeof(buffer));
        }
        return STATE_MANUAL;                                // Sets the next state as STATE_MANUAL
    }

    else if ( Ui_Get_Reset_State() == BUTTON_PRESSED )
    {
        if (buffer_changed)
        {
            buffer_changed = 0;
            Write_to_Memory(0x0801FC00, buffer, sizeof(buffer));
        }

        memcpy(status_buffer, buffer, sizeof(buffer));
        status_index = 0;
        velocity_set_point = status_buffer[4];

        __HAL_TIM_SET_COUNTER(&htim4, 0);
        HAL_TIM_Base_Start_IT(&htim4);
        Ui_Clear_Grid();
        Ui_Draw_Gid();
        Ui_Populate_Gid(status_buffer);
        Ui_Draw_Highlighted_Cell(status_buffer, 0);

        HAL_TIM_Base_Start(&htim2);

        Ui_Draw_test("A Rodar", 100, 5);                    // Show the message "A Rodar!" on the screen
    
        HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_3);
        __HAL_TIM_SET_COUNTER(&htim2, 0);

        grid_ticks = 0;
        Ui_Clear_Velocity_Set_Point();

        Ui_Set_Pin(RESETLED_PIN, RESETLED_PORT, LED_OFF);
        Ui_Set_Pin(RESUMELED_PIN, RESUMELED_PORT, LED_OFF);
        Ui_Set_Pin(STOPLED_PIN, STOPLED_PORT, LED_ON);

        return STATE_RUNNING_AUTO;  
    }
    
    else if ( Ui_Get_Resume_State() == BUTTON_PRESSED )
    {

        if (buffer_changed)
        {
            buffer_changed = 0;
            Write_to_Memory(0x0801FC00, buffer, 8);
        }
       
        velocity_set_point = status_buffer[3 + status_index];
        __HAL_TIM_SET_COUNTER(&htim4, 0);
        HAL_TIM_Base_Start_IT(&htim4);
        Ui_Clear_Grid();
        Ui_Draw_Gid();
        Ui_Populate_Gid(status_buffer);
        Ui_Draw_Highlighted_Cell(status_buffer, status_index);

        HAL_TIM_Base_Start(&htim2);

        Ui_Draw_test("A Rodar", 100, 5);                    // Show the message "A Rodar!" on the screen
    
        HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_3);
        __HAL_TIM_SET_COUNTER(&htim2, 0);

        grid_ticks = 0;
        Ui_Clear_Velocity_Set_Point();

        Ui_Set_Pin(RESETLED_PIN, RESETLED_PORT, LED_OFF);
        Ui_Set_Pin(RESUMELED_PIN, RESUMELED_PORT, LED_OFF);
        Ui_Set_Pin(STOPLED_PIN, STOPLED_PORT, LED_ON);

        return STATE_RUNNING_AUTO;  
    }

    if (auto_variable_index <= 3)
    {
        Check_Encoder_Rotation(&buffer[auto_variable_index], 1, "min", 60, 0);
    }

    else
    {
        Check_Encoder_Rotation(&buffer[auto_variable_index], 1, "RPM", 450, 80);
    }

    return STATE_AUTO;
}

/*************************** State Runnig Manual Handler ***************************/
en_FSM_state fsm_STATE_RUNNING_MANUAL_Handler(void)
{
    static float sum_error = 0;
    static uint8_t first_time  = 1;
    char buffer[64];

    if ( grid_ticks >= NUM_GRID_CYCLES(10) ) 
    {
        float real_velocity = Get_Real_Velocity();

        if (first_time == 1 && real_velocity > 20)
        {
            first_time = 0;
            real_velocity = 20;
        }

        else if (first_time == 1)
        {
            first_time = 0;
        }

        float error = velocity_set_point - real_velocity;
        float dt = 0.2f;

        sum_error += error * dt;

        // anti-windup
        if (sum_error > 950)
        {
            sum_error = 950;
        } 

        else if (sum_error < -950)
        {
            sum_error = -950;
        } 

        float control_signal = kp * error + ki * sum_error;

        // saturação
        if (control_signal > 950)
        {
            control_signal = 950;
        } 

        else if (control_signal < 0) 
        {
            control_signal = 0;
        }

        __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, 1000 -  ((uint32_t)control_signal));
        
        uint16_t temp = (uint16_t)real_velocity;
        Ui_Update_Highlighted_Text(temp, "RPM");
        grid_ticks = 0;
        
    }

    if ( Ui_Get_Stop_State() == BUTTON_PRESSED)
    {
        HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_3);
        HAL_TIM_Base_Stop(&htim2);
        sum_error = 0;
        grid_ticks = 0;
        
        velocity_set_point = 100;
        
        Prepare_Screen_ManualState();
        first_time = 1;
        return STATE_MANUAL;
    }

    if (Update_Velocity(&velocity_set_point, 1))      // Checks if the encoder was rotated and updates the velocity_set_point set point
    {
        sprintf(buffer, "Velocity set point: %d %    ", velocity_set_point);
        Ui_Draw_test((const char *)buffer, 50, 200);
    }

    return STATE_RUNNING_MANUAL;
}

/*************************** State Runnig Auto Handler ***************************/
en_FSM_state fsm_STATE_RUNNING_AUTO_Handler(void){

    static float sum_error = 0;
    char buffer[64];
    static uint8_t first_time  = 1;

    float real_velocity = Get_Real_Velocity();

    if (first_time == 1 && real_velocity > 20)
    {
        first_time = 0;
        real_velocity = 20;
    }

    else if (first_time == 1)
    {
        first_time = 0;
    }

    float error = velocity_set_point - real_velocity;
    float dt = 0.2f;

    if (minute_elapsed == 1)
    {
        minute_elapsed = 0;

        if (!--status_buffer[status_index])
        {
            status_index++;
            velocity_set_point = status_buffer[4 + status_index];
        }

        if (status_index > 3)
        {
            status_index = 0;
            HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_3);
            HAL_TIM_Base_Stop(&htim2);
            sum_error = 0;

            Prepare_Screen_AutoState();
            uint8_t i = 0;
            while (i < 3)
            {
                i++;
                Ui_Set_Pin(BUZZER_PIN, BUZZER_PORT, BUZZER_ON);
                HAL_Delay(500);
                Ui_Set_Pin(BUZZER_PIN, BUZZER_PORT, BUZZER_OFF);
                HAL_Delay(500);
            }
            HAL_TIM_Base_Stop(&htim4);
            first_time = 1;
            return STATE_AUTO;
        }

        Ui_Clear_Grid();
        Ui_Draw_Gid();
        Ui_Populate_Gid(status_buffer);
        Ui_Draw_Highlighted_Cell(status_buffer, status_index);
    }

    if ( grid_ticks >= NUM_GRID_CYCLES(10) ) 
    {
        sum_error += error * dt;

        // anti-windup
        if (sum_error > 1000)
        {
            sum_error = 1000;
        } 

        else if (sum_error < -1000)
        {
            sum_error = -1000;
        } 

        float control_signal = kp * error + ki * sum_error;

        // saturação
        if (control_signal > 950)
        {
            control_signal = 950;
        } 

        else if (control_signal < 0) 
        {
            control_signal = 0;
        }

        __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, 1000 -  ((uint32_t)control_signal));
        
        uint16_t temp = (uint16_t)real_velocity;

        Ui_Update_Highlighted_Text(temp, "RPM");
        grid_ticks = 0;
        
    }

    if ( Ui_Get_Stop_State() == BUTTON_PRESSED)
    {
        HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_3);
        HAL_TIM_Base_Stop(&htim2);
        sum_error = 0;

        Prepare_Screen_AutoState();
        HAL_TIM_Base_Stop(&htim4);
        first_time = 1;
        return STATE_AUTO;
    }

    return STATE_RUNNING_AUTO;
}

void FSM_Period_Elapsed(void){
    period_elapsed++;
    period_elapsed &= 0xFF;
    Ui_Register_time();  
}  

void FSM_Second_elapsed(void){
    static uint8_t virtual_time = 0;

    if (++virtual_time > 60)
    {
        virtual_time = 0;
        minute_elapsed = 1;
    }
} 

void FSM_Register_GridTick(void){
    __HAL_TIM_SetCounter(&htim1, 0);
    grid_ticks++;
}

/*****************************************************************************/
/** Private Functions                                                        */
/*****************************************************************************/

static void Prepare_Screen_ManualState(void)
{
    Ui_Set_Pin(RESETLED_PIN, RESETLED_PORT, LED_ON);
    Ui_Set_Pin(RESUMELED_PIN, RESUMELED_PORT, LED_ON);
    Ui_Set_Pin(STOPLED_PIN, STOPLED_PORT, LED_OFF);

    Ui_Clear_Encoder_State();
    Ui_Clear_Resume_State();
    Ui_Clear_Reset_State();                         /* Clear all the events related to the buttons. */
    Ui_Clear_Stop_State();
    Ui_Clear_EncoderC_State();

    Ui_Clear_Screen();                              /* Clear the screen. */
    Ui_Draw_test("Modo Manual", 100, 5);
    stop_pressed = BUTTON_UNPRESSED; 
    Ui_Update_Highlighted_Text(velocity_set_point, "RPM");
}

static void Prepare_Screen_AutoState(void)
{
    Ui_Set_Pin(RESETLED_PIN, RESETLED_PORT, LED_ON);
    Ui_Set_Pin(RESUMELED_PIN, RESUMELED_PORT, LED_ON);
    Ui_Set_Pin(STOPLED_PIN, STOPLED_PORT, LED_OFF);

    Ui_Clear_Encoder_State();                       /* Clear all the events related to the buttons. */
    Ui_Clear_Stop_State();
    Ui_Clear_Resume_State();
    Ui_Clear_Reset_State();
    Ui_Clear_EncoderC_State();
    
    Ui_Clear_Screen();                              /* Clear the screen. */
    Ui_Draw_Gid();                                  /* Prepares the screen to the Auto state 
                                                    by drawing the grid*/
    Ui_Populate_Gid(buffer);
    stop_pressed = BUTTON_UNPRESSED;
    auto_variable_index = 0;
    Ui_Draw_Highlighted_Cell(buffer, auto_variable_index);
    Ui_Draw_test("Modo Auto", 100, 5);

    Ui_Update_Highlighted_Text(velocity_set_point, "RPM");       
}

static void Check_Encoder_Rotation(volatile uint16_t *variable_to_update, uint8_t offset, const char *text_ptr, uint16_t max, uint16_t min)
{
    if (Ui_Get_Encoder_State() == ENCODER_ROTATED_RIGHT)
    {
        if (*variable_to_update >= max)
        {
            *variable_to_update = min;
        }
        else
        {
            (*variable_to_update) += offset;
        }

        Ui_Clear_Encoder_State();
        Ui_Update_Highlighted_Text(*variable_to_update, text_ptr);
    }

    else if (Ui_Get_Encoder_State() == ENCODER_ROTATED_LEFT)
    {
        if (*variable_to_update <= min)
        {
            *variable_to_update = max;
        }
        else
        {
            (*variable_to_update) -= offset;
        }

        Ui_Clear_Encoder_State();
        Ui_Update_Highlighted_Text(*variable_to_update, text_ptr);
    }
}

static uint8_t Update_Velocity(uint16_t *velocity, uint8_t offset)
{
    if ( (Ui_Get_Encoder_State() == ENCODER_ROTATED_RIGHT) && (*velocity < 450) ){
        (*velocity) += offset;
        Ui_Clear_Encoder_State();
        return 1;
    }

    else if ( (Ui_Get_Encoder_State() == ENCODER_ROTATED_LEFT) && (*velocity > 5)){
        (*velocity) -= offset;
        Ui_Clear_Encoder_State();
        return 1;
    }

    return 0;
}