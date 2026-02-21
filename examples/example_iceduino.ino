#include <IceDuino.h>

IceDuino iceduino;

void setup() {
    iceduino.begin();
}

void loop() {
    iceduino.doSomething();
}
