#include <Arduino.h>
#include <PicoString.h>

void printString(const __FlashStringHelper * label, const String & value) {
    Serial.print(label);
    Serial.print(F(": "));
    Serial.println(value);
}

void printPico(const __FlashStringHelper * label, const PicoString & value) {
    Serial.print(label);
    Serial.print(F(": "));
    Serial.println(value);
    Serial.printf("    storage: %s\n", value.isHeap() ? "heap" : "PROGMEM");
}

void setup() {
    Serial.begin(115200);
    delay(5000);

    Serial.println();
    Serial.println(F("PicoString concatenation demo"));

    PicoString pico_progmem = F(" Pico PROGMEM ");
    PicoString pico_literal = " Pico Literal ";
    String arduino_string = String(" Arduino String ");
    const char * cstring = " raw C-string ";
    const __FlashStringHelper * flashChunk = F(" __FlashStringHelper ");

    // Demonstrate Strings returned from every operator+ combination
    String pico_plus_cstring = pico_progmem + cstring;
    String raw_plus_pico = cstring + pico_progmem;
    String pico_plus_string = pico_progmem + arduino_string;
    String string_plus_pico = arduino_string + pico_progmem;
    String pico_plus_flash = pico_progmem + flashChunk;
    String flash_plus_pico = flashChunk + pico_progmem;
    String pico_plus_pico = pico_progmem + pico_literal;

    printString(F("Pico + cstring"), pico_plus_cstring);
    printString(F("cstring + Pico"), raw_plus_pico);
    printString(F("Pico + Arduino String"), pico_plus_string);
    printString(F("Arduino String + Pico"), string_plus_pico);
    printString(F("Pico + __FlashStringHelper"), pico_plus_flash);
    printString(F("__FlashStringHelper + Pico"), flash_plus_pico);
    printString(F("Pico + Pico"), pico_plus_pico);

    // Store concatenation results back into PicoString instances
    PicoString pico_plus_cstring_as_pico = pico_progmem + cstring;
    PicoString pico_from_string = arduino_string + pico_progmem;
    PicoString pico_from_flash = pico_progmem + flashChunk;
    PicoString pico_from_pico = pico_progmem + pico_literal;

    printPico(F("Pico <= (Pico + cstring)"), pico_plus_cstring_as_pico);
    printPico(F("Pico <= (Arduino String + Pico)"), pico_from_string);
    printPico(F("Pico <= (__FlashStringHelper + Pico)"), pico_from_flash);
    printPico(F("Pico <= (Pico + Pico)"), pico_from_pico);

    // Regular concatenation works as usual
    String concat1 = String("Foo") + String("Bar");
    String concat2 = String("Foo") + F("Bar");
    String concat3 = String("Foo") + "Bar";

    Serial.println();
    Serial.println(F("Done."));
}

void loop() { delay(1000); }
