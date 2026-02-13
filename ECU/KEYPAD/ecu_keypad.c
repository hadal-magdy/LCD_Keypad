/* 
 * File:   ecu_keypad.c
 * Author: Hadal Magdy Ahmed
 *
 * Created on June 5, 2025, 6:40 PM
 */
#include "ecu_keypad.h"

uint8 keypad_values[ECU_KEYPAD_ROWS_NUMBER][ECU_KEYPAD_COLUMNS_NUMBER] = {
    {'7', '8', '9', '/'},
    {'4', '5', '6', '*'},
    {'1', '2', '3', '-'},
    {'#', '0', '=', '+'}
};

Std_ReturnType keypad_init(const keypad_t * keypad) {
    Std_ReturnType ret = E_OK;
    if (NULL == keypad) {
        ret = E_NOT_OK;
    } else {
        for (uint8 l_row_index = ZERO_INIT; l_row_index < ECU_KEYPAD_ROWS_NUMBER; l_row_index++) {
            ret |= gbio_pin_init(&keypad->keypad_rows[l_row_index]);
        }

        for (uint8 l_col_index = ZERO_INIT; l_col_index < ECU_KEYPAD_ROWS_NUMBER; l_col_index++) {
            ret |= gbio_pin_direction_init(&keypad->keypad_cols[l_col_index]);
        }

    }
    return ret;
}

Std_ReturnType keypad_get_value(const keypad_t * keypad, uint8 * value) {
    Std_ReturnType ret = E_OK;
    uint8 l_logic;

    if (NULL == keypad) {
        ret = E_NOT_OK;
    } else {
        for (uint8 l_row_index = ZERO_INIT; l_row_index < ECU_KEYPAD_ROWS_NUMBER; l_row_index++) {
            for (uint8 i = ZERO_INIT; i < ECU_KEYPAD_ROWS_NUMBER; i++) {
                ret = gbio_pin_write_logic(&(keypad->keypad_rows[i]), GPIO_LOW);
            }
            ret = gbio_pin_write_logic(&(keypad->keypad_rows[l_row_index]), GPIO_HIGH);
            
            for (uint8 l_col_index = ZERO_INIT; l_col_index < ECU_KEYPAD_ROWS_NUMBER; l_col_index++) {
                ret = gbio_pin_read_logic(&(keypad->keypad_cols[l_col_index]), &l_logic);
                if (l_logic == GPIO_HIGH) {
                    *value = keypad_values[l_row_index][l_col_index];
                }

            }
        }
    }
    return ret;
}
