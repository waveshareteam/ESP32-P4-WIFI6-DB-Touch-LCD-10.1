#include <Arduino.h>

#ifndef RS232_TX
#define RS232_TX 28
#endif
#ifndef RS232_RX
#define RS232_RX 29
#endif

void setup()
{
    Serial.begin(115200);
    Serial2.begin(9600, SERIAL_8N1, RS232_RX, RS232_TX);
    Serial.println("RS232 serial bridge started");
}

void loop()
{
    while (Serial2.available()) {
        Serial.write(Serial2.read());
    }
    while (Serial.available()) {
        Serial2.write(Serial.read());
    }
}
