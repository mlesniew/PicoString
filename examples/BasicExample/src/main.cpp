#include <Arduino.h>

#include "PicoString.h"

void setup() {
    Serial.begin(115200);

    Serial.println("PicoString example");

    // Create a PicoString from a flash string literal
    PicoString s1 = F("Hello");

    // Create another PicoString from a regular literal
    PicoString s2 = "world";

    PicoString s3 = String(s1) + s2 + "!";

    // s1 doesn't use any heap memory
    Serial.printf("s1: %s\n", s1.isHeap() ? "heap" : "literal");

    // s2 uses heap memory only on ESP8266 because of its architecture
    Serial.printf("s2: %s\n", s2.isHeap() ? "heap" : "literal");

    // s3 always uses heap, because it was dynamically constructed
    Serial.printf("s3: %s\n", s3.isHeap() ? "heap" : "literal");

    // Assingments of non-heap strings also don't consume heap
    PicoString s4 = s1;
    Serial.printf("s4: %s\n", s4.isHeap() ? "heap" : "literal");

    s3 = s1;
    Serial.printf("s3 after reassignment: %s\n",
                  s3.isHeap() ? "heap" : "literal");

    // A PicoString object itself only needs 4 bytes of memory (+heap allocation
    // if necessary)
    Serial.printf("sizeof(PicoString) = %u\n", sizeof(PicoString));
}

void loop() { delay(1000); }
