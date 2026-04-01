/********************************************************************************
  * @file   Ui_defines.c
  * @brief  This file contains all the defines needed in the 
  *         Ui module
  ******************************************************************************/

#ifndef __UI_DEFINES_H__
#define __UI_DEFINES_H__

/*
***************************************************************************
* PIN DEFINES
***************************************************************************
*/
#define GPIO_PORTA                         0  
#define GPIO_PORTB                         1   
#define GPIO_PORTC                         2   
#define GPIO_PORTD                         3   

#define RESETLED_PIN                       4   
#define RESETLED_PORT                      GPIO_PORTA   
#define RESETBUTTON_PIN                    3
#define RESETBUTTON_PORT                   GPIO_PORTA   

#define STOPLED_PIN                        6   
#define STOPLED_PORT                       GPIO_PORTA 
#define STOPBUTTON_PIN                     5   
#define STOPBUTTON_PORT                    GPIO_PORTA   

#define RESUMELED_PIN                      0   
#define RESUMELED_PORT                     GPIO_PORTB   
#define RESUMEBUTTON_PIN                   7   
#define RESUMEBUTTON_PORT                  GPIO_PORTA   

#define ENCODER_A_PIN                      1   
#define ENCODER_A_PORT                     GPIO_PORTB   

#define ENCODER_B_PIN                      2   
#define ENCODER_B_PORT                     GPIO_PORTB   

#define ENCODER_C_PIN                      13   
#define ENCODER_C_PORT                     GPIO_PORTB   

#define BUZZER_PIN                         2   
#define BUZZER_PORT                        GPIO_PORTA   

#define ZERO_CROSS_PIN                     8   
#define ZERO_CROSS_PORT                    GPIO_PORTA   

#define SSR_PIN                            15   
#define SSR_PORT                           GPIO_PORTB   

/*
***************************************************************************
* BUTTON DEFINES
***************************************************************************
*/
#define GPIO_HIGH                       1   
#define GPIO_LOW                        0   

#define LED_OFF                         GPIO_HIGH  
#define LED_ON                          GPIO_LOW   

#define SSR_OFF                         GPIO_LOW   
#define SSR_ON                          GPIO_HIGH  

#define BUZZER_OFF                      GPIO_LOW   
#define BUZZER_ON                       GPIO_HIGH  

#define BUTTON_PRESSED                  GPIO_LOW   
#define BUTTON_UNPRESSED                GPIO_HIGH  

#define ENCODER_NOT_ROTATED             0
#define ENCODER_ROTATED_LEFT            1
#define ENCODER_ROTATED_RIGHT           2 

/*
***************************************************************************
* SYSTEM DEFINES
***************************************************************************
*/

#define LENGTH      (   30  ) 
#define HEIGHT      (   50  ) 
#define THICKNESS   (   10  )
#define SPACING     (   10  )

#endif /* __UI_DEFINES_H__ */