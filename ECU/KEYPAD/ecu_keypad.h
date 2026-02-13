/* 
 * File:   ecu_keypad.h
 * Author: Hadal Magdy Ahmed
 *
 * Created on June 5, 2025, 6:40 PM
 */

#ifndef ECU_KEYPAD_H
#define	ECU_KEYPAD_H

/*Section : Includes*/
#include "../../MCAL/GPIO/hal_gbio.h"
/*Section : Macro Declarations*/
#define ECU_KEYPAD_ROWS_NUMBER     4
#define ECU_KEYPAD_COLUMNS_NUMBER  4
typedef struct {
    pin_config_t keypad_rows[ECU_KEYPAD_ROWS_NUMBER];
    pin_config_t keypad_cols[ECU_KEYPAD_COLUMNS_NUMBER];
} keypad_t;
/*Section : Macro Functions Declarations*/

/*Section : Data Type Declarations*/

/*Section : Function Declarations*/
Std_ReturnType keypad_init(const keypad_t * keypad);
Std_ReturnType keypad_get_value(const keypad_t * keypad,uint8 * value);

#endif	/* ECU_KEYPAD_H */

