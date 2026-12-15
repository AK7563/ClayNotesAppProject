#include "stringUtility.h"

/* Measure the length of a null-terminated string. */
size_t StringLength(const char *text) {
    size_t length = 0;
    while (text[length] != '\0') {
        length++;
    }
    return length;
}
