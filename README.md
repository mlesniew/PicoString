# PicoString

PicoString is a tiny, friendly string helper for ESP8266 and ESP32. It
helps you save RAM (especially heap) by avoiding unnecessary copies of
string literals. It's perfect for firmware that prints or compares lots
of constant text.

## Why use PicoString?

- Saves RAM: avoids heap allocations for common literal strings.
- Drop-in friendly: use `PicoString` where you would use `String` when the
	text is a literal.
- Compatible: convert to `String` on demand (`String my = String(pico);`).

## How PicoString behaves

`PicoString` automatically recognizes string literals and strings stored 
in PROGMEM (on ESP8266).  When it can, it references those strings directly
instead of copying them into the heap.  It still allows easy conversions
to `String`.

## Limitations

PicoString is optimized for low memory use rather than speed. In some 
hot paths a plain `String` or a preallocated C buffer may be faster. Use 
PicoString when memory savings matter most.

## Quick start

```cpp
#include <Arduino.h>
#include <PicoString.h>

void setup() {
	Serial.begin(115200);
	while (!Serial) delay(10);

	PicoString p = F("Hello from PicoString!");  // doesn't use heap
	Serial.println(p);

	// Convert to Arduino String when you need it
	String s = String(p);
	Serial.println(s);
}

void loop() {
	delay(1000);
}
```

## PROGMEM and ESP8266

On ESP8266, `PicoString` recognizes `PROGMEM` style literals and avoids copying
them to the heap.  However, these strings must be created with the `F(...)`
macro or with `PSTR`.

## Building the example with PlatformIO

From the repository root:

```bash
# Build for ESP8266 (NodeMCU v2)
platformio run -d examples/BasicExample -e nodemcuv2

# Build for ESP32 (esp32dev)
platformio run -d examples/BasicExample -e esp32dev
```