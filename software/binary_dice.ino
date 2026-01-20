#include <Arduino.h>
#include <EEPROM.h>

uint16_t generator_state;
uint8_t last_number = 0;
uint16_t seed;

uint8_t next_number(void) {
    generator_state = (generator_state >> 1) ^ ( -(generator_state & 1) & 0xB400);
    return (generator_state % 15) + 1; 
}

void print_number(uint8_t v) {
    PORTB &= ~((1 << PB0) | (1 << PB1) | (1 << PB2) | (1 << PB4));

    if (v & 1) {
        PORTB |= (1 << PB0);
    }
    
    if (v & 2) {
        PORTB |= (1 << PB1);
    }

    if (v & 4){
        PORTB |= (1 << PB2);
    }

    if (v & 8) {
        PORTB |= (1 << PB4);
    }
}

bool press_button(void) {
    static bool was_down = false;
    bool is_down = !(PINB & (1 << PB3));

    if (is_down && !was_down) {
        delay(20);
        was_down = true;
        return true;
    }

    if (!is_down) {
        was_down = false;
    }

    return false;
}

void setup() {
    DDRB |= (1 << PB0) | (1 << PB1) | (1 << PB2) | (1 << PB4);
    DDRB &= ~(1 << PB3);
    PORTB |= (1 << PB3);

    EEPROM.get(0, seed);

    if (seed == 0xFFFF || seed == 0)
        seed = 0xA5C3;

    seed += 0x137;
    EEPROM.put(0, seed);

    generator_state = seed;
}

void loop() {
    if (press_button()) {
        uint8_t number;
        do {
            number = next_number();
        } while (number == last_number);

        last_number = number;
        print_number(number);
    }
}
