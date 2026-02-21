// IceDuino.h - Header for IceDuino library

#ifndef ICEDUINO_H
#define ICEDUINO_H

#include <Arduino.h>
#include <SPI.h>

class IceDuino {
public:
    IceDuino(uint8_t csPin, uint8_t resetPin, uint8_t clkPin);
    void begin();
    void reset();
    void set_clk(bool val);
    void spi_write(uint8_t data);
    uint8_t spi_read();
    void spi_write_block(const uint8_t *data, size_t length);
    void spi_read_block(uint8_t *data, size_t length);
    void close();
    void set_cs(bool val);

private:
    uint8_t _csPin;
    uint8_t _resetPin;
    uint8_t _clkPin;
};

#endif // ICEDUINO_H
