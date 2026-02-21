#include "IceDuino.h"

IceDuino::IceDuino(uint8_t pin_prog_b, uint8_t pin_init_b, uint8_t pin_done, SPIClass &spi) :
    _pin_prog_b(pin_prog_b), _pin_init_b(pin_init_b), _pin_done(pin_done), _spi(spi) {}

void IceDuino::begin() {
    pinMode(_pin_prog_b, OUTPUT);
    pinMode(_pin_init_b, INPUT);
    pinMode(_pin_done, INPUT);
    _spi.begin();
}

void IceDuino::resetFPGA() {
    digitalWrite(_pin_prog_b, LOW);
    delay(10);
    digitalWrite(_pin_prog_b, HIGH);
    waitForInitLow();
}

bool IceDuino::isInitLow() {
    return digitalRead(_pin_init_b) == LOW;
}

bool IceDuino::isDone() {
    return digitalRead(_pin_done) == HIGH;
}

void IceDuino::waitForInitLow() {
    while(digitalRead(_pin_init_b) != LOW) {
        delay(1);
    }
}

void IceDuino::waitForDoneHigh() {
    while(digitalRead(_pin_done) != HIGH) {
        delay(1);
    }
}

bool IceDuino::programFPGA(const uint8_t *bitstream, size_t length) {
    resetFPGA();
    _spi.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
    for (size_t i = 0; i < length; i++) {
        _spi.transfer(bitstream[i]);
    }
    _spi.endTransaction();
    waitForDoneHigh();
    return isDone();
}

