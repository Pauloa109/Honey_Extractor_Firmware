/********************************************************************************
  * @file   Ui.h
  * @brief  his file contains all the function prototypes for
  *          the Ui.c file
  ******************************************************************************/

#ifndef __UI_H__
#define __UI_H__

/*****************************************************************************/
/** Includes                                                                 */
/*****************************************************************************/

#include "Ui_types.h"

/*****************************************************************************/
/** Defines                                                                  */
/*****************************************************************************/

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

/*****************************************************************************/
/** ISR Functions                                                            */ 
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
void Ui_Speed_Sensor_ISR_Handler(void);

/* ISR Function Declaration */
#define BUTTON(name, pin, port, flag)     \
    void Ui_##name##_ISR_Handler();
FOREACH_BUTTON(BUTTON) 
#undef BUTTON

/*****************************************************************************/
/** Functtion Prototypes                                                     */ 
/*****************************************************************************/

/**
 * @brief Initialize the UI module.
 * 
 * @param[in] config The configuration structure for the UI module
 *
 * @return    None.
 */
void Ui_Initialize(st_UiConfig config);

/**
 * @brief Get the state of the encoder rotation.
 * 
 * @param  None.
 *
 * @return None.
 */
uint8_t Ui_Get_Encoder_State(void);

/**
 * @brief   Clear the state of the encoder rotation.
 * 
 * @param   None.
 *
 * @return  None.
 */
void Ui_Clear_Encoder_State(void);

/**
 * @brief Update the percentage value on the screen.
 * 
 * @param[in]  duty The duty cycle percentage to display
 *
 * @return  None.
 */
void Ui_Update_Highlighted_Text(uint16_t data, const char *text_ptr);

/**
 * @brief   Draw a number on the display.
 * 
 * @param[in]  x       X position of the number
 * @param[in]  y       Y position of the number
 * @param[in]  segment The segment to draw, based on the 7-segment display notation (A-G)
 * @param[in]  color   The color of the segment
 *
 * @return  None.
 */
void Ui_Draw_Number(uint16_t x, uint16_t y, int number, uint16_t color);

/**
 * @brief   Clear the screen by drawing a white rectangle over the entire display.
 * 
 * @param[in]  None.
 *
 * @return  None.
 */
void Ui_Clear_Screen(void);

/**
 * @brief   Draw a grid on the display to visually separate different sections of the UI.
 * 
 * @param[in]  None.
 *
 * @return  None.
 */
void Ui_Draw_Gid(void);

void Ui_Populate_Gid(uint16_t *buffer);

void Ui_Draw_Highlighted_Cell(uint16_t *buffer, uint8_t auto_variable_index);

void Ui_Clear_Grid(void);

/**
 * @brief   Display the introductory screen with a welcome message and author information.
 * 
 * @param[in]  None.
 *
 * @return  None.
 */
void Ui_Intro_Screen(void);

/**
 * @brief   Set the state of a GPIO pin using the function provided in the configuration structure.
 * 
 * @param[in]  pin   The GPIO pin to set
 * @param[in]  port  The port to which the pin belongs
 * @param[in]  state The state to set the pin to
 *
 * @return  None.
 */
void Ui_Set_Pin(uint16_t pin, uint32_t port, uint8_t state);

/**
 * @brief   Get the real velocity of the motor based on the time since the last pulse and the measured velocity.
 * 
 * @param[in]  None.
 *
 * @return  The real velocity of the motor.
 */
double Get_Real_Velocity(void);

/**
 * @brief   Clear the velocity set point by resetting the measured velocity to zero.
 * 
 * @param[in]  None.
 *
 * @return  None.
 */
void Ui_Clear_Velocity_Set_Point(void);

/**
 * @brief   Draw a test message on the display at the specified coordinates.
 * 
 * @param[in]  text     The text to display
 * @param[in]  x        X position of the text
 * @param[in]  y        Y position of the text
 *
 * @return  None.
 */
void Ui_Draw_test(const char* text, uint16_t x, uint16_t y);

/**
 * @brief   Register the elapsed time since the last pulse by incrementing the time_since_last_pulse variable. 
 *          This function should be called periodically to keep track of the time for velocity calculations.
 * @param   None.
 *
 * @return  None.
 */
void Ui_Register_time(void);

/* Get and Clear Functions Declaration */
#define BUTTON(name, pin, port, flag)   \
    uint8_t Ui_Get_##name##_State();    \
    void Ui_Clear_##name##_State();
    
    FOREACH_BUTTON(BUTTON) 
    
#undef BUTTON


#endif /* __UI_H__ */
