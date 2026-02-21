#ifndef ICEDUINO_H
#define ICEDUINO_H

#include <Arduino.h>
#include <SPI.h>

class IceDuino {
public:
    IceDuino(uint8_t pin_prog_b, uint8_t pin_init_b, uint8_t pin_done, SPIClass &spi = SPI);
    void begin();
    bool programFPGA(const uint8_t *bitstream, size_t length);
    bool isDone();
    bool isInitLow();
    void resetFPGA();

private:
    uint8_t _pin_prog_b;
    uint8_t _pin_init_b;
    uint8_t _pin_done;
    SPIClass &_spi;
    void waitForInitLow();
    void waitForDoneHigh();
};

#endif // ICEDUINO_H
