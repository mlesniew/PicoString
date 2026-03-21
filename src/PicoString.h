#pragma once

#include <Arduino.h>

class PicoString : public Printable {
public:
    PicoString(const char * s = nullptr) : ptr(nullptr) { assign(s); }
    PicoString(const __FlashStringHelper * s)
        : PicoString(reinterpret_cast<const char *>(s)) {}
    PicoString(const String & s) : PicoString(s.c_str()) {}

    PicoString(const PicoString & other) : ptr(nullptr) { assign(other.ptr); }
    PicoString(PicoString && other) noexcept : ptr(other.ptr) {
        other.ptr = nullptr;
    }

    PicoString & operator=(const PicoString & other) {
        if (this == &other) {
            return *this;
        }

        assign(other.ptr);
        return *this;
    }

    PicoString & operator=(PicoString && other) noexcept {
        if (this == &other) {
            return *this;
        }

        clear();
        ptr = other.ptr;
        other.ptr = nullptr;
        return *this;
    }

    PicoString & operator=(const char * s) {
        assign(s);
        return *this;
    }

    PicoString & operator=(const __FlashStringHelper * s) {
        assign(reinterpret_cast<const char *>(s));
        return *this;
    }

    PicoString & operator=(const String & s) {
        assign(s.c_str());
        return *this;
    }

    operator String() const {
        if (!ptr) return String();

        if (is_literal(ptr)) {
            return String(reinterpret_cast<__FlashStringHelper *>(ptr));
        } else {
            return String(ptr);
        }
    }

    size_t printTo(Print & printer) const override {
        if (!ptr) return 0;

        if (is_literal(ptr)) {
            return printer.print(
                reinterpret_cast<const __FlashStringHelper *>(ptr));
        }

        return printer.print(ptr);
    }

    ~PicoString() { clear(); }

    bool isHeap() const { return ptr && !is_literal(ptr); }

    size_t length() const {
        if (!ptr) return 0;
#if defined(ESP8266)
        // safe even for heap, just a bit slower
        return strlen_P(ptr);
#elif defined(ESP32)
        return strlen(ptr);
#endif
    }

    bool isEmpty() const { return length() == 0; }

    bool operator==(const PicoString & other) const {
        return is_equal(ptr, other.ptr);
    }

    bool operator==(const char * other) const { return is_equal(ptr, other); }

    bool operator==(const __FlashStringHelper * other) const {
        return is_equal(ptr, reinterpret_cast<const char *>(other));
    }

    bool operator==(const String & other) const {
        return is_equal(ptr, other.c_str());
    }

    template <typename T>
    bool operator!=(T other) const {
        return !(*this == other);
    }

private:
    void clear() {
        if (ptr && !is_literal(ptr)) {
            free(ptr);
        }
        ptr = nullptr;
    }

    void assign(const char * s) {
        clear();

        if (s) {
            if (is_literal(s)) {
                ptr = const_cast<char *>(s);
            } else {
                ptr = strdup(s);
            }
        }
    }

    static bool is_equal(const char * a, const char * b) {
        if (a == b) return true;
        if (!a || !b) return false;
#if defined(ESP8266)
        // On ESP8266, the 2nd argument to strcmp_P is the string in flash,
        // the 1st one must be in RAM.
        if (!is_literal(a) && !is_literal(b)) {
            // both on heap
            return strcmp(a, b) == 0;
        } else if (!is_literal(a) && is_literal(b)) {
            // a is heap, b is literal
            return strcmp_P(a, b) == 0;
        } else if (is_literal(a) && !is_literal(b)) {
            // a is literal, b is heap,
            return strcmp_P(b, a) == 0;
        } else {  // is_literal(a) && is_literal(b)
            // both literals, must copy one to RAM to compare
            String a_copy =
                String(reinterpret_cast<const __FlashStringHelper *>(a));
            return strcmp_P(a_copy.c_str(), b) == 0;
        }
#else
        return strcmp(a, b) == 0;
#endif
    }

#if defined(ESP8266)
    static bool is_literal(const char * ptr) {
        return ptr >=
               (const char *)0x40200000;  // && ptr < (const char *)0x40300000;
    }
#elif defined(ESP32)
    static bool is_literal(const char * ptr) { return esp_ptr_in_drom(ptr); }
#endif

    char * ptr;
};

#ifdef ESP8266
inline String operator+(const String & a, const PicoString & b) {
    return a + String(b);
}

inline String operator+(const PicoString & a, const String & b) {
    return String(a) + b;
}

inline String operator+(const PicoString & a, const PicoString & b) {
    return String(a) + String(b);
}

inline String operator+(const PicoString & a, const __FlashStringHelper * b) {
    return String(a) + String(b);
}
#endif

inline String operator+(const __FlashStringHelper * a, const PicoString & b) {
    return String(a) + String(b);
}
