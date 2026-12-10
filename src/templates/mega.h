// clang-format off
/*
'    ___                                   ___                   ___             
'  _|   |_   _______   _______   _______  |   |      _______   _|   |_   _______   _______ 
' |_     _| |       | |       | |       | |   | __  |____   | |_     _| |       | |    ___|
'   |   |   |   ' __| |  |  | | |   '   | |   v   | |   .   |   |   |   |   ' __| |___    |
'   |___|   |_______| |__|__|_| |    ___| \______7  |_____|_|   |___|   |_______| |_______|
'                               |___|    
'                                                    ___
'  _______   _______   ________  _______            |   |___
' |       | |       | |   __  | |____   |           |       |
' |  |  | | |   ' __| |     __| |   .   |    ___    |   |   |
' |__|__|_| |_______| ┌' __'──┐ |_____|_|   |___|   |___|___|
'                     |_______|             
  megas template libary for optmzdArd - Tim Seiffer
*/
#include <Arduino.h>
#include <stdint.h>
#include "opt_util.h"

#pragma once
#ifndef templates_mega_h
#define templates_mega_h

template<uint8_t PIN> void digitalWrite(bool val) 
{
    uint8_t oldSREG{SREG};
    cli();

    mega::pwm_util<PIN>::turnOffPWM();
    
    volatile uint8_t* reg{reinterpret_cast<volatile uint8_t*>(mega::reg_util<PIN>::port())};
    constexpr uint8_t msk{_BV(mega::reg_util<PIN>::r_bit)};

    if (val) {
        *reg |= msk;
    } else {
        *reg &= ~msk;
    }  

    SREG = oldSREG;
}

template<uint8_t PIN, bool HAS_PWM = mega::reg_util<PIN>::has_pwm> // these are for anlogRead cuz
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
            *reinterpret_cast<volatile uint8_t*>(mega::reg_util<PIN>::tccra()) &= ~mega::reg_util<PIN>::com_msk;
            digitalWrite<PIN>(LOW);
        }
        else if (val == 255) {
            *reinterpret_cast<volatile uint8_t*>(mega::reg_util<PIN>::tccra()) &= ~mega::reg_util<PIN>::com_msk;
            digitalWrite<PIN>(HIGH);
        }
        else {
            *reinterpret_cast<volatile uint8_t*> (mega::reg_util<PIN>::tccra()) |= mega::reg_util<PIN>::com_msk | mega::reg_util<PIN>::tccra_msk;
            *reinterpret_cast<volatile uint8_t*> (mega::reg_util<PIN>::tccrb())  = mega::reg_util<PIN>::tccrb_msk;
            *reinterpret_cast<volatile uint16_t*>(mega::reg_util<PIN>::ocr()) = val;
        }
    }
};

// templates
template<uint8_t PIN> void pinMode(uint8_t func) 
{
    uint8_t oldSREG{SREG};
    cli();

    volatile uint8_t* io_reg {reinterpret_cast<volatile uint8_t*>(mega::reg_util<PIN>::drr())};
    volatile uint8_t* resitor_reg {reinterpret_cast<volatile uint8_t*>(mega::reg_util<PIN>::port())};
    constexpr uint8_t msk {_BV(mega::reg_util<PIN>::r_bit)};

    if (func == OUTPUT) {
        *io_reg |= msk;
        *resitor_reg &= ~msk;
    } else if (func == INPUT_PULLUP) {
        *io_reg &= ~mask;
        *resitor_reg |= msk;
    } else if (func == INPUT) {
        *io_reg &= ~mask;
        *resitor_reg &= ~msk;
    }

    SREG = oldSREG;
}
template<uint8_t PIN> bool digitalRead(void) 
{
    volatile uint8_t* reg{reinterpret_cast<volatile uint8_t*>(mega::reg_util<PIN>::pin())};
    constexpr uint8_t msk{_BV(mega::reg_util<PIN>::r_bit)};

    return (*reg & msk);
}
template<uint8_t PIN> uint16_t analogRead(void) 
{
    // static_assert(hardwearLvl<PIN>::ADC_CH != 255, "ERROR: analogRead can only read anlog pins PWM DOES NOT COUNT(~pin) onyl A0 - A15");
    uint8_t oldSREG{SREG};
    cli();
    constexpr uint8_t channel {mega::reg_util<PIN>::r_bit};
    constexpr uint8_t didr_bit {mega::reg_util<PIN>::r_bit};
    
    if (PIN >= A8) {
        ADCSRB |= (1 << MUX5);
    } else {
        ADCSRB &= ~(1 << MUX5);
    }
    ADMUX = mega::privat::analog_reference | channel;
    if (PIN >= A8) {
        DIDR2 |= (1 << didr_bit);
    } else {
        DIDR0 |= (1 << didr_bit);
    }
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
    
    ADCSRA |= (1 << ADSC);
    SREG = oldSREG;
    while (ADCSRA & (1 << ADSC))
        ; // null statement

    if (PIN >= A8) {
        DIDR2 &= ~(1 << didr_bit);
    } else {
        DIDR0 &= ~(1 << didr_bit);
    }
    
    return ADC;
}
template<uint8_t PIN> void analogWrite(uint8_t val) {
    analogWriteHelper<PIN>::apply(val);
}
template<uint8_t PIN> uint32_t pulseIn(bool state, uint32_t timeout) 
{  
    volatile uint8_t* reg{reinterpret_cast<volatile uint8_t*>(mega::reg_util<PIN>::pin())};
    constexpr uint8_t msk{_BV(mega::reg_util<PIN>::r_bit)};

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
    volatile uint8_t* reg{reinterpret_cast<volatile uint8_t*>(mega::reg_util<PIN>::pin())};
    constexpr uint8_t msk{_BV(mega::reg_util<PIN>::r_bit)};
    
    const uint32_t startMicros{mega::micros()};

    while ((*reg & msk) == (state ? msk : 0)) {
        if (mega::micros() - startMicros >= timeout) {return 0;}
    }
    while ((*reg & msk) != (state ? msk : 0)) {
        if (mega::micros() - startMicros >= timeout) {return 0;}
    }

    const uint32_t pulseStart{mega::micros()};

    while ((*reg & msk) == (state ? msk : 0)) {
        if (mega::micros() - startMicros >= timeout) {return 0;}
    }

    return mega::micros() - pulseStart;
}
template<uint8_t PIN> uint32_t pulseIn(bool state) {
    return mega::pulseIn<PIN>(state, 1000000L);
}
template<uint8_t PIN> uint32_t pulseInLong(bool state) {
    return mega::pulseInLong<PIN>(state, 1000000UL);
}
template<uint8_t PIN> void tone(uint16_t frequency) 
{
    if (frequency < 31) { TIMSK2 &= ~(1 << OCIE2A); digitalWrite<PIN>(LOW); return; }
    
    mega::privat::current_pin = PIN;
    mega::pinMode<PIN>(OUTPUT);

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
    mega::tone<PIN>(frequency);

    if (duration > 0) {
        mega::privat::toggle_count = (2UL * frequency * duration) / 1000UL;
    } else { 
        mega::privat::toggle_count = 0; 
    }
}
template<uint8_t PIN> void noTone(void) {
    TIMSK2 &= ~(1 << OCIE2A);
    mega::digitalWrite<PIN>(LOW);
}
template<uint8_t PIN, func_ptr USER_FUNC, uint8_t INT_MODE> void attachInterrupt(void) 
{
    static_assert(INT_MODE < 4, "CHANGE = 1, FALLING = 2, RISING = 3");
    static_assert(USER_FUNC != nullptr, "USER_FUNC must be a non-null function pointer; pass &myISR as USER_FUNC");
    uint8_t oldSREG{SREG};
    cli();
    if (PIN == 21) {
        EICRA &= ~((1 << ISC00) | (1 << ISC01));
        if (INT_MODE == FALLING)     { EICRA |= (1 << ISC01); }
        else if (INT_MODE == RISING) { EICRA |= (1 << ISC01) | (1 << ISC00); }
        else if (INT_MODE == CHANGE) { EICRA |= (1 << ISC00); }
        mega::privat::int_funcs[0] = USER_FUNC;
        EIMSK |= (1 << INT0);
    }
    else if (PIN == 20) {
        EICRA &= ~((1 << ISC10) | (1 << ISC11));
        if (INT_MODE == FALLING)     { EICRA |= (1 << ISC11); }
        else if (INT_MODE == RISING) { EICRA |= (1 << ISC11) | (1 << ISC10); }
        else if (INT_MODE == CHANGE) { EICRA |= (1 << ISC10); }
        mega::privat::int_funcs[1] = USER_FUNC;
        EIMSK |= (1 << INT1);
    }
    else if (PIN == 19) {
        EICRA &= ~((1 << ISC20) | (1 << ISC21));
        if (INT_MODE == FALLING)     { EICRA |= (1 << ISC21); }
        else if (INT_MODE == RISING) { EICRA |= (1 << ISC21) | (1 << ISC20); }
        else if (INT_MODE == CHANGE) { EICRA |= (1 << ISC20); }
        mega::privat::int_funcs[2] = USER_FUNC;
        EIMSK |= (1 << INT2);
    }
    else if (PIN == 18) {
        EICRA &= ~((1 << ISC30) | (1 << ISC31));
        if (INT_MODE == FALLING)     { EICRA |= (1 << ISC31); }
        else if (INT_MODE == RISING) { EICRA |= (1 << ISC31) | (1 << ISC30); }
        else if (INT_MODE == CHANGE) { EICRA |= (1 << ISC30); }
        mega::privat::int_funcs[3] = USER_FUNC;
        EIMSK |= (1 << INT3);
    }
    else if (PIN == 2) {
        EICRB &= ~((1 << ISC40) | (1 << ISC41));
        if (INT_MODE == FALLING)     { EICRB |= (1 << ISC41); }
        else if (INT_MODE == RISING) { EICRB |= (1 << ISC41) | (1 << ISC40); }
        else if (INT_MODE == CHANGE) { EICRB |= (1 << ISC40); }
        mega::privat::int_funcs[4] = USER_FUNC;
        EIMSK |= (1 << INT4);
    }
    else if (PIN == 3) {
        EICRB &= ~((1 << ISC50) | (1 << ISC51));
        if (INT_MODE == FALLING)     { EICRB |= (1 << ISC51); }
        else if (INT_MODE == RISING) { EICRB |= (1 << ISC51) | (1 << ISC50); }
        else if (INT_MODE == CHANGE) { EICRB |= (1 << ISC50); }
        mega::privat::int_funcs[5] = USER_FUNC;
        EIMSK |= (1 << INT5);
    }
    else if ((PIN >= 10 && PIN <= 13) || (PIN >= 50 && PIN <= 53)) {
        PCICR |= (1 << PCIE0);
        uint8_t r_bit{(PIN >= 50 && PIN <= 53) ? (53 - PIN) : (PIN - 6)};
        PCMSK0 |= (1 << r_bit);
        mega::privat::callbacks[PIN] = USER_FUNC;
        mega::privat::modes[PIN] = INT_MODE;
        mega::privat::last_port_B = PINB;
    }
    else if (PIN >= 62 && PIN <= 69) {
        PCICR |= (1 << PCIE2);
        PCMSK2 |= (1 << (PIN - 62));
        mega::privat::callbacks[PIN] = USER_FUNC;
        mega::privat::modes[PIN] = INT_MODE;
        mega::privat::last_port_K = PINK;
    }
    else if (PIN == 0 || PIN == 14 || PIN == 15) {
        PCICR |= (1 << PCIE1);
        if (PIN == 0)       { PCMSK1 |= (1 << PCINT8); }
        else if (PIN == 15) { PCMSK1 |= (1 << PCINT9); }
        else if (PIN == 14) { PCMSK1 |= (1 << PCINT10); }
        mega::privat::callbacks[PIN] = USER_FUNC;
        mega::privat::modes[PIN] = INT_MODE;
        mega::privat::last_port_E = PINE;
        mega::privat::last_port_J = PINJ;
    }
    SREG = oldSREG;
}
template<uint8_t PIN> void detachInterrupt(void) 
{
    uint8_t oldSREG{SREG};
    cli();
    if (PIN == 21) { EIMSK &= ~(1 << INT0); mega::privat::int_funcs[0] = nullptr; }
    else if (PIN == 20) { EIMSK &= ~(1 << INT1); mega::privat::int_funcs[1] = nullptr; }
    else if (PIN == 19) { EIMSK &= ~(1 << INT2); mega::privat::int_funcs[2] = nullptr; }
    else if (PIN == 18) { EIMSK &= ~(1 << INT3); mega::privat::int_funcs[3] = nullptr; }
    else if (PIN == 2)  { EIMSK &= ~(1 << INT4); mega::privat::int_funcs[4] = nullptr; }
    else if (PIN == 3)  { EIMSK &= ~(1 << INT5); mega::privat::int_funcs[5] = nullptr; }
    else if ((PIN >= 10 && PIN <= 13) || (PIN >= 50 && PIN <= 53)) {
        uint8_t r_bit{(PIN >= 50 && PIN <= 53) ? (53 - PIN) : (PIN - 6)};
        PCMSK0 &= ~(1 << r_bit);
        mega::privat::callbacks[PIN] = nullptr;
    }
    else if (PIN >= 62 && PIN <= 69) {
        PCMSK2 &= ~(1 << (PIN - 62));
        mega::privat::callbacks[PIN] = nullptr;
    }
    else if (PIN == 0) {
        PCMSK1 &= ~(1 << PCINT8);
        mega::privat::callbacks[0] = nullptr;
    }
    else if (PIN == 15) {
        PCMSK1 &= ~(1 << PCINT9);
        mega::privat::callbacks[15] = nullptr;
    }
    else if (PIN == 14) {
        PCMSK1 &= ~(1 << PCINT10);
        mega::privat::callbacks[14] = nullptr;
    }
    SREG = oldSREG;
}
#endif