#include "hal/uart_types.h"
#include <Arduino.h>

#ifndef RS485_TX
#define RS485_TX 27
#endif
#ifndef RS485_RX
#define RS485_RX 26
#endif
#ifndef RS485_DIR
#define RS485_DIR 34
#endif

void setup()
{
    Serial.begin(115200);
    Serial1.begin(9600, SERIAL_8N1, RS485_RX, RS485_TX);

    if (!Serial1.setPins(-1, -1, -1, RS485_DIR)) {
        Serial.println("RS485 direction pin configuration failed");
        return;
    }
    if (!Serial1.setMode(UART_MODE_RS485_HALF_DUPLEX)) {
        Serial.println("RS485 half-duplex mode configuration failed");
    }
}

void loop()
{
    while (Serial1.available()) {
        Serial.write(Serial1.read());
    }
    while (Serial.available()) {
        Serial1.write(Serial.read());
    }
}
