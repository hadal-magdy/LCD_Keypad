/* 
 * File:   ecu_lcd.h
 * Author: Hadal Magdy Ahmed
 *
 * Created on June 9, 2025, 7:59 PM
 */

#ifndef ECU_LCD_H
#define	ECU_LCD_H

/*Section : Includes*/
#include "ecu_lcd_cnfg.h"
#include "../../MCAL/GPIO/hal_gbio.h"
/*Section : Macro Declarations*/

#define ROW1    1
#define ROW2    2
#define ROW3    3
#define ROW4    4

#define _LCD_8BIT_MODE_2_LINE   0x38
#define _LCD_4BIT_MODE_2_LINE   0x28

#define _LCD_CGRAM_START        0X40
#define _LCD_DDRAM_START        0X80

#define _LCD_CLEAR              0x01
#define _LCD_RETURN_HOME        0x02

#define _LCD_ENTRY_MODE_DEC_SHIFT_OFF               0X04
#define _LCD_ENTRY_MODE_DEC_SHIFT_ON                0X05
#define _LCD_ENTRY_MODE_INC_SHIFT_OFF               0X06
#define _LCD_ENTRY_MODE_INC_SHIFT_ON                0X07

#define _LCD_CURSOR_MOVE_SHIFT_LEFT                 0X10
#define _LCD_CURSOR_MOVE_SHIFT_RIGHT                0X14
#define _LCD_DISPLAY_SHIFT_LEFT                     0X18
#define _LCD_DISPLAY_SHIFT_RIGHT                    0X1C

#define _LCD_DISPLAY_ON_UNDERLINE_OFF_CURSOR_OFF    0x0C
#define _LCD_DISPLAY_ON_UNDERLINE_OFF_CURSOR_ON     0x0D
#define _LCD_DISPLAY_ON_UNDERLINE_ON_CURSOR_OFF     0x0E
#define _LCD_DISPLAY_ON_UNDERLINE_ON_CURSOR_ON      0x0F
#define _LCD_DISPLAY_OFF_CURSOR_OFF                 0x08

/*Section : Macro Functions Declarations*/

/*Section : Data Type Declarations*/
typedef struct {
    pin_config_t lcd_rs;
    pin_config_t lcd_en;
    pin_config_t lcd_data[4];
} chr_lcd_4bit_t;

typedef struct {
    pin_config_t lcd_rs;
    pin_config_t lcd_en;
    pin_config_t lcd_data[8];
} chr_lcd_8bit_t;
/*Section : Function Declarations*/
/**********4bit**********/
Std_ReturnType lcd_4bit_initialize(const chr_lcd_4bit_t * lcd);
Std_ReturnType lcd_4bit_send_command(const chr_lcd_4bit_t * lcd, uint8 command);
Std_ReturnType lcd_4bit_send_char(const chr_lcd_4bit_t * lcd, uint8 data);
Std_ReturnType lcd_4bit_send_char_pos(const chr_lcd_4bit_t * lcd, uint8 row, uint8 col, uint8 data);
Std_ReturnType lcd_4bit_send_string(const chr_lcd_4bit_t * lcd, uint8 * str);
Std_ReturnType lcd_4bit_send_string_pos(const chr_lcd_4bit_t * lcd, uint8 row, uint8 col, uint8 * str);
Std_ReturnType lcd_4bit_send_custom_char(const chr_lcd_4bit_t * lcd, uint8 row, uint8 col, uint8 _char[], uint8 mem_pos);

/**********8bit**********/
Std_ReturnType lcd_8bit_initialize(const chr_lcd_8bit_t * lcd);
Std_ReturnType lcd_8bit_send_command(const chr_lcd_8bit_t * lcd, uint8 command);
Std_ReturnType lcd_8bit_send_char(const chr_lcd_8bit_t * lcd, uint8 data);
Std_ReturnType lcd_8bit_send_char_pos(const chr_lcd_8bit_t * lcd, uint8 row, uint8 col, uint8 data);
Std_ReturnType lcd_8bit_send_string(const chr_lcd_8bit_t * lcd, uint8 * str);
Std_ReturnType lcd_8bit_send_string_pos(const chr_lcd_8bit_t * lcd, uint8 row, uint8 col, uint8 * str);
Std_ReturnType lcd_8bit_send_custom_char(const chr_lcd_8bit_t * lcd, uint8 row, uint8 col, uint8 _char[], uint8 mem_pos);

/*****numbers to string*****/
Std_ReturnType convert_uint8_to_string(uint8 value, uint8 * str);
Std_ReturnType convert_uint16_to_string(uint16 value, uint8 * str);
Std_ReturnType convert_uint32_to_string(uint32 value, uint8 * str);
/*****helper functions*****/
static Std_ReturnType lcd_send_4bits(const chr_lcd_4bit_t * lcd, uint8 _data_command);

static Std_ReturnType lcd_4bit_send_enable(const chr_lcd_4bit_t * lcd);
static Std_ReturnType lcd_8bit_send_enable(const chr_lcd_8bit_t * lcd);

static Std_ReturnType lcd_4bit_set_cursor(const chr_lcd_4bit_t * lcd, uint8 row, uint8 col);
static Std_ReturnType lcd_8bit_set_cursor(const chr_lcd_8bit_t * lcd, uint8 row, uint8 col);

#endif	/* ECU_LCD_H */

