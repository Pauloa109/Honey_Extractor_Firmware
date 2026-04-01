/********************************************************************************
  * @file   Ui.h
  * @brief  his file contains all the function prototypes for
  *          the Ui.c file
  ******************************************************************************/

#ifndef __UI_H__
#define __UI_H__

/*
***************************************************************************
* Includes
***************************************************************************
*/

#include "Ui_types.h"

/*
***************************************************************************
* Defines
***************************************************************************
*/

#define BURST_MAX_SIZE 			500
#define BLACK      				0x0000
#define NAVY        			0x000F
#define DARKGREEN   			0x03E0
#define DARKCYAN    			0x03EF
#define MAROON      			0x7800
#define PURPLE      			0x780F
#define OLIVE       			0x7BE0
#define LIGHTGREY   			0xC618
#define DARKGREY    			0x7BEF
#define BLUE        			0x001F
#define GREEN       			0x07E0
#define CYAN        			0x07FF
#define RED         			0xF800
#define MAGENTA     			0xF81F
#define YELLOW      			0xFFE0
#define WHITE       			0xFFFF
#define ORANGE      			0xFD20
#define GREENYELLOW 			0xAFE5
#define PINK        			0xF81F

/*
***************************************************************************
* ISR Functions 
***************************************************************************
*/

/*
***************************************************************************
* Structt types
***************************************************************************
*/

//Configuration struct definition
typedef struct{
    t_GpioPin_Set                       Set_GPIOPin;                    //Leds and Buzzer
    t_GpioPin_Read                      Get_GPIOPin;                    //Movement Butons
    
    t_Display_Init                      Display_Init;
    t_Display_Draw_Horizontal_Line      Display_Draw_Horizontal_Line;
    t_Display_Draw_Vertical_Line        Display_Draw_Vertical_Line;
    t_Display_Draw_Rectangle            Display_Draw_Rectangle;
    t_Display_Draw_Text                 Display_DrawText;
    
}st_UiConfig;

/*
***************************************************************************
* Functtion Prototypes
***************************************************************************
*/

void Ui_Initialize(st_UiConfig config);

uint8_t Ui_Get_Encoder_State(void);

uint8_t Get_Encoder_State(void);

void Ui_Clear_Encoder_State(void);

void Ui_Update_Duty_On_Screen(uint8_t duty);

void Ui_Draw_Number(uint16_t x, uint16_t y, int number, uint16_t color);

void Ui_Clear_Screen(void);

void Ui_Draw_Gid(void);

void Ui_Intro_Screen(void);

void Ui_Set_Pin(uint16_t pin, uint32_t port, uint8_t state);

#endif /* __UI_H__ */