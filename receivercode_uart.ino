#include <SoftwareSerial.h>

SoftwareSerial espSerial(2, 3);   // RX, TX

void setup()
{
    Serial.begin(9600);
    espSerial.begin(9600);

    Serial.println("Arduino Ready");
}

void loop()
{
    if (espSerial.available())
    {
        String message = espSerial.readStringUntil('\n');

        Serial.print("Received: ");
        Serial.println(message);
    }
}