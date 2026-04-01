/********************************************************************************
  * @file   Ui.c
  * @brief  his file contains all the function to control the Ui
  ******************************************************************************/

/*
***************************************************************************
* Includes
***************************************************************************
*/
#include <stdio.h>
#include <string.h>
#include "Ui_defines.h"
#include "Ui_types.h"
#include "ili9341/ili9341.h"
#include "Ui.h"

/*
***************************************************************************
* Global Variables
***************************************************************************
*/

/*  Config Struct   */
static st_UiConfig st_Ui;
/*  Encoder B pressed falg   */
static uint8_t Ui_EncoderB_Pressed = BUTTON_UNPRESSED;
/*  Encoder rotated falg   */
static uint8_t Ui_Encoder_Rotated  = ENCODER_NOT_ROTATED;

/*  Automatic Genetarion of remaining Buttons' pressed flags    */
#define BUTTON(name, pin, port, flag)                            \
    static uint8_t Ui_##name##_Pressed = BUTTON_UNPRESSED; 

FOREACH_BUTTON(BUTTON) 

#undef BUTTON

/*
***************************************************************************
* Private Macros
***************************************************************************
*/

/*  Generate Automatic ISR macro helper */
#define GENERATE_ISR_FUNCTION(name)            \
    void Ui_##name##_ISR_Handler(void){        \
        Ui_##name##_Pressed = BUTTON_PRESSED;  \
    }

/*  Do Not Generate Automatic ISR macro helper */
#define DO_NOT_GENERATE_ISR_FUNCTION(name)     \
    /* No Automatic Generation */

/*
***************************************************************************
* Private Functions
***************************************************************************
*/

static void Draw_Segment(uint16_t x, uint16_t y, char segment, uint16_t color);

static void Ui_Draw_Digit(uint16_t x, uint16_t y, uint8_t digit, uint16_t color);
  
/*
***************************************************************************
* ISR Functions
***************************************************************************
*/

/*  Encoder A Isr    */
void Ui_EncoderA_ISR_Handler() {
    Ui_EncoderA_Pressed = BUTTON_PRESSED;

    Ui_EncoderB_Pressed = st_Ui.Get_GPIOPin(ENCODER_B_PIN, ENCODER_B_PORT);

    if (Ui_EncoderB_Pressed){
        Ui_Encoder_Rotated  = ENCODER_ROTATED_RIGHT;
    }

    else {
        Ui_Encoder_Rotated  = ENCODER_ROTATED_LEFT;
    }
}

/*  Stop Button Isr    */
void Ui_Stop_ISR_Handler(void){
    Ui_Stop_Pressed = st_Ui.Get_GPIOPin(STOPBUTTON_PIN, STOPBUTTON_PORT);
}

/*  Check the Generate Automatic ISR and call the macro helper to generate it   */
#define BUTTON(name, pin, port, flag)           \
    flag##_FUNCTION(name) 

FOREACH_BUTTON(BUTTON) 

#undef BUTTON


/*
***************************************************************************
* Public Functions
***************************************************************************
*/

/***************************** Initialization *****************************/
void Ui_Initialize(st_UiConfig config){
    
    st_Ui = config;                                                                         //Save config 

    st_Ui.Set_GPIOPin(RESETLED_PIN, RESETLED_PORT, LED_OFF);                //Turn off Reset LED
    st_Ui.Set_GPIOPin(RESUMELED_PIN, RESUMELED_PORT, LED_OFF);              //Turn off Resume LED
    st_Ui.Set_GPIOPin(STOPLED_PIN, STOPLED_PORT, LED_OFF);                  //Turn off Stop LED
    st_Ui.Set_GPIOPin(SSR_PIN, SSR_PORT, SSR_OFF);                          //Turn off SSR
    
    st_Ui.Display_Init();                                                                   //Initialize Display

    Ui_Clear_Encoder_State();
    Ui_Clear_Stop_State();
    Ui_Clear_Reset_State();
    Ui_Clear_Resume_State();

    Ui_Intro_Screen();                                                          // Show the welcome message
}

/***************************** State Init *****************************/
void Ui_Intro_Screen(void){
    Ui_Clear_Screen();                                                                      //Clear the screen
    
    st_Ui.Display_DrawText((const char *)"Welcome to Honey Extractor!",               //Writes the welcome message on the screen
                                        Arial_Narrow15x19, 30, 60, BLACK, WHITE);

    st_Ui.Display_DrawText((const char *)"By Paulo Peixoto V0.1.0",                   //Writes the welcome message on the screen
                                        Arial_Narrow15x19, 30, 120, BLACK, WHITE);
}

/***************************** State Manual *****************************/
void Ui_Update_Duty_On_Screen(uint8_t duty){

    char buffer[4];                                                                         // enough for 8-bit integers

    sprintf(buffer, "%d", duty);                                                            // convert number to string

    uint8_t character_number = strlen(buffer);                                                        // get the length of the string
    
    uint8_t center_x = (320 - (character_number * LENGTH) - (character_number - 1) * SPACING) / 2 ;       // calculate the starting x position to center the number
   
    st_Ui.Display_Draw_Rectangle( 125, 60, 195, HEIGHT, WHITE);   // Clear the previous number by drawing a white rectangle over it

    Ui_Draw_Number( center_x, 60, (int) duty, BLACK);                    // Draw the duty cycle number on the screen
    
    st_Ui.Display_DrawText((const char *)"%", Arial_Narrow15x19, 
                    center_x + character_number * LENGTH + (character_number - 1) * SPACING
                                                                , 60, BLACK, WHITE);
}

/***************************** State Auto *****************************/
void Ui_Draw_Gid(void){
    st_Ui.Display_Draw_Horizontal_Line( 0, 165, 360, BLACK);
    st_Ui.Display_Draw_Horizontal_Line( 0, 200, 360, BLACK);
    st_Ui.Display_Draw_Horizontal_Line( 0, 225, 360, BLACK);

    st_Ui.Display_Draw_Vertical_Line( 80, 165, 95, BLACK);
    st_Ui.Display_Draw_Vertical_Line( 160, 165, 95, BLACK);
    st_Ui.Display_Draw_Vertical_Line( 240, 165, 95, BLACK);
    st_Ui.Display_Draw_Vertical_Line( 320, 165, 95, BLACK);
}

void Ui_Clear_Screen(void){
    st_Ui.Display_Draw_Rectangle( 0, 0, 320, 240, WHITE);                                                       //Clear the screen
}

uint8_t Ui_Get_Encoder_State(void){
    return Ui_Encoder_Rotated;                                                              //Returns the state of the encoder rotation
}

void Ui_Draw_Number(uint16_t x, uint16_t y, int number, uint16_t color)
{
    char buffer[12];                     // enough for 32-bit integers
    sprintf(buffer, "%d", number);       // convert number to string

    uint16_t cursor_x = x;

    for(int i = 0; buffer[i] != '\0'; i++)
    {
        uint8_t digit = buffer[i] - '0';

        Ui_Draw_Digit(cursor_x, y, digit, color);

        cursor_x += LENGTH + SPACING;  // spacing between digits
    }
}

#define BUTTON(name, pin, port, flag)                   \
    uint8_t Ui_Get_##name##_State(void){                \
        return Ui_##name##_Pressed;                     \
    }                                                   \
    void Ui_Clear_##name##_State(void) {                \
        Ui_##name##_Pressed = BUTTON_UNPRESSED;         \
    }

FOREACH_BUTTON(BUTTON)

#undef BUTTON

void Ui_Clear_Encoder_State(void){
    Ui_EncoderA_Pressed = BUTTON_UNPRESSED;
    Ui_EncoderB_Pressed = BUTTON_UNPRESSED;
    Ui_Encoder_Rotated  = ENCODER_NOT_ROTATED;
}

void Ui_Set_Pin(uint16_t pin, uint32_t port, uint8_t state){
    st_Ui.Set_GPIOPin(pin, port, state);
}

/*
***************************************************************************
* Private Functions
***************************************************************************
*/

static void Draw_Segment(uint16_t x, uint16_t y, char segment, uint16_t color)
{
    switch(segment)
    {
        case 'A': // Top
            ILI9341_DrawRectangle(x, y, LENGTH, THICKNESS, color);
            break;

        case 'B': // Top Right
            ILI9341_DrawRectangle(x + LENGTH - THICKNESS, y, THICKNESS, HEIGHT/2, color);
            break;

        case 'C': // Bottom Right
            ILI9341_DrawRectangle(x + LENGTH - THICKNESS, y + HEIGHT/2, THICKNESS, HEIGHT/2, color);
            break;

        case 'D': // Bottom
            ILI9341_DrawRectangle(x, y + HEIGHT - THICKNESS, LENGTH, THICKNESS, color);
            break;

        case 'E': // Bottom Left
            ILI9341_DrawRectangle(x, y + HEIGHT/2, THICKNESS, HEIGHT/2, color);
            break;

        case 'F': // Top Left
            ILI9341_DrawRectangle(x, y, THICKNESS, HEIGHT/2, color);
            break;

        case 'G': // Middle
            ILI9341_DrawRectangle(x, y + HEIGHT/2 - THICKNESS/2, LENGTH, THICKNESS, color);
            break;
    }
}

static void Ui_Draw_Digit(uint16_t x, uint16_t y, uint8_t digit, uint16_t color)
{
    Draw_Segment(x,y,'A',WHITE);
    Draw_Segment(x,y,'B',WHITE);
    Draw_Segment(x,y,'C',WHITE);
    Draw_Segment(x,y,'D',WHITE);
    Draw_Segment(x,y,'E',WHITE);
    Draw_Segment(x,y,'F',WHITE);
    Draw_Segment(x,y,'G',WHITE);
    switch(digit)
    {
        case 0:
            Draw_Segment(x,y,'A',color);
            Draw_Segment(x,y,'B',color);
            Draw_Segment(x,y,'C',color);
            Draw_Segment(x,y,'D',color);
            Draw_Segment(x,y,'E',color);
            Draw_Segment(x,y,'F',color);
            break;

        case 1:
            Draw_Segment(x,y,'B',color);
            Draw_Segment(x,y,'C',color);
            break;

        case 2:
            Draw_Segment(x,y,'A',color);
            Draw_Segment(x,y,'B',color);
            Draw_Segment(x,y,'G',color);
            Draw_Segment(x,y,'E',color);
            Draw_Segment(x,y,'D',color);
            break;

        case 3:
            Draw_Segment(x,y,'A',color);
            Draw_Segment(x,y,'B',color);
            Draw_Segment(x,y,'C',color);
            Draw_Segment(x,y,'D',color);
            Draw_Segment(x,y,'G',color);
            break;

        case 4:
            Draw_Segment(x,y,'F',color);
            Draw_Segment(x,y,'G',color);
            Draw_Segment(x,y,'B',color);
            Draw_Segment(x,y,'C',color);
            break;

        case 5:
            Draw_Segment(x,y,'A',color);
            Draw_Segment(x,y,'F',color);
            Draw_Segment(x,y,'G',color);
            Draw_Segment(x,y,'C',color);
            Draw_Segment(x,y,'D',color);
            break;

        case 6:
            Draw_Segment(x,y,'A',color);
            Draw_Segment(x,y,'F',color);
            Draw_Segment(x,y,'G',color);
            Draw_Segment(x,y,'C',color);
            Draw_Segment(x,y,'D',color);
            Draw_Segment(x,y,'E',color);
            break;

        case 7:
            Draw_Segment(x,y,'A',color);
            Draw_Segment(x,y,'B',color);
            Draw_Segment(x,y,'C',color);
            break;

        case 8:
            Draw_Segment(x,y,'A',color);
            Draw_Segment(x,y,'B',color);
            Draw_Segment(x,y,'C',color);
            Draw_Segment(x,y,'D',color);
            Draw_Segment(x,y,'E',color);
            Draw_Segment(x,y,'F',color);
            Draw_Segment(x,y,'G',color);
            break;

        case 9:
            Draw_Segment(x,y,'A',color);
            Draw_Segment(x,y,'B',color);
            Draw_Segment(x,y,'C',color);
            Draw_Segment(x,y,'D',color);
            Draw_Segment(x,y,'F',color);
            Draw_Segment(x,y,'G',color);
            break;
    }
}
