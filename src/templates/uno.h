// clang-format off
/*
'    ___                                   ___                   ___             
'  _|   |_   _______   _______   _______  |   |      _______   _|   |_   _______   _______ 
' |_     _| |       | |       | |       | |   | __  |____   | |_     _| |       | |    ___|
'   |   |   |   ' __| |  |  | | |   '   | |   v   | |   .   |   |   |   |   ' __| |___    |
'   |___|   |_______| |__|__|_| |    ___| \______7  |_____|_|   |___|   |_______| |_______|
'                               |___|    
'                                          ___
'  ___ ___   _______   _______            |   |___
' |   |   | |       | |       |           |       |
' |   |   | |   |   | |   |   |    ___    |   |   |
' |_______| |___|___| |_______|   |___|   |___|___|
'
  unos template libary for optmzdArd - Tim Seiffer
*/
#include <Arduino.h>
#include <stdint.h>
#include "opt_util.h"

#pragma once
#ifndef templates_uno_h
#define templates_uno_h

template<uint8_t PIN, bool HAS_PWM = uno::reg_util<PIN>::has_pwm> // these are for anlogRead cuz
struct analogWriteHelper {                                      // if constexpr only works cince C++ 17 and 
    static void apply(uint8_t val) {                            // avr-compiler are stuck on C++ 11
        digitalWrite<PIN>(val >= 128);
    }
};

template<uint8_t PIN>
struct analogWriteHelper<PIN, true> {
    // i feel like this doesnt need explaination its in normal analogWrite if you want it
    static void apply(uint8_t val) {
        if (val == 0) {
            *reinterpret_cast<volatile uint8_t*>(uno::reg_util<PIN>::tccra()) &= ~uno::reg_util<PIN>::com_msk;
            digitalWrite<PIN>(LOW);
        }
        else if (val == 255) {
            *reinterpret_cast<volatile uint8_t*>(uno::reg_util<PIN>::tccra()) &= ~uno::reg_util<PIN>::com_msk;
            digitalWrite<PIN>(HIGH);
        }
        else {
            *reinterpret_cast<volatile uint8_t*> (uno::reg_util<PIN>::tccra()) |= uno::reg_util<PIN>::com_mask | uno::reg_util<PIN>::tccra_msk;
            *reinterpret_cast<volatile uint8_t*> (uno::reg_util<PIN>::tccrb())  = uno::reg_util<PIN>::tccrb_msk;
            *reinterpret_cast<volatile uint16_t*>(uno::reg_util<PIN>::ocr()) = val;
        }
    }
};

// templates
template<uint8_t PIN> void pinMode(uint8_t func) 
{
    uint8_t oldSREG{SREG};
    cli();

    volatile uint8_t* io_reg {reinterpret_cast<volatile uint8_t*>(uno::reg_util<PIN>::ddr())};
    volatile uint8_t* resistor_reg {reinterpret_cast<volatile uint8_t*>(uno::reg_util<PIN>::port())};
    constexpr uint8_t msk {_BV(uno::reg_util<PIN>::r_bit)};

    if (func == OUTPUT) {
        *io_reg |= msk;
        *resistor_reg &= ~msk;
    } else if (func == INPUT_PULLUP) {
        *io_reg &= ~msk;
        *resistor_reg |= msk;
    } else if (func == INPUT) {
        *io_reg &= ~msk;
        *resistor_reg &= ~msk;
    }

    SREG = oldSREG;
}
template<uint8_t PIN> void digitalWrite(bool val) 
{
    uint8_t oldSREG{SREG};
    cli();

    uno::pwm_util<PIN>::turnOffPWM();
    
    volatile uint8_t* reg {reinterpret_cast<volatile uint8_t*>(uno::reg_util<PIN>::port())};
    constexpr uint8_t msk {(1 << uno::reg_util<PIN>::r_bit)};

    if (val) {
        *reg |= msk;
    } else {
        *reg &= ~msk;
    }  

    SREG = oldSREG;
}
template<uint8_t PIN> bool digitalRead(void) 
{
    volatile uint8_t* reg {reinterpret_cast<volatile uint8_t*>(uno::reg_util<PIN>::pin())};
    constexpr uint8_t msk {_BV(uno::reg_util<PIN>::r_bit)};

    return (*reg & msk);
}
template<uint8_t PIN> uint16_t analogRead(void) 
{
    // static_assert(hardwearLvl<PIN>::ADC_CH != 255, "ERROR: analogRead can only be used on pin A0-A7");
    uint8_t oldSREG{SREG};
    cli();
    constexpr uint8_t channel  {uno::reg_util<PIN>::r_bit}; // the same thing but its more understandable and from a earlier
    constexpr uint8_t didr_bit {uno::reg_util<PIN>::r_bit}; // variant where a 'ADC_CH' exsisted + its +0bytes anyways so who cares
    
    ADMUX = uno::privat::analog_reference | channel;
    DIDR0 |= (1 << didr_bit);
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
    
    ADCSRA |= (1 << ADSC);
    SREG = oldSREG;
    
    while (ADCSRA & (1 << ADSC))
        ; // null statement

    DIDR0 &= ~(1 << didr_bit);
    
    return ADC;
}
template<uint8_t PIN> void analogWrite(uint8_t val) {
    analogWriteHelper<PIN>::apply(val);
}
template<uint8_t PIN> uint32_t pulseIn(bool state, uint32_t timeout) 
{  
    volatile uint8_t* reg {reinterpret_cast<volatile uint8_t*>(uno::reg_util<PIN>::pin())};
    constexpr uint8_t msk {_BV(uno::reg_util<PIN>::r_bit)};

    uint32_t cycles{};
        
    uint32_t maxCycles{timeout * (F_CPU / 1000000L) / 16};

    while ((*reg & msk) == (state ? msk : 0)) {
        if (cycles++ >= maxCycles) {return 0;}
    } 
    while ((*reg & msk) != (state ? msk : 0)) {
        if (cycles++ >= maxCycles) {return 0;}
    }

    uint32_t pulseCycles{};
    while ((*reg & msk) == (state ? msk : 0)) {
        if (pulseCycles++ >= maxCycles) {return 0;}
    }

    return (pulseCycles * 16) / (F_CPU / 1000000L);
}
template<uint8_t PIN> uint32_t pulseInLong(bool state, uint32_t timeout) 
{
    volatile uint8_t* reg {reinterpret_cast<volatile uint8_t*>(uno::reg_util<PIN>::pin())};
    constexpr uint8_t msk {_BV(uno::reg_util<PIN>::r_bit)};
    
    const uint32_t startMicros{uno::micros()};

    while ((*reg & msk) == (state ? msk : 0)) {
        if (uno::micros() - startMicros >= timeout) {return 0;}
    }
    while ((*reg & msk) != (state ? msk : 0)) {
        if (uno::micros() - startMicros >= timeout) {return 0;}
    }

    const uint32_t pulseStart{uno::micros()};

    while ((*reg & msk) == (state ? msk : 0)) {
        if (uno::micros() - startMicros >= timeout) {return 0;}
    }

    return uno::micros() - pulseStart;
}
template<uint8_t PIN> uint32_t pulseIn(bool state) {
    return uno::pulseIn<PIN>(state, 1000000L);
}
template<uint8_t PIN> uint32_t pulseInLong(bool state) {
    return uno::pulseInLong<PIN>(state, 1000000UL);
}
template<uint8_t PIN> void tone(uint16_t frequency) 
{
    if (frequency < 31) { TIMSK2 &= ~(1 << OCIE2A); digitalWrite<PIN>(LOW); return; }
    
    uno::privat::current_pin = PIN;
    uno::pinMode<PIN>(OUTPUT);

    uint32_t prescaler  {
                            (frequency < 244) ? 1024 : (frequency < 488) ? 256 :
                            (frequency < 976) ? 128  : (frequency < 1953) ? 64 :
                            (frequency < 7812) ? 32  : 8
                        }; 
    uint8_t presBit     {
                            (frequency < 244)  ? ((1 << CS22) | (1 << CS21) | (1 << CS20)) :
                            (frequency < 488)  ? ((1 << CS22) | (1 << CS21)) :
                            (frequency < 976)  ? ((1 << CS22) | (1 << CS20)) :
                            (frequency < 1953) ? (1 << CS22) :
                            (frequency < 7812) ? ((1 << CS21) | (1 << CS20)) : (1 << CS21)
                        };

    TCCR2A = (1 << WGM21);
    TCCR2B = presBit;
    OCR2A = static_cast<uint8_t>((16000000UL / (2UL * prescaler * frequency)) - 1);
    TIMSK2 |= (1 << OCIE2A);
}
template<uint8_t PIN> void tone(uint16_t frequency, uint32_t duration) {
    uno::tone<PIN>(frequency);

    if (duration > 0) {
        uno::privat::toggle_count = (2UL * frequency * duration) / 1000UL;
    } else { 
        uno::privat::toggle_count = 0; 
    }
}
template<uint8_t PIN> void noTone(void) {
    TIMSK2 &= ~(1 << OCIE2A);
    uno::digitalWrite<PIN>(LOW);
}
template<uint8_t PIN, func_ptr USER_FUNC, uint8_t INT_MODE> void attachInterrupt(void) 
{
    static_assert(INT_MODE < 4, "CHANGE = 1, FALLING = 2, RISING = 3");
    static_assert(USER_FUNC != nullptr, "USER_FUNC must be a non-null function pointer; pass &myISR as USER_FUNC");
    uint8_t oldSREG{SREG};
    cli();
    uint8_t pc_bit {uno::reg_util<PIN>::r_bit};

    if(PIN == 2)
    {
        EICRA &= ~((1 << ISC00) | (1 << ISC01));
        if (INT_MODE == FALLING)     { EICRA |= (1 << ISC01); } 
        else if (INT_MODE == RISING) { EICRA |= (1 << ISC01) | (1 << ISC00); } 
        else if (INT_MODE == CHANGE) { EICRA |= (1 << ISC00);}
        uno::privat::int0_func = USER_FUNC; 
        EIFR |= (1 << INTF0);
        EIMSK |= (1 << INT0);
    }
    else if(PIN == 3) 
    {
        EICRA &= ~((1 << ISC10) | (1 << ISC11));
        if (INT_MODE == FALLING) { EICRA |= (1 << ISC11); }
        else if (INT_MODE == RISING) { EICRA |= (1 << ISC11) | (1 << ISC10); }
        else if (INT_MODE == CHANGE) {  EICRA |= (1 << ISC10); }
        uno::privat::int1_func = USER_FUNC;
        EIFR |= (1 << INTF1);
        EIMSK |= (1 << INT1);
    }
    else if (PIN <= 7)
    {
        PCICR |= (1 << PCIE2);
        PCMSK2 |= (1 << pc_bit);
        uno::privat::callbacks[PIN] = USER_FUNC;
        uno::privat::modes[PIN] = INT_MODE;
        uno::privat::last_port_D = PIND;
    }
    else if (PIN >= 8 && PIN <= 13) 
    {
        PCICR |= (1 << PCIE0);
        PCMSK0 |= (1 << pc_bit);
        uno::privat::callbacks[PIN] = USER_FUNC;
        uno::privat::modes[PIN] = INT_MODE;
        uno::privat::last_port_B = PINB;
    }
    else if (PIN >= 14 && PIN <= 19) 
    {
        PCICR |= (1 << PCIE1);
        PCMSK1 |= (1 << pc_bit);
        uno::privat::callbacks[PIN] = USER_FUNC;
        uno::privat::modes[PIN] = INT_MODE;
        uno::privat::last_port_C = PINC;
    }
    SREG = oldSREG;
}
template<uint8_t PIN> void detachInterrupt(void) 
{
    uint8_t oldSREG{SREG};
    cli();
    uint8_t pc_bit{uno::reg_util<PIN>::r_bit};

    if (PIN == 2) {
        EIMSK &= ~(1 << INT0);
        uno::privat::int_funcs[PIN] = nullptr; 
    } else if (PIN == 3) {
        EIMSK &= ~(1 << INT1);
        uno::privat::int_funcs[PIN] = nullptr;
    } else if (PIN <= 7) {
        PCMSK2 &= ~(1 << pc_bit);
        uno::privat::callbacks[PIN] = nullptr;
        uno::privat::int_funcs[PIN] = nullptr;
    } else if (PIN >= 8 && PIN <= 13) {
        PCMSK0 &= ~(1 << pc_bit);
        uno::privat::callbacks[PIN] = nullptr;
        uno::privat::int_funcs[PIN] = nullptr;
    } else if (PIN >= 14 && PIN <= 19) {
        PCMSK1 &= ~(1 << pc_bit);
        uno::privat::callbacks[PIN] = nullptr;
        uno::privat::int_funcs[PIN] = nullptr;
    }
    SREG = oldSREG;
}
#endif