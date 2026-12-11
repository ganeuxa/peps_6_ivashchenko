#include <avr/interrupt.h>
#include <avr/io.h>
#include <stdint.h>

#if defined(TEST_CODE)
_Static_assert(TEST_CODE >= 0 && TEST_CODE <= 255, "Code must fit PORTB");
#elif defined(MODE_COMMON) || defined(MODE_INDIVIDUAL) || defined(MODE_MEASUREMENT)
#if defined(MODE_COMMON)
static const uint8_t codes[] = {0, 64, 128, 192, 255};
#elif defined(MODE_MEASUREMENT)
static const uint8_t codes[] = {0, 64, 128, 192, 255, 247, 48, 122};
#else
static const uint8_t codes[] = {247, 48, 122};
#endif
#ifdef MODE_MEASUREMENT
#define CODE_DWELL_MS 3500
#else
#define CODE_DWELL_MS 500
#endif

static uint8_t index;
static uint16_t elapsed_ms;

ISR(TIMER1_COMPA_vect)
{
    if (++elapsed_ms == CODE_DWELL_MS) {
        elapsed_ms = 0;
        if (++index == sizeof codes)
            index = 0;
        PORTB = codes[index];
    }
}
#elif defined(MODE_RAMP)
static uint8_t code;

ISR(TIMER1_COMPA_vect)
{
    PORTB = ++code;
}
#else
#error Select a firmware mode
#endif

int main(void)
{
#if defined(TEST_CODE)
    PORTB = TEST_CODE;
#elif defined(MODE_RAMP)
    PORTB = 0;
#else
    PORTB = codes[0];
#endif
    DDRB = 0xff;

#ifndef TEST_CODE
    OCR1A = 124;
    TIMSK = _BV(OCIE1A);
    TCCR1B = _BV(WGM12) | _BV(CS11) | _BV(CS10);
    sei();
#endif

    for (;;) {
    }
}

