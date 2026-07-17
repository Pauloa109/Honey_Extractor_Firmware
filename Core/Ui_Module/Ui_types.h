/********************************************************************************
  * @file   Ui_types.h
  * @brief  This file contains all the types needed in the 
  *         Ui module
  ******************************************************************************/

#ifndef __UI_TYPES_H__
#define __UI_TYPES_H__

/*
***************************************************************************
* Includes
***************************************************************************
*/
#include "stdint.h"

#include "Ui_defines.h"

/*
***************************************************************************
* BUTTON TABLE
***************************************************************************
*/

/* Flag to Generate the Implementation of the ISR Function*/
#define GENERATE_ISR                   1   
/* Flag to NOT Generate the Implementation of the ISR Function*/
#define DO_NOT_GENERATE_ISR            0   

/*
***************************************************************************
* BUTTON TABLE
***************************************************************************
*/
/*FOREACH       (NAME       |   PIN             |   PORT            |   GENERATE ISR IMPLEMENTATION FLAG )       \   */
#define FOREACH_BUTTON(BUTTON)                                                                      \
    BUTTON      (Reset,     RESETBUTTON_PIN,    RESETBUTTON_PORT,   GENERATE_ISR            )       \
    BUTTON      (Stop,      STOPBUTTON_PIN,     STOPBUTTON_PORT,    GENERATE_ISR            )       \
    BUTTON      (Resume,    RESUMEBUTTON_PIN,   RESUMEBUTTON_PORT,  GENERATE_ISR            )       \
    BUTTON      (EncoderA,  ENCODER_A_PIN,      ENCODER_A_PORT,     DO_NOT_GENERATE_ISR     )       \
/*  BUTTON      (EncoderB,  ENCODER_B_PIN,      ENCODER_B_PORT,     GENERATE_ISR            ) */    \
    BUTTON      (EncoderC,  ENCODER_C_PIN,      ENCODER_C_PORT,     GENERATE_ISR            )  

/*
***************************************************************************
* Function types
***************************************************************************
*/

//Type for a function that sets the state of a GPIO pin
typedef void    (*t_GpioPin_Set)                    (uint16_t pin, uint32_t port, uint8_t state); 

//Type for a function that reads the state of a GPIO pin
typedef uint8_t (*t_GpioPin_Read)                   (uint16_t pin, uint32_t port);

//Type for a function that initializes the display
typedef void    (*t_Display_Init)                   (void); 

//Type for a function that draws an horizontal line
typedef void    (*t_Display_Draw_Horizontal_Line)   (uint16_t x, uint16_t y, 
                                                    uint16_t width, uint16_t color);

//Type for a function that draws a vertical line
typedef void    (*t_Display_Draw_Vertical_Line)     (uint16_t x, uint16_t y,
                                                    uint16_t height, uint16_t color);

//Type for a function that draws a rectangle
typedef void    (*t_Display_Draw_Rectangle)         (uint16_t x, uint16_t y, 
                                                    uint16_t width, uint16_t height, uint16_t color);

//Type for a function that draws text
typedef void    (*t_Display_Draw_Text)              (const char* text, const uint8_t *font, 
                                                    uint16_t x, uint16_t y, uint16_t color, uint16_t bgcolor);

/*****************************************************************************/
/** Structt types                                                            */
/*****************************************************************************/

//Configuration struct definition
typedef struct{
    t_GpioPin_Set                       Set_GPIOPin;                    //Leds and Buzzer
    t_GpioPin_Read                      Get_GPIOPin;                    //Movement Butons
    
    t_Display_Init                      Display_Init;
    t_Display_Draw_Horizontal_Line      Display_Draw_Horizontal_Line;
    t_Display_Draw_Vertical_Line        Display_Draw_Vertical_Line;
    t_Display_Draw_Rectangle            Display_Draw_Rectangle;
    t_Display_Draw_Text                 Display_DrawText;
    
} st_UiConfig;

#endif /* __UI_TYPES_H__ */
