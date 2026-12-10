// clang-format off
/*                                                               ___              
'                        ___                           ___      |___|    ___                 ___
'  _______   _______   _|   |_             ___ ___   _|   |_   _____    |   |               |   |___
' |       | |       | |_     _|           |   |   | |_     _| |_    |   |   | __            |       |
' |   '   | |   '   |   |   |    _______  |   |   |   |   |    _|   |_  |   v   |    ___    |   |   |
' |_______| |    ___|   |___|   |_______| |_______|   |___|   |_______| \______7    |___|   |___|___|
'           |___|               
  opt_util libary for optmzdArd - Tim Seiffer
*/

#include <Arduino.h>
#include <stdint.h>

#pragma once
#pragma once
#ifndef util_optmzd_ard_h
#define util_optmzd_ard_h

using func_ptr = void (*)();
static volatile uint8_t f_reg8{0};
namespace util {

#if defined(__AVR_ATmega328P__) || defined(__AVR_ATmega168__)
namespace uno
{
/*
'                               
'  ___ ___   _______   _______  
' |   |   | |       | |       | 
' |   |   | |   |   | |   |   | 
' |_______| |___|___| |_______| 
'                                                                 ___                                         
'                                                       ___      |___|    ___                 ___
'   _______   _______   _______             ___ ___   _|   |_   _____    |   |               |   |___
'  |       | |  |  | | |       |           |   |   | |_     _| |_    |   |   | __            |       |
'  |   '   | |  |  | | |  |  | |  _______  |   |   |   |   |    _|   |_  |   v   |    ___    |   |   |
'  |    ___| |_______| |__|__|_| |_______| |_______|   |___|   |_______| \______7    |___|   |___|___|
'  |___|       
  pwm util libary of optmzdArd for uno - Tim Seiffer
*/
inline bool notPwmPin(uint8_t pin)
{
    switch (pin) {
        case 3 : return 0;
        case 5 : return 0;
        case 6 : return 0;
        case 9 : return 0;
        case 10: return 0;
        case 11: return 0;
        default: return 1;
    }
}

inline void turnOffPWM(uint8_t pin)
{
    if (notPwmPin(pin))
        return;

    switch (pin) {
        case 3 : TCCR2A &= ~((1 << COM2B1) | (1 << COM2B0)); break;
        case 11: TCCR2A &= ~((1 << COM2A1) | (1 << COM2A0)); break;
        case 10: TCCR1A &= ~((1 << COM1B1) | (1 << COM1B0)); break;
        case 9 : TCCR1A &= ~((1 << COM1A1) | (1 << COM1A0)); break;
        case 5 : TCCR0A &= ~((1 << COM0B1) | (1 << COM0B0)); break;
        case 6 : TCCR0A &= ~((1 << COM0A1) | (1 << COM0A0)); break;
    }
}
template <uint8_t PIN>
struct pwm_util
{
    static bool notPwmPin()
    {
        switch (PIN) {
            case 3 : return 0;
            case 5 : return 0;
            case 6 : return 0;
            case 9 : return 0;
            case 10: return 0;
            case 11: return 0;
            default: return 1;
        }
    }
    static void turnOffPWM()
    {
        switch (PIN) {
            case 3 : TCCR2A &= ~((1 << COM2B1) | (1 << COM2B0)); break;
            case 11: TCCR2A &= ~((1 << COM2A1) | (1 << COM2A0)); break;
            case 10: TCCR1A &= ~((1 << COM1B1) | (1 << COM1B0)); break;
            case 9 : TCCR1A &= ~((1 << COM1A1) | (1 << COM1A0)); break;
            case 5 : TCCR0A &= ~((1 << COM0B1) | (1 << COM0B0)); break;
            case 6 : TCCR0A &= ~((1 << COM0A1) | (1 << COM0A0)); break;
        }
    }
};
/*
'                                            ___                                   ___                   ___             
'  ___ ___   _______   _______             _|   |_   _______   _______   _______  |   |      _______   _|   |_   _______ 
' |   |   | |       | |       |           |_     _| |       | |       | |       | |   | __  |____   | |_     _| |       |
' |   |   | |   |   | |   |   |  _______    |   |   |   ' __| |  |  | | |   '   | |   v   | |   .   |   |   |   |   ' __|
' |_______| |___|___| |_______| |_______|   |___|   |_______| |__|__|_| |    ___| \______7  |_____|_|   |___|   |_______|
'                                                                ___    |___|                                        
'                                                      ___      |___|    ___                 ___
'  ___ ___   _______   ________            ___ ___   _|   |_   _____    |   |               |   |___
' |    ___| |       | |   __  |           |   |   | |_     _| |_    |   |   | __            |       |
' |   |     |   ' __| |     __|  _______  |   |   |   |   |    _|   |_  |   v   |    ___    |   |   |
' |___|     |_______| ┌' __'──┐ |_______| |_______|   |___|   |_______| \______7    |___|   |___|___|
'                     |_______|   
  util libary for template functions of optmzdArd for uno - Tim Seiffer
*/
template <uint8_t PIN>
struct reg_util;
#define DEFINE_PIN(PIN_NR, PORT_REG, PIN_REG_ADDR, DDR_REG, BIT_NR, HAS_PWM_VAL, OCR_REG, TCCRA_REG, TCCRB_REG, COM_MASK, TCCRA_MASK, TCCRB_MASK) \
template <>                                                                                                                                       \
struct reg_util<PIN_NR> {                                                                                                                         \
    static constexpr uint8_t r_bit = BIT_NR;                                                                                                      \
    static constexpr bool has_pwm = HAS_PWM_VAL;                                                                                                  \
    static constexpr uint8_t com_msk = COM_MASK;                                                                                                  \
    static constexpr uint8_t tccra_msk = TCCRA_MASK;                                                                                              \
    static constexpr uint8_t tccrb_msk = TCCRB_MASK;                                                                                              \
    static volatile uint8_t* port()  { return &(PORT_REG); }                                                                                      \
    static volatile uint8_t* pin()   { return &(PIN_REG_ADDR); }                                                                                  \
    static volatile uint8_t* ddr()   { return &(DDR_REG); }                                                                                       \
    static volatile uint8_t* tccra() { return &(TCCRA_REG); }                                                                                     \
    static volatile uint8_t* tccrb() { return &(TCCRB_REG); }                                                                                     \
    static auto ocr() -> decltype(&(OCR_REG)) { return &(OCR_REG); }                                                                              \
};

// PIN_NR, PORT_REG, PIN_REG_ADDR, DDR_REG,     BIT_NR,         -       HAS_PWM_VAL,         OCR_REG,    TCCRA_REG, TCCRB_REG, COM_MASK, TCCRA_MASK, TCCRB_MASK
// pin,    port_letter,                         port_bit,     adc_ch,     is_pwm,           pwm_reg,    tccra_reg, tccrb_reg, com_bit,  tccra_bits, tccrb_bits

// had to rewrite this twice already and wasted 2+ h ✌️🫩

// pin_n  : n stands for pin_Number so basicly just the pin on your board
// port_r : port_Register to either turn 5v on or off
// pin_r  : pin_Register not number but register to read if pin is high or low
// ddr_r  : ddr_Register to set either to output or input (pullup is port again)
// bit    : bits, registers use to be able to target the needed 'board pin'
// pwm?   : does this pin has pwm (bool)
// ocr_r  : ocr_Register to save pwm val 0-255 and do the pwm part (if im not mistaken i didnt work on
//        ' this for a while)
// tccrA_r: tccrA_Register stand for timer constrol reg A or sum like that and selects modes + 
//        ' dis-/connects pin to timer(take look at analogUno/timerUno)
// tccrB_r: tccrB_Register to control clockcycles through prescaler (WGM2 and WGM3 are also here because
//        ' there was no more space in A)
// com_m  : com_Mask is an makro in an mask ((1 << m)) to target the bit to dis-/connect pin to timer
//        ' (for analogWrite)
// tcA_b  : Timer_Control_register_A_Bits are all CS + WGM bits for tccra to use analogWrite
// tcB_b  : Timer_Control_register_B_Bits are all WGM bits on control reg b (again for analogWrite)
// -------------------------------------------------------------------------------------------------------
//         pin_n port_r  pin_r  ddr_r bit   pwm?    ocr_r   tccrA_r   tccrB_r     com_m     tcA_b  tcB_b
DEFINE_PIN( 0,   PORTD,  PIND,  DDRD,  0,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 1,   PORTD,  PIND,  DDRD,  1,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 2,   PORTD,  PIND,  DDRD,  2,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 3,   PORTD,  PIND,  DDRD,  3,  true ,  OCR2B,   TCCR2A,   TCCR2B,  _BV(COM2B1),  0x03,  0x04 )
DEFINE_PIN( 4,   PORTD,  PIND,  DDRD,  4,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 5,   PORTD,  PIND,  DDRD,  5,  true ,  OCR0B,   TCCR0A,   TCCR0B,  _BV(COM0B1),  0x03,  0x03 )
DEFINE_PIN( 6,   PORTD,  PIND,  DDRD,  6,  true ,  OCR0A,   TCCR0A,   TCCR0B,  _BV(COM0A1),  0x03,  0x03 )
DEFINE_PIN( 7,   PORTD,  PIND,  DDRD,  7,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 8,   PORTB,  PINB,  DDRB,  0,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 9,   PORTB,  PINB,  DDRB,  1,  true ,  OCR1A,   TCCR1A,   TCCR1B,  _BV(COM1A1),  0x01,  0x0B )
DEFINE_PIN( 10,  PORTB,  PINB,  DDRB,  2,  true ,  OCR1B,   TCCR1A,   TCCR1B,  _BV(COM1B1),  0x01,  0x0B )
DEFINE_PIN( 11,  PORTB,  PINB,  DDRB,  3,  true ,  OCR2A,   TCCR2A,   TCCR2B,  _BV(COM2A1),  0x03,  0x04 )
DEFINE_PIN( 12,  PORTB,  PINB,  DDRB,  4,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 13,  PORTB,  PINB,  DDRB,  5,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 14,  PORTC,  PINC,  DDRC,  0,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 15,  PORTC,  PINC,  DDRC,  1,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 16,  PORTC,  PINC,  DDRC,  2,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 17,  PORTC,  PINC,  DDRC,  3,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 18,  PORTC,  PINC,  DDRC,  4,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 19,  PORTC,  PINC,  DDRC,  5,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
}
#endif


#ifdef __AVR_ATmega2560__
namespace mega
{
/*
'                               
'  _______   _______   ________  _______  
' |       | |       | |   __  | |____   | 
' |  |  | | |   ' __| |     __| |   .   | 
' |__|__|_| |_______| ┌' __'──┐ |_____|_| 
'                     |_______|                                   ___                                         
'                                                       ___      |___|    ___                 ___
'   _______   _______   _______             ___ ___   _|   |_   _____    |   |               |   |___
'  |       | |  |  | | |       |           |   |   | |_     _| |_    |   |   | __            |       |
'  |   '   | |  |  | | |  |  | |  _______  |   |   |   |   |    _|   |_  |   v   |    ___    |   |   |
'  |    ___| |_______| |__|__|_| |_______| |_______|   |___|   |_______| \______7    |___|   |___|___|
'  |___|       
  pwm util libary of optmzdArd for mega - Tim Seiffer
*/
inline bool notPwmPin(uint8_t pin)
{
    switch (pin) {
        case 2 : return 0;
        case 3 : return 0;
        case 4 : return 0;
        case 5 : return 0;
        case 6 : return 0;
        case 7 : return 0;
        case 8 : return 0;
        case 9 : return 0;
        case 10: return 0;
        case 11: return 0;
        case 12: return 0;
        case 13: return 0;
        case 44: return 0;
        case 45: return 0;
        case 46: return 0;
        default: return 1;
    }
}

inline void turnOffPWM(uint8_t pin)
{
    if (notPwmPin(pin))
        return;

    switch (pin) {
        case 2 : TCCR3A &= ~(1 << COM3B1) | (1 << COM3B0); break;
        case 3 : TCCR3A &= ~(1 << COM3C1) | (1 << COM3C0); break;
        case 4 : TCCR0A &= ~(1 << COM0B1) | (1 << COM0B0); break;
        case 5 : TCCR3A &= ~(1 << COM3A1) | (1 << COM3A0); break;
        case 6 : TCCR4A &= ~(1 << COM4A1) | (1 << COM4A0); break;
        case 7 : TCCR4A &= ~(1 << COM4B1) | (1 << COM4B0); break;
        case 8 : TCCR4A &= ~(1 << COM4C1) | (1 << COM4C0); break;
        case 9 : TCCR2A &= ~(1 << COM2B1) | (1 << COM2B0); break;
        case 10: TCCR2A &= ~(1 << COM2A1) | (1 << COM2A0); break;
        case 11: TCCR1A &= ~(1 << COM1A1) | (1 << COM1A0); break;
        case 12: TCCR1A &= ~(1 << COM1B1) | (1 << COM1B0); break;
        case 13: TCCR0A &= ~(1 << COM0A1) | (1 << COM0A0); break;
        case 44: TCCR5A &= ~(1 << COM5C1) | (1 << COM5C0); break;
        case 45: TCCR5A &= ~(1 << COM5B1) | (1 << COM5B0); break;
        case 46: TCCR5A &= ~(1 << COM5A1) | (1 << COM5A0); break;
    }
}
template <uint8_t PIN>
struct pwm_util
{
    static bool notPwmPin()
    {
        switch (PIN) {
            case 2 : return 0;
            case 3 : return 0;
            case 4 : return 0;
            case 5 : return 0;
            case 6 : return 0;
            case 7 : return 0;
            case 8 : return 0;
            case 9 : return 0;
            case 10: return 0;
            case 11: return 0;
            case 12: return 0;
            case 13: return 0;
            case 44: return 0;
            case 45: return 0;
            case 46: return 0;
            default: return 1;
        }
    }
    static void turnOffPWM()
    {
        switch (PIN) {
            case 2 : TCCR3A &= ~(1 << COM3B1) | (1 << COM3B0); break;
            case 3 : TCCR3A &= ~(1 << COM3C1) | (1 << COM3C0); break;
            case 4 : TCCR0A &= ~(1 << COM0B1) | (1 << COM0B0); break;
            case 5 : TCCR3A &= ~(1 << COM3A1) | (1 << COM3A0); break;
            case 6 : TCCR4A &= ~(1 << COM4A1) | (1 << COM4A0); break;
            case 7 : TCCR4A &= ~(1 << COM4B1) | (1 << COM4B0); break;
            case 8 : TCCR4A &= ~(1 << COM4C1) | (1 << COM4C0); break;
            case 9 : TCCR2A &= ~(1 << COM2B1) | (1 << COM2B0); break;
            case 10: TCCR2A &= ~(1 << COM2A1) | (1 << COM2A0); break;
            case 11: TCCR1A &= ~(1 << COM1A1) | (1 << COM1A0); break;
            case 12: TCCR1A &= ~(1 << COM1B1) | (1 << COM1B0); break;
            case 13: TCCR0A &= ~(1 << COM0A1) | (1 << COM0A0); break;
            case 44: TCCR5A &= ~(1 << COM5C1) | (1 << COM5C0); break;
            case 45: TCCR5A &= ~(1 << COM5B1) | (1 << COM5B0); break;
            case 46: TCCR5A &= ~(1 << COM5A1) | (1 << COM5A0); break;
        }
    }
};
/*
'                                                      ___                                   ___                   ___             
'  _______   _______   ________  _______             _|   |_   _______   _______   _______  |   |      _______   _|   |_   _______ 
' |       | |       | |   __  | |____   |           |_     _| |       | |       | |       | |   | __  |____   | |_     _| |       |
' |  |  | | |   ' __| |     __| |   .   |  _______    |   |   |   ' __| |  |  | | |   '   | |   v   | |   .   |   |   |   |   ' __|
' |__|__|_| |_______| ┌' __'──┐ |_____|_| |_______|   |___|   |_______| |__|__|_| |    ___| \______7  |_____|_|   |___|   |_______|
'                     |_______|                                  ___              |___|                                        
'                                                      ___      |___|    ___                 ___
'  ___ ___   _______   ________            ___ ___   _|   |_   _____    |   |               |   |___
' |    ___| |       | |   __  |           |   |   | |_     _| |_    |   |   | __            |       |
' |   |     |   ' __| |     __|  _______  |   |   |   |   |    _|   |_  |   v   |    ___    |   |   |
' |___|     |_______| ┌' __'──┐ |_______| |_______|   |___|   |_______| \______7    |___|   |___|___|
'                     |_______|   
  util libary for template functions of optmzdArd for mega - Tim Seiffer
*/
template <uint8_t PIN>
struct reg_util;
#define DEFINE_PIN(PIN_NR, PORT_REG, PIN_REG_ADDR, DDR_REG, BIT_NR, HAS_PWM_VAL, OCR_REG, TCCRA_REG, TCCRB_REG, COM_MASK, TCCRA_MASK, TCCRB_MASK) \
template <>                                                                                                                                       \
struct reg_util<PIN_NR> {                                                                                                                         \
    static constexpr uint8_t r_bit = BIT_NR;                                                                                                      \
    static constexpr bool has_pwm = HAS_PWM_VAL;                                                                                                  \
    static constexpr uint8_t com_msk = COM_MASK;                                                                                                  \
    static constexpr uint8_t tccra_msk = TCCRA_MASK;                                                                                              \
    static constexpr uint8_t tccrb_msk = TCCRB_MASK;                                                                                              \
    static volatile uint8_t* port()  { return &(PORT_REG); }                                                                                      \
    static volatile uint8_t* pin()   { return &(PIN_REG_ADDR); }                                                                                  \
    static volatile uint8_t* ddr()   { return &(DDR_REG); }                                                                                       \
    static volatile uint8_t* tccra() { return &(TCCRA_REG); }                                                                                     \
    static volatile uint8_t* tccrb() { return &(TCCRB_REG); }                                                                                     \
    static auto ocr() -> decltype(&(OCR_REG)) { return &(OCR_REG); }                                                                              \
};
//         pin_n port_r  pin_r  ddr_r bit   pwm?    ocr_r   tccrA_r   tccrB_r     com_m     tcA_b  tcB_b
DEFINE_PIN( 0,   PORTE,  PINE,  DDRE,  0,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 1,   PORTE,  PINE,  DDRE,  1,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 2,   PORTE,  PINE,  DDRE,  4,  true ,  OCR3B,   TCCR3A,   TCCR3B,  _BV(COM3B1),  0x01,  0x0B )
DEFINE_PIN( 3,   PORTE,  PINE,  DDRE,  5,  true ,  OCR3C,   TCCR3A,   TCCR3B,  _BV(COM3C1),  0x01,  0x0B )
DEFINE_PIN( 4,   PORTG,  PING,  DDRG,  5,  true ,  OCR0B,   TCCR0A,   TCCR0B,  _BV(COM0B1),  0x03,  0x03 )
DEFINE_PIN( 5,   PORTE,  PINE,  DDRE,  3,  true ,  OCR3A,   TCCR3A,   TCCR3B,  _BV(COM3A1),  0x01,  0x0B )
DEFINE_PIN( 6,   PORTH,  PINH,  DDRH,  3,  true ,  OCR4A,   TCCR4A,   TCCR4B,  _BV(COM4A1),  0x01,  0x0B )
DEFINE_PIN( 7,   PORTH,  PINH,  DDRH,  4,  true ,  OCR4B,   TCCR4A,   TCCR4B,  _BV(COM4B1),  0x01,  0x0B )
DEFINE_PIN( 8,   PORTH,  PINH,  DDRH,  5,  true ,  OCR4C,   TCCR4A,   TCCR4B,  _BV(COM4C1),  0x01,  0x0B )
DEFINE_PIN( 9,   PORTH,  PINH,  DDRH,  6,  true ,  OCR2B,   TCCR2A,   TCCR2B,  _BV(COM2B1),  0x03,  0x04 )
DEFINE_PIN( 10,  PORTB,  PINB,  DDRB,  4,  true ,  OCR2A,   TCCR2A,   TCCR2B,  _BV(COM2A1),  0x03,  0x04 )
DEFINE_PIN( 11,  PORTB,  PINB,  DDRB,  5,  true ,  OCR1A,   TCCR1A,   TCCR1B,  _BV(COM1A1),  0x01,  0x0B )
DEFINE_PIN( 12,  PORTB,  PINB,  DDRB,  6,  true ,  OCR1B,   TCCR1A,   TCCR1B,  _BV(COM1B1),  0x01,  0x0B )
DEFINE_PIN( 13,  PORTB,  PINB,  DDRB,  7,  true ,  OCR0A,   TCCR0A,   TCCR0B,  _BV(COM0A1),  0x03,  0x03 )

DEFINE_PIN( 14,  PORTJ,  PINJ,  DDRJ,  1,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 15,  PORTJ,  PINJ,  DDRJ,  0,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 16,  PORTH,  PINH,  DDRH,  1,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 17,  PORTH,  PINH,  DDRH,  0,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 18,  PORTD,  PIND,  DDRD,  3,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 19,  PORTD,  PIND,  DDRD,  2,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 20,  PORTD,  PIND,  DDRD,  1,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 21,  PORTD,  PIND,  DDRD,  0,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )

DEFINE_PIN( 22,  PORTA,  PINA,  DDRA,  0,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 23,  PORTA,  PINA,  DDRA,  1,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 24,  PORTA,  PINA,  DDRA,  2,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 25,  PORTA,  PINA,  DDRA,  3,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 26,  PORTA,  PINA,  DDRA,  4,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 27,  PORTA,  PINA,  DDRA,  5,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 28,  PORTA,  PINA,  DDRA,  6,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 29,  PORTA,  PINA,  DDRA,  7,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )

DEFINE_PIN( 30,  PORTC,  PINC,  DDRC,  7,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 31,  PORTC,  PINC,  DDRC,  6,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 32,  PORTC,  PINC,  DDRC,  5,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 33,  PORTC,  PINC,  DDRC,  4,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 34,  PORTC,  PINC,  DDRC,  3,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 35,  PORTC,  PINC,  DDRC,  2,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 36,  PORTC,  PINC,  DDRC,  1,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 37,  PORTC,  PINC,  DDRC,  0,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )

DEFINE_PIN( 38,  PORTD,  PIND,  DDRD,  7,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 39,  PORTG,  PING,  DDRG,  2,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 40,  PORTG,  PING,  DDRG,  1,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 41,  PORTG,  PING,  DDRG,  0,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )

DEFINE_PIN( 42,  PORTL,  PINL,  DDRL,  7,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 43,  PORTL,  PINL,  DDRL,  6,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 44,  PORTL,  PINL,  DDRL,  5,  true ,  OCR5C,   TCCR5A,   TCCR5B,  _BV(COM5C1),  0x01,  0x0B )
DEFINE_PIN( 45,  PORTL,  PINL,  DDRL,  4,  true ,  OCR5B,   TCCR5A,   TCCR5B,  _BV(COM5B1),  0x01,  0x0B )
DEFINE_PIN( 46,  PORTL,  PINL,  DDRL,  3,  true ,  OCR5A,   TCCR5A,   TCCR5B,  _BV(COM5A1),  0x01,  0x0B )
DEFINE_PIN( 47,  PORTL,  PINL,  DDRL,  2,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 48,  PORTL,  PINL,  DDRL,  1,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 49,  PORTL,  PINL,  DDRL,  0,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )

DEFINE_PIN( 50,  PORTB,  PINB,  DDRB,  3,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 51,  PORTB,  PINB,  DDRB,  2,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 52,  PORTB,  PINB,  DDRB,  1,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 53,  PORTB,  PINB,  DDRB,  0,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )

DEFINE_PIN( 54,  PORTF,  PINF,  DDRF,  0,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 55,  PORTF,  PINF,  DDRF,  1,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 56,  PORTF,  PINF,  DDRF,  2,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 57,  PORTF,  PINF,  DDRF,  3,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 58,  PORTF,  PINF,  DDRF,  4,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 59,  PORTF,  PINF,  DDRF,  5,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 60,  PORTF,  PINF,  DDRF,  6,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 61,  PORTF,  PINF,  DDRF,  7,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )

DEFINE_PIN( 62,  PORTK,  PINK,  DDRK,  0,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 63,  PORTK,  PINK,  DDRK,  1,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 64,  PORTK,  PINK,  DDRK,  2,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 65,  PORTK,  PINK,  DDRK,  3,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 66,  PORTK,  PINK,  DDRK,  4,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 67,  PORTK,  PINK,  DDRK,  5,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 68,  PORTK,  PINK,  DDRK,  6,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )
DEFINE_PIN( 69,  PORTK,  PINK,  DDRK,  7,  false,  f_reg8,  f_reg8,   f_reg8,       0,       0,     0    )

}
#endif
}
using namespace util;
#endif