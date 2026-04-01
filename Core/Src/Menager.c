/********************************************************************************
  * @file   Menager.c
  * @brief  his file contains all the function to connect the modules to the 
  * Hardware
  ******************************************************************************/


/*
***************************************************************************
* Includes
***************************************************************************
*/
#include "Menager.h"
#include "../Fsm_Module/fsm.h"
#include "../Ui_Module/Ui.h"
#include "../Ui_Module/ili9341/ili9341.h"

#include "tim.h"
#include "gpio.h"
#include "stm32f1xx_hal_tim.h"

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

/*
***************************************************************************
* Private Functtion 
***************************************************************************
*/ 
static void Set_GpioPin(uint16_t pin, uint32_t port, uint8_t state){
  unsigned long offset = GPIOB_BASE - GPIOA_BASE;

  GPIO_TypeDef *port_ptr;

  port_ptr = (GPIO_TypeDef *)(GPIOA_BASE + offset * port);

  HAL_GPIO_WritePin(port_ptr, 1 << pin, (GPIO_PinState)state);
}

static uint8_t Get_GpioPin(uint16_t pin, uint32_t port){
  unsigned long offset = GPIOB_BASE - GPIOA_BASE;

  GPIO_TypeDef *port_ptr;

  port_ptr = (GPIO_TypeDef *)(GPIOA_BASE + offset * port);

  return HAL_GPIO_ReadPin(port_ptr, 1 << pin);
}

/*
***************************************************************************
* Public Functtion 
***************************************************************************
*/  
void Menager_Initalize(void){
  
  //Initiates all the config structs
  st_UiConfig st_ui_config;

  st_ui_config.Set_GPIOPin =                    Set_GpioPin;
  st_ui_config.Get_GPIOPin =                    Get_GpioPin;
  st_ui_config.Display_Draw_Horizontal_Line =   ILI9341_DrawHLine;
  st_ui_config.Display_Draw_Vertical_Line =     ILI9341_DrawVLine;
  st_ui_config.Display_Draw_Rectangle =         ILI9341_DrawRectangle;
  st_ui_config.Display_DrawText =               ILI9341_DrawText;
  st_ui_config.Display_Init =                   ILI9341_Init;

  Ui_Initialize(st_ui_config);
 
  FSM_Initialize();

  HAL_TIM_Base_Start_IT(&htim1);
}

void Menager_Loop(void){
  FSM_EncodeFSM();
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
  if (GPIO_Pin == RESET_BUTTON_PIN_Pin){
    Ui_Reset_ISR_Handler();
  }
  else if (GPIO_Pin == STOP_BUTTON_PIN_Pin){
    Ui_Stop_ISR_Handler();
  }
  else if (GPIO_Pin == RESUME_BUTTON_PIN_Pin){
    Ui_Resume_ISR_Handler();
  }
  else if (GPIO_Pin == ENCODER_A_Pin){
     Ui_EncoderA_ISR_Handler();
  }
 /* else if (GPIO_Pin == ENCODER_B_Pin){
    Ui_EncoderB_ISR_Handler();
  }*/
  else if (GPIO_Pin == ENCODER_C_Pin){
    Ui_EncoderC_ISR_Handler();
  }
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
    if (htim->Instance == TIM1) {
        FSM_Period_Elapsed();
    }
}