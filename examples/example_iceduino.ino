#include <IceDuino.h>

// Define pins for CS, RESET, CLK
#define CS_PIN 10
#define RESET_PIN 9
#define CLK_PIN 8

IceDuino iceduino(CS_PIN, RESET_PIN, CLK_PIN);

void setup() {
    // Initialize SPI and pins
    iceduino.begin();

    // Hardware reset of device
    iceduino.reset();

    // Example: write a byte via SPI
    iceduino.spi_write(0xAB);

    // Example: read a byte via SPI
    uint8_t val = iceduino.spi_read();

    // Example: write a block of bytes
    uint8_t dataToWrite[3] = {0x01, 0x02, 0x03};
    iceduino.spi_write_block(dataToWrite, 3);

    // Example: read a block of bytes
    uint8_t dataToRead[3];
    iceduino.spi_read_block(dataToRead, 3);

    // Example: program FPGA with bitstream data
    // Normally, bitstream data would be loaded from a file or embedded array
    const uint8_t fpga_bitstream[] = {0xAA, 0xBB, 0xCC, 0xDD};
    iceduino.program_fpga(fpga_bitstream, sizeof(fpga_bitstream));

    // Close SPI when done
    iceduino.close();
}

void loop() {
    // Main loop code here
}
