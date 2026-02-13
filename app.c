/* 
 * File:   app.c
 * Author: Hadal Magdy Ahmed
 * Created on May 24, 2025, 10:00 AM
 */

#include "app.h"
#include "MCAL/GPIO/hal_gbio.h"

void app_init(void) {
    ecu_layer_init();
}

/*void get_number_operand(uint8 * num, uint8 * op) {
    ret |= keypad_get_value(&keypad, &value);
    uint8 counter = ZERO_INIT;
    while (value >= 30 && value <= 39) {
        num[counter] = value;
        ret |= keypad_get_value(&keypad, &value);
    }
    if (value < 30 || value < 39) {
        *op = value;
    }
}*/
uint8 value;

int main() {
    app_init();
    while (1) {
        //ret = lcd_8bit_send_char(&_8bit_lcd,'H');
        ret |= keypad_get_value(&keypad, &value);
        //get_number_operand(num, &op);
        return (EXIT_SUCCESS);
    }

}