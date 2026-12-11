#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

static const uint8_t codes[] = {0,64,128,192,255,247,48,122};
static uint16_t elapsed;
static uint8_t index_value;
static uint8_t ramp;

ISR(TIMER1_COMPA_vect)
{
    if (index_value < sizeof codes) {
        if (++elapsed == 500) {
            elapsed = 0;
            ++index_value;
            PORTB = index_value < sizeof codes ? codes[index_value] : 0;
        }
    } else {
        PORTB = ++ramp;
    }
}

int main(void)
{
    DDRB = 0xff;
    PORTB = 0;
    OCR1A = 124;
    TIMSK = (1 << OCIE1A);
    TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10);
    sei();
    for (;;) {}
}
