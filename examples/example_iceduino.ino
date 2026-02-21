#include "../IceDuino.h"

// Example FPGA bitstream header file
#include "fpga_bitstream.h"  // Replace with actual generated header file name

void setup() {
  Serial.begin(115200);
  Serial.println("Starting IceDuino example...");

  // Initialize IceDuino with FPGA bitstream
  IceDuino.begin(fpga_bitstream, fpga_bitstream_len);

  Serial.println("FPGA initialized.");
}

void loop() {
  // Example usage, toggle an LED or interact with FPGA pins
  // For demonstration, just print a heartbeat message
  Serial.println("IceDuino running...");
  delay(1000);
}
