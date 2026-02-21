#include <IceDuino.h>

IceDuino iceduino;

void setup() {
    iceduino.begin();
    iceduino.fill(0x000000); // Clear display
    iceduino.setBrightness(128); // Set brightness
    iceduino.setPixel(0, 0, 0xFFFFFF); // Set one pixel white
    iceduino.show();
}

void loop() {
    // Main loop code
}
