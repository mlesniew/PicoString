#pragma once

#include <Arduino.h>

#include <type_traits>

class PicoString : public Printable {
public:
    PicoString(const nullptr_t) : ptr(nullptr) {}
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

    String toString() const {
        // TODO: String allocations may fail silently; Arduino on ESP lacks a
        // non-exception path
        //       to report allocation failures, so callers will just see empty
        //       strings.
        if (!ptr) {
            return String();
        }

        if (isLiteral(ptr)) {
            return String(reinterpret_cast<const __FlashStringHelper *>(ptr));
        }

        return String(ptr);
    }

    operator String() const { return toString(); }

    size_t printTo(Print & printer) const override {
        if (!ptr) return 0;

        if (isLiteral(ptr)) {
            return printer.print(
                reinterpret_cast<const __FlashStringHelper *>(ptr));
        }

        return printer.print(ptr);
    }

    ~PicoString() { clear(); }

    bool isHeap() const { return ptr && !isLiteral(ptr); }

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
        return isEqual(ptr, other.ptr);
    }

    bool operator==(const char * other) const { return isEqual(ptr, other); }

    bool operator==(const __FlashStringHelper * other) const {
        return isEqual(ptr, reinterpret_cast<const char *>(other));
    }

    bool operator==(const String & other) const {
        return isEqual(ptr, other.c_str());
    }

    template <typename T>
    bool operator!=(T other) const {
        return !(*this == other);
    }

private:
    void clear() {
        if (ptr && !isLiteral(ptr)) {
            free(ptr);
        }
        ptr = nullptr;
    }

    void assign(const char * s) {
        clear();

        if (s) {
            if (isLiteral(s)) {
                ptr = const_cast<char *>(s);
            } else {
                ptr = strdup(s);
                // TODO: strdup() can return nullptr when heap is exhausted;
                // there is no
                //       exception or error channel we can use on ESP targets.
            }
        }
    }

    static bool isEqual(const char * a, const char * b) {
        if (a == b) return true;
        if (!a || !b) return false;
#if defined(ESP8266)
        // We deliberately use pgm_read_byte() for every byte so comparisons
        // stay safe for both heap and PROGMEM strings (slower, but avoids
        // conditional branches).
        while (true) {
            const uint8_t a_char = pgm_read_byte(a++);
            const uint8_t b_char = pgm_read_byte(b++);
            if (a_char != b_char) {
                return false;
            }
            if (a_char == 0) {
                return true;
            }
        }
#else
        return strcmp(a, b) == 0;
#endif
    }

#if defined(ESP8266)
    static bool isLiteral(const char * ptr) {
        return ptr >=
               (const char *)0x40200000;  // && ptr < (const char *)0x40300000;
    }
#elif defined(ESP32)
    static bool isLiteral(const char * ptr) { return esp_ptr_in_drom(ptr); }
#endif

    char * ptr;
};

template <typename T>
using EnableIfPico = typename std::enable_if<
    std::is_same<PicoString, typename std::decay<T>::type>::value, int>::type;

template <typename L, typename R>
using EnableIfPicoPair = typename std::enable_if<
    std::is_same<PicoString, typename std::decay<L>::type>::value &&
        std::is_same<PicoString, typename std::decay<R>::type>::value,
    int>::type;

template <typename T, EnableIfPico<T> = 0>
inline String operator+(T && lhs, const String & rhs) {
    String result = static_cast<const PicoString &>(lhs).toString();
    // TODO: operator+= allocates; we cannot propagate failures without
    // exceptions.
    result += rhs;
    return result;
}

template <typename L, typename R, EnableIfPicoPair<L, R> = 0>
inline String operator+(L && lhs, R && rhs) {
    String result = static_cast<const PicoString &>(lhs).toString();
    // TODO: operator+= allocates; we cannot propagate failures without
    // exceptions.
    result += static_cast<const PicoString &>(rhs).toString();
    return result;
}

template <typename T, EnableIfPico<T> = 0>
inline String operator+(T && lhs, const __FlashStringHelper * rhs) {
    String result = static_cast<const PicoString &>(lhs).toString();
    // TODO: operator+= allocates; we cannot propagate failures without
    // exceptions.
    result += rhs;
    return result;
}

template <typename T, EnableIfPico<T> = 0>
inline String operator+(const __FlashStringHelper * lhs, T && rhs) {
    String result(lhs);
    // TODO: operator+= allocates; we cannot propagate failures without
    // exceptions.
    result += static_cast<const PicoString &>(rhs).toString();
    return result;
}

template <typename T, EnableIfPico<T> = 0>
inline String operator+(T && lhs, const char * rhs) {
    String result = static_cast<const PicoString &>(lhs).toString();
    // TODO: operator+= allocates; we cannot propagate failures without
    // exceptions.
    result += rhs;
    return result;
}

template <typename T, EnableIfPico<T> = 0>
inline String operator+(const char * lhs, T && rhs) {
    String result(lhs);
    // TODO: operator+= allocates; we cannot propagate failures without
    // exceptions.
    result += static_cast<const PicoString &>(rhs).toString();
    return result;
}
