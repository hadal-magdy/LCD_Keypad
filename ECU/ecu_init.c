/* 
 * File:   ecu_init.c
 * Author: Hadal Magdy Ahmed
 *
 * Created on June 5, 2025, 6:45 PM
 */
#include "ecu_init.h"
keypad_t keypad = {
    .keypad_rows[0].direction = GPIO_OUTPUT,
    .keypad_rows[0].logic = GPIO_LOW,
    .keypad_rows[0].port = GPIO_PORTC_INDEX,
    .keypad_rows[0].pin = GPIO_PIN0,
    .keypad_rows[1].direction = GPIO_OUTPUT,
    .keypad_rows[1].logic = GPIO_LOW,
    .keypad_rows[1].port = GPIO_PORTC_INDEX,
    .keypad_rows[1].pin = GPIO_PIN1,
    .keypad_rows[2].direction = GPIO_OUTPUT,
    .keypad_rows[2].logic = GPIO_LOW,
    .keypad_rows[2].port = GPIO_PORTC_INDEX,
    .keypad_rows[2].pin = GPIO_PIN2,
    .keypad_rows[3].direction = GPIO_OUTPUT,
    .keypad_rows[3].logic = GPIO_LOW,
    .keypad_rows[3].port = GPIO_PORTC_INDEX,
    .keypad_rows[3].pin = GPIO_PIN3,
    .keypad_cols[0].direction = GPIO_INPUT,
    .keypad_cols[0].logic = GPIO_LOW,
    .keypad_cols[0].port = GPIO_PORTC_INDEX,
    .keypad_cols[0].pin = GPIO_PIN4,
    .keypad_cols[1].direction = GPIO_INPUT,
    .keypad_cols[1].logic = GPIO_LOW,
    .keypad_cols[1].port = GPIO_PORTC_INDEX,
    .keypad_cols[1].pin = GPIO_PIN5,
    .keypad_cols[2].direction = GPIO_INPUT,
    .keypad_cols[2].logic = GPIO_LOW,
    .keypad_cols[2].port = GPIO_PORTC_INDEX,
    .keypad_cols[2].pin = GPIO_PIN6,
    .keypad_cols[3].direction = GPIO_INPUT,
    .keypad_cols[3].logic = GPIO_LOW,
    .keypad_cols[3].port = GPIO_PORTC_INDEX,
    .keypad_cols[3].pin = GPIO_PIN7
};

/*chr_lcd_4bit_t _4bit_lcd = {
    .lcd_rs.direction = GPIO_OUTPUT,
    .lcd_rs.logic = GPIO_LOW,
    .lcd_rs.port = GPIO_PORTD_INDEX,
    .lcd_rs.pin = GPIO_PIN0,
    .lcd_en.direction = GPIO_OUTPUT,
    .lcd_en.logic = GPIO_LOW,
    .lcd_en.port = GPIO_PORTD_INDEX,
    .lcd_en.pin = GPIO_PIN1,
    .lcd_data[0].direction = GPIO_OUTPUT,
    .lcd_data[0].logic = GPIO_LOW,
    .lcd_data[0].port = GPIO_PORTA_INDEX,
    .lcd_data[0].pin = GPIO_PIN0,
    .lcd_data[1].direction = GPIO_OUTPUT,
    .lcd_data[1].logic = GPIO_LOW,
    .lcd_data[1].port = GPIO_PORTA_INDEX,
    .lcd_data[1].pin = GPIO_PIN1,
    .lcd_data[2].direction = GPIO_OUTPUT,
    .lcd_data[2].logic = GPIO_LOW,
    .lcd_data[2].port = GPIO_PORTA_INDEX,
    .lcd_data[2].pin = GPIO_PIN2,
    .lcd_data[3].direction = GPIO_OUTPUT,
    .lcd_data[3].logic = GPIO_LOW,
    .lcd_data[3].port = GPIO_PORTA_INDEX,
    .lcd_data[3].pin = GPIO_PIN3
};*/

/*chr_lcd_8bit_t _8bit_lcd = {
    .lcd_rs.direction = GPIO_OUTPUT,
    .lcd_rs.logic = GPIO_LOW,
    .lcd_rs.port = GPIO_PORTD_INDEX,
    .lcd_rs.pin = GPIO_PIN2,
    .lcd_en.direction = GPIO_OUTPUT,
    .lcd_en.logic = GPIO_LOW,
    .lcd_en.port = GPIO_PORTD_INDEX,
    .lcd_en.pin = GPIO_PIN3,
    .lcd_data[0].direction = GPIO_OUTPUT,
    .lcd_data[0].logic = GPIO_LOW,
    .lcd_data[0].port = GPIO_PORTC_INDEX,
    .lcd_data[0].pin = GPIO_PIN0,
    .lcd_data[1].direction = GPIO_OUTPUT,
    .lcd_data[1].logic = GPIO_LOW,
    .lcd_data[1].port = GPIO_PORTC_INDEX,
    .lcd_data[1].pin = GPIO_PIN1,
    .lcd_data[2].direction = GPIO_OUTPUT,
    .lcd_data[2].logic = GPIO_LOW,
    .lcd_data[2].port = GPIO_PORTC_INDEX,
    .lcd_data[2].pin = GPIO_PIN2,
    .lcd_data[3].direction = GPIO_OUTPUT,
    .lcd_data[3].logic = GPIO_LOW,
    .lcd_data[3].port = GPIO_PORTC_INDEX,
    .lcd_data[3].pin = GPIO_PIN3,
    .lcd_data[4].direction = GPIO_OUTPUT,
    .lcd_data[4].logic = GPIO_LOW,
    .lcd_data[4].port = GPIO_PORTC_INDEX,
    .lcd_data[4].pin = GPIO_PIN4,
    .lcd_data[5].direction = GPIO_OUTPUT,
    .lcd_data[5].logic = GPIO_LOW,
    .lcd_data[5].port = GPIO_PORTC_INDEX,
    .lcd_data[5].pin = GPIO_PIN5,
    .lcd_data[6].direction = GPIO_OUTPUT,
    .lcd_data[6].logic = GPIO_LOW,
    .lcd_data[6].port = GPIO_PORTC_INDEX,
    .lcd_data[6].pin = GPIO_PIN6,
    .lcd_data[7].direction = GPIO_OUTPUT,
    .lcd_data[7].logic = GPIO_LOW,
    .lcd_data[7].port = GPIO_PORTC_INDEX,
    .lcd_data[7].pin = GPIO_PIN7
};*/
Std_ReturnType ret;

void ecu_layer_init(void) {
    ret = keypad_init(&keypad);
    //ret = lcd_8bit_initialize(&_8bit_lcd);
}