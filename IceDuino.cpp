// IceDuino.cpp - Implementation for IceDuino library

#include "IceDuino.h"

IceDuino::IceDuino(uint8_t csPin, uint8_t resetPin, uint8_t clkPin)
    : _csPin(csPin), _resetPin(resetPin), _clkPin(clkPin) {}

void IceDuino::begin() {
    pinMode(_csPin, OUTPUT);
    pinMode(_resetPin, OUTPUT);
    pinMode(_clkPin, OUTPUT);

    digitalWrite(_csPin, HIGH);
    digitalWrite(_resetPin, HIGH);
    digitalWrite(_clkPin, LOW);

    SPI.begin();
}

void IceDuino::reset() {
    digitalWrite(_resetPin, LOW);
    delay(10);
    digitalWrite(_resetPin, HIGH);
    delay(10);
}

void IceDuino::set_clk(bool val) {
    digitalWrite(_clkPin, val ? HIGH : LOW);
}

void IceDuino::spi_write(uint8_t data) {
    digitalWrite(_csPin, LOW);
    SPI.transfer(data);
    digitalWrite(_csPin, HIGH);
}

uint8_t IceDuino::spi_read() {
    digitalWrite(_csPin, LOW);
    uint8_t val = SPI.transfer(0x00);
    digitalWrite(_csPin, HIGH);
    return val;
}

void IceDuino::spi_write_block(const uint8_t *data, size_t length) {
    digitalWrite(_csPin, LOW);
    for (size_t i = 0; i < length; i++) {
        SPI.transfer(data[i]);
    }
    digitalWrite(_csPin, HIGH);
}

void IceDuino::spi_read_block(uint8_t *data, size_t length) {
    digitalWrite(_csPin, LOW);
    for (size_t i = 0; i < length; i++) {
        data[i] = SPI.transfer(0x00);
    }
    digitalWrite(_csPin, HIGH);
}

void IceDuino::close() {
    SPI.end();
}

void IceDuino::set_cs(bool val) {
    digitalWrite(_csPin, val ? HIGH : LOW);
}

// Program FPGA by writing bitstream data over SPI
void IceDuino::program_fpga(const uint8_t *bitstream, size_t length) {
    digitalWrite(_csPin, LOW);
    for (size_t i = 0; i < length; ++i) {
        SPI.transfer(bitstream[i]);
    }
    digitalWrite(_csPin, HIGH);
}

