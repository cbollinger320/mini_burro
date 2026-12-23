
#include <Zumo32U4.h>

Zumo32U4Encoders encoders;

void setup()
{
    Serial.begin(115200);
}

void loop()
{
    int16_t left = encoders.getCountsAndResetLeft();
    int16_t right = encoders.getCountsAndResetRight();

    Serial.print("ENC,");
    Serial.print(left);
    Serial.print(",");
    Serial.println(right);

    delay(50);
}

