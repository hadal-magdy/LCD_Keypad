/* 
 * File:   ecu_init.h
 * Author: Hadal Magdy Ahmed
 *
 * Created on June 5, 2025, 6:45 PM
 */

#ifndef ECU_INIT_H
#define	ECU_INIT_H

/*Section : Includes*/
#include "KEYPAD/ecu_keypad.h"
#include "7SEG/seven_segment.h"
#include "LED/ecu_led.h"
#include "LCD/ecu_lcd.h"
/*Section : Macro Declarations*/

/*Section : Macro Functions Declarations*/

/*Section : Data Type Declarations*/
extern Std_ReturnType ret;
//extern chr_lcd_4bit_t _4bit_lcd;
//extern chr_lcd_8bit_t _8bit_lcd;
extern keypad_t keypad;

/*Section : Function Declarations*/
void ecu_layer_init(void);
#endif	/* ECU_INIT_H */

