/* 
 * File:   ecu_lcd.c
 * Author: Hadal Magdy Ahmed
 *
 * Created on June 9, 2025, 7:59 PM
 */
#include "ecu_lcd.h"
volatile uint8 * port_registers[] = {&PORTA, &PORTB, &PORTC, &PORTD, &PORTE};
volatile uint8 * tris_registers[] = {&TRISA, &TRISB, &TRISC, &TRISD, &TRISE};
volatile uint8 * lat_registers[] = {&LATA, &LATB, &LATC, &LATD, &LATE};

static Std_ReturnType lcd_send_4bits(const chr_lcd_4bit_t * lcd, uint8 _data_command);
static Std_ReturnType lcd_4bit_send_enable(const chr_lcd_4bit_t * lcd);
static Std_ReturnType lcd_8bit_send_enable(const chr_lcd_8bit_t * lcd);
static Std_ReturnType lcd_4bit_set_cursor(const chr_lcd_4bit_t * lcd, uint8 row, uint8 col);
static Std_ReturnType lcd_8bit_set_cursor(const chr_lcd_8bit_t * lcd, uint8 row, uint8 col);

/*****helper functions*****/
static Std_ReturnType lcd_send_4bits(const chr_lcd_4bit_t * lcd, uint8 _data_command) {
    Std_ReturnType ret = E_OK;

    ret = gbio_pin_write_logic(&lcd->lcd_data[0], (_data_command >> 0) & (uint8) 0x01);
    ret |= gbio_pin_write_logic(&lcd->lcd_data[1], (_data_command >> 1) & (uint8) 0x01);
    ret |= gbio_pin_write_logic(&lcd->lcd_data[2], (_data_command >> 2) & (uint8) 0x01);
    ret |= gbio_pin_write_logic(&lcd->lcd_data[3], (_data_command >> 3) & (uint8) 0x01);

    return ret;
}

static Std_ReturnType lcd_4bit_send_enable(const chr_lcd_4bit_t * lcd) {
    Std_ReturnType ret = E_OK;

    ret = gbio_pin_write_logic(&lcd->lcd_en, GPIO_HIGH);
    __delay_us(5);
    ret = gbio_pin_write_logic(&lcd->lcd_en, GPIO_LOW);

    return ret;
}

static Std_ReturnType lcd_8bit_send_enable(const chr_lcd_8bit_t * lcd) {
    Std_ReturnType ret = E_OK;

    ret = gbio_pin_write_logic(&lcd->lcd_en, GPIO_HIGH);
    __delay_us(5);
    ret = gbio_pin_write_logic(&lcd->lcd_en, GPIO_LOW);

    return ret;
}

static Std_ReturnType lcd_4bit_set_cursor(const chr_lcd_4bit_t * lcd, uint8 row, uint8 col) {
    Std_ReturnType ret = E_OK;
    col--;
    switch (row) {
        case ROW1:
            ret = lcd_4bit_send_command(lcd, (0x80 + col));
            break;

        case ROW2:
            ret = lcd_4bit_send_command(lcd, (0xC0 + col));
            break;

        case ROW3:
            ret = lcd_4bit_send_command(lcd, (0x94 + col));
            break;

        case ROW4:
            ret = lcd_4bit_send_command(lcd, (0xD4 + col));
            break;

        default:
            ret = E_NOT_OK;
            break;

    }
    return ret;
}

static Std_ReturnType lcd_8bit_set_cursor(const chr_lcd_8bit_t * lcd, uint8 row, uint8 col) {
    Std_ReturnType ret = E_OK;
    col--;
    switch (row) {
        case ROW1:
            ret = lcd_8bit_send_command(lcd, (0x80 + col));
            break;

        case ROW2:
            ret = lcd_8bit_send_command(lcd, (0xC0 + col));
            break;

        case ROW3:
            ret = lcd_8bit_send_command(lcd, (0x94 + col));
            break;

        case ROW4:
            ret = lcd_8bit_send_command(lcd, (0xD4 + col));
            break;

        default:
            ret = E_NOT_OK;
            break;

    }
    return ret;
}

/**********************************************************************/
Std_ReturnType lcd_4bit_initialize(const chr_lcd_4bit_t * lcd) {
    Std_ReturnType ret = E_OK;
    if (NULL == lcd) {
        ret = E_NOT_OK;
    } else {
        ret = gbio_pin_init(&lcd->lcd_rs);
        ret |= gbio_pin_init(&lcd->lcd_en);
        for (uint8 l_data_pins_counter = ZERO_INIT; l_data_pins_counter < 4; l_data_pins_counter++) {
            ret |= gbio_pin_init(&(lcd->lcd_data[l_data_pins_counter]));
        }
        __delay_ms(20);
        ret |= lcd_4bit_send_command(lcd, _LCD_RETURN_HOME);
        __delay_ms(5);
        ret |= lcd_4bit_send_command(lcd, _LCD_4BIT_MODE_2_LINE);
        __delay_us(150);
        ret |= lcd_4bit_send_command(lcd, _LCD_4BIT_MODE_2_LINE);

        ret |= lcd_4bit_send_command(lcd, _LCD_CLEAR);
        __delay_ms(2);
        ret |= lcd_4bit_send_command(lcd, _LCD_RETURN_HOME);
        __delay_ms(2);
        ret |= lcd_4bit_send_command(lcd, _LCD_ENTRY_MODE_INC_SHIFT_OFF);
        __delay_ms(2);
        ret |= lcd_4bit_send_command(lcd, _LCD_DISPLAY_ON_UNDERLINE_OFF_CURSOR_ON);
        __delay_ms(2);
    }
    return ret;
}

Std_ReturnType lcd_4bit_send_command(const chr_lcd_4bit_t * lcd, uint8 command) {
    Std_ReturnType ret = E_OK;
    if (NULL == lcd) {
        ret = E_NOT_OK;
    } else {
        ret = gbio_pin_write_logic(&lcd->lcd_rs, GPIO_LOW);
        ret |= lcd_send_4bits(lcd, command >> 4);
        ret |= lcd_4bit_send_enable(lcd);
        ret |= lcd_send_4bits(lcd, command);
        ret |= lcd_4bit_send_enable(lcd);

    }
    return ret;
}

Std_ReturnType lcd_4bit_send_char(const chr_lcd_4bit_t * lcd, uint8 data) {
    Std_ReturnType ret = E_OK;
    if (NULL == lcd) {
        ret = E_NOT_OK;
    } else {
        ret = gbio_pin_write_logic(&lcd->lcd_rs, GPIO_HIGH);
        ret |= lcd_send_4bits(lcd, data >> 4);
        ret |= lcd_4bit_send_enable(lcd);
        ret |= lcd_send_4bits(lcd, data);
        ret |= lcd_4bit_send_enable(lcd);

    }
    return ret;
}

Std_ReturnType lcd_4bit_send_char_pos(const chr_lcd_4bit_t * lcd, uint8 row, uint8 col, uint8 data) {
    Std_ReturnType ret = E_OK;
    if (NULL == lcd || col > 20) {
        ret = E_NOT_OK;
    } else {
        ret = lcd_4bit_set_cursor(lcd, row, col);
        ret |= lcd_4bit_send_char(lcd, data);
    }
    return ret;
}

Std_ReturnType lcd_4bit_send_string(const chr_lcd_4bit_t * lcd, uint8 * str) {
    Std_ReturnType ret = E_OK;
    if (NULL == lcd) {
        ret = E_NOT_OK;
    } else {
        while (*str) {
            ret = lcd_4bit_send_char(lcd, *str++);
        }
    }
    return ret;
}

Std_ReturnType lcd_4bit_send_string_pos(const chr_lcd_4bit_t * lcd, uint8 row, uint8 col, uint8 * str) {
    Std_ReturnType ret = E_OK;
    if (NULL == lcd) {
        ret = E_NOT_OK;
    } else {
        ret = lcd_4bit_set_cursor(lcd, row, col);
        ret |= lcd_4bit_send_string(lcd, str);

    }
    return ret;
}

Std_ReturnType lcd_8bit_initialize(const chr_lcd_8bit_t * lcd) {
    Std_ReturnType ret = E_OK;
    if (NULL == lcd) {
        ret = E_NOT_OK;
    } else {
        ret = gbio_pin_init(&lcd->lcd_rs);
        ret |= gbio_pin_init(&lcd->lcd_en);
        for (uint8 l_data_pins_counter = ZERO_INIT; l_data_pins_counter < 8; l_data_pins_counter++) {
            CLEAR_BIT(*tris_registers[GPIO_PORTC_INDEX], l_data_pins_counter);
        }

        __delay_ms(20);
        ret |= lcd_8bit_send_command(lcd, _LCD_8BIT_MODE_2_LINE);
        __delay_ms(5);
        ret |= lcd_8bit_send_command(lcd, _LCD_8BIT_MODE_2_LINE);
        __delay_us(150);
        ret |= lcd_8bit_send_command(lcd, _LCD_8BIT_MODE_2_LINE);

        ret |= lcd_8bit_send_command(lcd, _LCD_CLEAR);
        __delay_ms(2);
        ret |= lcd_8bit_send_command(lcd, _LCD_RETURN_HOME);
        __delay_ms(2);
        ret |= lcd_8bit_send_command(lcd, _LCD_ENTRY_MODE_INC_SHIFT_OFF);
        __delay_ms(2);
        ret |= lcd_8bit_send_command(lcd, _LCD_DISPLAY_ON_UNDERLINE_OFF_CURSOR_ON);
        __delay_ms(2);
    }
    return ret;
}

Std_ReturnType lcd_8bit_send_command(const chr_lcd_8bit_t * lcd, uint8 command) {
    Std_ReturnType ret = E_OK;
    if (NULL == lcd) {
        ret = E_NOT_OK;
    } else {
        ret = gbio_pin_write_logic(&lcd->lcd_rs, GPIO_LOW);
        for (uint8 l_pin_counter = ZERO_INIT; l_pin_counter < 8; l_pin_counter++) {
            ret |= gbio_pin_write_logic(&lcd->lcd_data[l_pin_counter], (command >> l_pin_counter) & (uint8) 0x01);
        }
        ret |= lcd_8bit_send_enable(lcd);
    }
    return ret;
}

Std_ReturnType lcd_8bit_send_char(const chr_lcd_8bit_t * lcd, uint8 data) {
    Std_ReturnType ret = E_OK;
    if (NULL == lcd) {
        ret = E_NOT_OK;
    } else {
        ret = gbio_pin_write_logic(&lcd->lcd_rs, GPIO_HIGH);
        for (uint8 l_pin_counter = ZERO_INIT; l_pin_counter < 8; l_pin_counter++) {
            ret |= gbio_pin_write_logic(&lcd->lcd_data[l_pin_counter], (data >> l_pin_counter) & (uint8) 0x01);
        }
        ret |= lcd_8bit_send_enable(lcd);
    }
    return ret;
}

Std_ReturnType lcd_8bit_send_char_pos(const chr_lcd_8bit_t * lcd, uint8 row, uint8 col, uint8 data) {
    Std_ReturnType ret = E_OK;
    if (NULL == lcd || col > 20) {
        ret = E_NOT_OK;
    } else {
        ret = lcd_8bit_set_cursor(lcd, row, col);
        ret |= lcd_8bit_send_char(lcd, data);
    }
    return ret;
}

Std_ReturnType lcd_8bit_send_string(const chr_lcd_8bit_t * lcd, uint8 * str) {
    Std_ReturnType ret = E_OK;
    if (NULL == lcd) {
        ret = E_NOT_OK;
    } else {
        while (*str) {
            ret = lcd_8bit_send_char(lcd, *str++);
        }
    }
    return ret;
}

Std_ReturnType lcd_8bit_send_string_pos(const chr_lcd_8bit_t * lcd, uint8 row, uint8 col, uint8 * str) {
    Std_ReturnType ret = E_OK;
    if (NULL == lcd) {
        ret = E_NOT_OK;
    } else {
        ret = lcd_8bit_set_cursor(lcd, row, col);
        ret |= lcd_8bit_send_string(lcd, str);

    }
    return ret;
}

Std_ReturnType lcd_8bit_send_custom_char(const chr_lcd_8bit_t * lcd, uint8 row, uint8 col, uint8 _char[], uint8 mem_pos) {
    Std_ReturnType ret = E_OK;
    if (NULL == lcd) {
        ret = E_NOT_OK;
    } else {
        ret = lcd_8bit_send_command(lcd, (_LCD_CGRAM_START + (mem_pos * 8)));
        for (uint8 l_lcd_counter = ZERO_INIT; l_lcd_counter < 8; l_lcd_counter++) {
            ret |= lcd_8bit_send_char(lcd, _char[l_lcd_counter]);
        }
        ret |= lcd_8bit_send_char_pos(lcd, row, col, mem_pos);
    }
    return ret;
}

Std_ReturnType convert_uint8_to_string(uint8 value, uint8 * str) {
    Std_ReturnType ret = E_OK;
    if (NULL == str) {
        ret = E_NOT_OK;
    } else {
        memset(str, '\0', 4);
        sprintf((char *) str, "%i", value);
    }
    return ret;
}

Std_ReturnType convert_uint16_to_string(uint16 value, uint8 * str) {
    Std_ReturnType ret = E_OK;
    if (NULL == str) {
        ret = E_NOT_OK;
    } else {
        memset(str, '\0', 6);
        sprintf((char *) str, "%i", value);
    }
    return ret;
}

Std_ReturnType convert_uint32_to_string(uint32 value, uint8 * str) {
    Std_ReturnType ret = E_OK;
    if (NULL == str) {
        ret = E_NOT_OK;
    } else {
        memset(str, '\0', 11);
        sprintf((char *) str, "%i", value);
    }
    return ret;
}