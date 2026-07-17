/********************************************************************************
  * @file   Ui.c
  * @brief  his file contains all the function to control the Ui
  ******************************************************************************/


/*****************************************************************************/
/** Includes                                                                 */
/*****************************************************************************/
#include <stdio.h>
#include <string.h>
#include "Ui_defines.h"
#include "Ui_types.h"
#include "ili9341/ili9341.h"
#include "tim.h"
#include "Ui.h"

/*****************************************************************************/
/** Global Defines                                                           */
/*****************************************************************************/

/* Yline positions in the state auto grid. */
#define FIRST_HLINE_Y_POSITION  (160)
#define SECOND_HLINE_Y_POSITION (200)

/* Xline positions in the state auto grid. */
#define FIRST_VLINE_X_POSITION  (80)
#define SECOND_VLINE_X_POSITION (160)
#define THIRD_VLINE_X_POSITION  (240)

/* Yline length in the state auto grid. */
#define VLINE_LENGTH            (ILI9341_SCREEN_HEIGHT - FIRST_HLINE_Y_POSITION)

/* Offset in the state auto grid. */
#define OFFESET_X               (7)
#define OFFESET_Y               (10)

/* Character Ypositions in the state auto grid. */
#define YORIGIN_FIRST_ROW       (FIRST_HLINE_Y_POSITION + OFFESET_Y)
#define YORIGIN_SECOND_ROW      (SECOND_HLINE_Y_POSITION + OFFESET_Y)

/* Character Xpositions in the state auto grid. */
#define XORIGIN_FIRST_COLUMN    (OFFESET_X)
#define XORIGIN_SECOND_COLUMN   (FIRST_VLINE_X_POSITION + OFFESET_X)
#define XORIGIN_THIRD_COLUMN    (SECOND_VLINE_X_POSITION + OFFESET_X)
#define XORIGIN_FOURTH_COLUMN   (THIRD_VLINE_X_POSITION + OFFESET_X)


#define HIGHLIGHTED_CELL_LENGTH  (SECOND_VLINE_X_POSITION - FIRST_VLINE_X_POSITION)
#define HIGHLIGHTED_CELL_WIDTH   (SECOND_HLINE_Y_POSITION - FIRST_HLINE_Y_POSITION)
/*****************************************************************************/
/** Global Variables                                                         */
/*****************************************************************************/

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

static double measured_velocity = 0.0;

static uint32_t time_since_last_pulse = 0;

/*****************************************************************************/
/** Private Macros                                                           */
/*****************************************************************************/

/*  Generate Automatic ISR macro helper */
#define GENERATE_ISR_FUNCTION(name)            \
    void Ui_##name##_ISR_Handler(void){        \
        Ui_##name##_Pressed = BUTTON_PRESSED;  \
    }
/*  Do Not Generate Automatic ISR macro helper */
#define DO_NOT_GENERATE_ISR_FUNCTION(name)     \
    /* No Automatic Generation */

/*****************************************************************************/
/** Private Functions Prototypes                                             */
/*****************************************************************************/

/**
 * @brief   Draw a segment on the display.
 * 
 * @param[in]  x     X position of the segment
 * @param[in]  y         y position of the segment
 * @param[in]  segment   The segment to draw, based on the 7-segment display notation (A-G)
 * @param[in]  color     The color of the segment
 *
 * @return  None.
 */
static void Draw_Segment(uint16_t x, uint16_t y, char segment, uint16_t color);

/**
 * @brief   Draw a digit on the display.
 * 
 * @param[in]  x        X position of the digit
 * @param[in]  y        Y position of the digit
 * @param[in]  digit    The digit to draw
 * @param[in]  color    The color of the digit
 *
 * @return  None.
 */
static void Ui_Draw_Digit(uint16_t x, uint16_t y, uint8_t digit, uint16_t color);
  
/*****************************************************************************/
/** ISR Functions                                                            */
/*****************************************************************************/

/* Auto generate ISR functions for each button. */
#define BUTTON(NAME, PIN, PORT, FLAG)  \
    FLAG##_FUNCTION(NAME) 
FOREACH_BUTTON(BUTTON) 

/* Encoder A ISR. */
void Ui_EncoderA_ISR_Handler() 
{
    Ui_EncoderA_Pressed = BUTTON_PRESSED;
    Ui_EncoderB_Pressed = st_Ui.Get_GPIOPin(ENCODER_B_PIN, ENCODER_B_PORT);

    if (Ui_EncoderB_Pressed)
    {
        Ui_Encoder_Rotated  = ENCODER_ROTATED_LEFT;
    }

    else 
    {
        Ui_Encoder_Rotated  = ENCODER_ROTATED_RIGHT;
    }
}


/* Speed sensor ISR. */
void Ui_Speed_Sensor_ISR_Handler(void)
{
    uint32_t ticks = __HAL_TIM_GET_COUNTER(&htim2);
    const double timestep = 0.0005;

    if (ticks == 0)
    {
        ticks = 1;   
    }

    measured_velocity = (60.0) / (ticks * timestep);

    __HAL_TIM_SET_COUNTER(&htim2, 0);
}

/*****************************************************************************/
/** Public Functions                                                         */
/*****************************************************************************/
void Ui_Initialize(st_UiConfig config)
{
    st_Ui = config;                                                            //Save config 

    st_Ui.Set_GPIOPin(RESETLED_PIN, RESETLED_PORT, LED_ON);   //Turn off Reset LED
    st_Ui.Set_GPIOPin(RESUMELED_PIN, RESUMELED_PORT, LED_ON); //Turn off Resume LED
    st_Ui.Set_GPIOPin(STOPLED_PIN, STOPLED_PORT, LED_ON);     //Turn off Stop LED
    
    st_Ui.Display_Init();                                                      //Initialize Display

    Ui_Clear_Encoder_State();
    Ui_Clear_Stop_State();
    Ui_Clear_Reset_State();
    Ui_Clear_Resume_State();
    Ui_Clear_EncoderC_State();
    Ui_Intro_Screen();                                                         // Show the welcome message
}

void Ui_Intro_Screen(void)
{
    Ui_Clear_Screen();                                                         //Clear the screen
    st_Ui.Display_DrawText((const char *)"Welcome to Honey Extractor!",   //Writes the welcome message on the screen
                                        Arial_Narrow15x19, 30, 
                                        60, BLACK, WHITE);
    st_Ui.Display_DrawText((const char *)"By Paulo Peixoto V0.1.0",       //Writes the welcome message on the screen
                                        Arial_Narrow15x19, 30, 
                                        120, BLACK, WHITE);
}

void Ui_Update_Highlighted_Text(uint16_t data, const char *text_ptr)
{
    char buffer[6];                                                              
    sprintf(buffer, "%u", data);                                                      // convert number to string

    uint8_t character_number = strlen(buffer);                                              // get the length of the string
    
    uint8_t center_x = (ILI9341_SCREEN_WIDTH - (character_number * LENGTH) - (character_number - 1) * SPACING) / 2 ; // calculate the starting x position to center the number
   
    st_Ui.Display_Draw_Rectangle( 10, 60, 320, HEIGHT, WHITE);   // Clear the previous number by drawing a white rectangle over it

    Ui_Draw_Number( center_x, 60, (int) data, BLACK);             // Draw the percentage cycle number on the screen
    
    st_Ui.Display_DrawText((text_ptr), Arial_Narrow15x19, 
                    center_x + character_number * LENGTH + (character_number - 1) * SPACING
                                                                , 60, BLACK, WHITE);
}

void Ui_Draw_Gid(void)
{
    st_Ui.Display_Draw_Horizontal_Line( 0, FIRST_HLINE_Y_POSITION, ILI9341_SCREEN_WIDTH, BLACK);
    st_Ui.Display_Draw_Horizontal_Line( 0, SECOND_HLINE_Y_POSITION, ILI9341_SCREEN_WIDTH, BLACK);

    st_Ui.Display_Draw_Vertical_Line  ( FIRST_VLINE_X_POSITION, FIRST_HLINE_Y_POSITION, VLINE_LENGTH, BLACK);
    st_Ui.Display_Draw_Vertical_Line  ( SECOND_VLINE_X_POSITION, FIRST_HLINE_Y_POSITION, VLINE_LENGTH, BLACK);
    st_Ui.Display_Draw_Vertical_Line  ( THIRD_VLINE_X_POSITION, FIRST_HLINE_Y_POSITION, VLINE_LENGTH, BLACK);

}

void Ui_Populate_Gid(uint16_t *buffer)
{
    char string[12];                             

    sprintf(string, "%u min", buffer[0]);               // convert number to string
    st_Ui.Display_DrawText((const char *)string, Arial_Narrow15x19, XORIGIN_FIRST_COLUMN, YORIGIN_FIRST_ROW, BLACK, WHITE);
    sprintf(string, "%u min", buffer[1]);               // convert number to string
    st_Ui.Display_DrawText((const char *)string, Arial_Narrow15x19, XORIGIN_SECOND_COLUMN, YORIGIN_FIRST_ROW, BLACK, WHITE);
    sprintf(string, "%u min", buffer[2]);               // convert number to string
    st_Ui.Display_DrawText((const char *)string, Arial_Narrow15x19, XORIGIN_THIRD_COLUMN, YORIGIN_FIRST_ROW, BLACK, WHITE);
    sprintf(string, "%u min", buffer[3]);               // convert number to string
    st_Ui.Display_DrawText((const char *)string, Arial_Narrow15x19, XORIGIN_FOURTH_COLUMN, YORIGIN_FIRST_ROW, BLACK, WHITE);


    sprintf(string, "%uRPM", buffer[4]);               // convert number to string
    st_Ui.Display_DrawText((const char *)string, Arial_Narrow15x19, XORIGIN_FIRST_COLUMN, YORIGIN_SECOND_ROW, BLACK, WHITE);
    sprintf(string, "%uRPM", buffer[5]);               // convert number to string
    st_Ui.Display_DrawText((const char *)string, Arial_Narrow15x19, XORIGIN_SECOND_COLUMN, YORIGIN_SECOND_ROW, BLACK, WHITE);
    sprintf(string, "%uRPM", buffer[6]);               // convert number to string
    st_Ui.Display_DrawText((const char *)string, Arial_Narrow15x19, XORIGIN_THIRD_COLUMN, YORIGIN_SECOND_ROW, BLACK, WHITE);
    sprintf(string, "%uRPM", buffer[7]);               // convert number to string
    st_Ui.Display_DrawText((const char *)string, Arial_Narrow15x19, XORIGIN_FOURTH_COLUMN, YORIGIN_SECOND_ROW, BLACK, WHITE);
}

void Ui_Draw_Highlighted_Cell(uint16_t *buffer, uint8_t auto_variable_index)
{
    uint16_t x = 0;
    uint16_t y = 0;

    char string[12];  

    switch (auto_variable_index)
    {
        case 0:
            x = 0 ;
            y = FIRST_HLINE_Y_POSITION;
            break;
        case 1:
            x = FIRST_VLINE_X_POSITION ;
            y = FIRST_HLINE_Y_POSITION ;
            break;
        case 2:
            x = SECOND_VLINE_X_POSITION ;
            y = FIRST_HLINE_Y_POSITION ;
            break;
        case 3:
            x = THIRD_VLINE_X_POSITION ;
            y = FIRST_HLINE_Y_POSITION ;
            break;
        case 4:
            x = 0 ;
            y = SECOND_HLINE_Y_POSITION ;
            break;
        case 5:
            x = FIRST_VLINE_X_POSITION ;
            y = SECOND_HLINE_Y_POSITION ;
            break;
        case 6:
            x = SECOND_VLINE_X_POSITION ;
            y = SECOND_HLINE_Y_POSITION ;
            break;
        case 7:
            x = THIRD_VLINE_X_POSITION ;
            y = SECOND_HLINE_Y_POSITION ;
            break;    
    }

    st_Ui.Display_Draw_Rectangle(x, y, HIGHLIGHTED_CELL_LENGTH, HIGHLIGHTED_CELL_WIDTH, RED);

    if (auto_variable_index <= 3)
    {
        sprintf(string, "%d min", buffer[auto_variable_index]);               // convert number to string
    }

    else
    {
        sprintf(string, "%d RPM", buffer[auto_variable_index]);               // convert number to string
    }

    st_Ui.Display_DrawText((const char *)string, Arial_Narrow15x19, x + OFFESET_X, y + OFFESET_Y, WHITE, RED);
}

void Ui_Clear_Grid(void)
{
    st_Ui.Display_Draw_Rectangle(0, FIRST_HLINE_Y_POSITION, ILI9341_SCREEN_WIDTH, VLINE_LENGTH, WHITE);
}

void Ui_Clear_Screen(void)
{
    st_Ui.Display_Draw_Rectangle( 0, 0, ILI9341_SCREEN_WIDTH, ILI9341_SCREEN_HEIGHT, WHITE);  
}

uint8_t Ui_Get_Encoder_State(void)
{
    return Ui_Encoder_Rotated;                                                              //Returns the state of the encoder rotation
}

void Ui_Draw_Number(uint16_t x, uint16_t y, int number, uint16_t color)
{
    char buffer[12];                                    // enough for 32-bit integers
    uint16_t cursor_x = x;

    sprintf(buffer, "%u", number);                      // convert number to string

    for(int i = 0; buffer[i] != '\0'; i++)
    {
        uint8_t digit = buffer[i] - '0';
        Ui_Draw_Digit(cursor_x, y, digit, color);
        cursor_x += LENGTH + SPACING;                   // spacing between digits
    }
}

void Ui_Clear_Encoder_State(void)
{
    Ui_EncoderA_Pressed = BUTTON_UNPRESSED;
    Ui_EncoderB_Pressed = BUTTON_UNPRESSED;
    Ui_Encoder_Rotated  = ENCODER_NOT_ROTATED;
}

void Ui_Set_Pin(uint16_t pin, uint32_t port, uint8_t state){
    st_Ui.Set_GPIOPin(pin, port, state);
}

double Get_Real_Velocity(void)
{
    // Se ficou muito tempo sem pulso → motor parado
    if (time_since_last_pulse > 100) // ajusta (ex: ~1s)
    {
        return 0;
    }
    time_since_last_pulse = 0; // reset timer
    
    return measured_velocity;
}

void Ui_Clear_Velocity_Set_Point(void)
{
    measured_velocity = 0;
}

void Ui_Draw_test(const char* text, uint16_t x, uint16_t y)
{
    st_Ui.Display_DrawText(text, Arial_Narrow15x19, x, y, BLACK, WHITE);
}

void Ui_Register_time()
{
    time_since_last_pulse++;
}

#undef BUTTON
#define BUTTON(name, pin, port, flag)                   \
    uint8_t Ui_Get_##name##_State(void){                \
        return Ui_##name##_Pressed;                     \
    }                                                   \
    void Ui_Clear_##name##_State(void) {                \
        Ui_##name##_Pressed = BUTTON_UNPRESSED;         \
    }
FOREACH_BUTTON(BUTTON)

/*****************************************************************************/
/** Private Functions                                                        */              
/*****************************************************************************/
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
