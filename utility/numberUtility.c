#include "numberUtility.h"
#include "stringUtility.h"

/* Parse digits with an optional decimal point into a positive float. */
bool ParseControlNumber(const char *text, bool allowDecimal, float *result) {
    if (text == NULL || result == NULL) {
        return false;
    }

    size_t length = StringLength(text);
    float value = 0.0f;
    bool sawDigit = false;
    bool afterDecimal = false;
    float decimalPlace = 0.1f;
    for (size_t i = 0; i < length; i++) {
        char character = text[i];
        if (character >= '0' && character <= '9') {
            sawDigit = true;
            if (afterDecimal) {
                value += (float)(character - '0') * decimalPlace;
                decimalPlace *= 0.1f;
            } else {
                value = value * 10.0f + (float)(character - '0');
                if (value > 1000000.0f) {
                    return false;
                }
            }
        } else if (character == '.' && allowDecimal && !afterDecimal) {
            afterDecimal = true;
        } else {
            return false;
        }
    }
    if (!sawDigit || (afterDecimal && text[length - 1] == '.')) {
        return false;
    }
    *result = value;
    return true;
}

/* Append a decimal number to an existing label buffer. */
void AppendLabelNumber(char *output, size_t *length, size_t value) {
    char reversed[16];
    size_t digits = 0;
    do {
        reversed[digits++] = (char)('0' + value % 10);
        value /= 10;
    } while (value > 0 && digits < sizeof(reversed));
    while (digits > 0) {
        output[(*length)++] = reversed[--digits];
    }
}
