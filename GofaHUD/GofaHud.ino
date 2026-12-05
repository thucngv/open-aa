#include "GofaBle.h"
GofaBle gofaBle;
void setup() {
    Serial.begin(115200);
    delay(300);
    gofaBle.begin();
}
void loop() {
    gofaBle.loop();
    delay(2);
}
