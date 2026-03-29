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
/*FOREACH       (EncoderB,      ENCODER_B_PIN,          ENCODER_B_PORT) \*/
#define FOREACH_BUTTON                                                       \
    BUTTON      (Reset,         RESETBUTTON_PIN,        RESETBUTTON_PORT)    \
    BUTTON      (Stop,          STOPBUTTON_PIN,         STOPBUTTON_PORT)     \
    BUTTON      (Resume,        RESUMEBUTTON_PIN,       RESUMEBUTTON_PORT) 

/*
***************************************************************************
* ISR Functions 
***************************************************************************
*/
#define BUTTON(name, pin, port)     \
    void Ui_##name##_ISR_Handler(); 
FOREACH_BUTTON
#undef BUTTON

/*
***************************************************************************
* Global Variables
***************************************************************************
*/

#define BUTTON(name, pin, port)     \
    uint8_t Ui_Get##name##State();  \
    void Ui_Clear##name##State();
FOREACH_BUTTON
#undef BUTTON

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

#endif /* __UI_TYPES_H__ */