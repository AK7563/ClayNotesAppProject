#ifndef EDIT_TEXT_STATE_H
#define EDIT_TEXT_STATE_H

#include <stddef.h>

#define EDIT_TEXT_DISPLAY_CAPACITY 1025
#define EDIT_TEXT_KEY_LEFT  0x110000u
#define EDIT_TEXT_KEY_RIGHT 0x110001u
#define EDIT_TEXT_KEY_HOME  0x110002u
#define EDIT_TEXT_KEY_END   0x110003u
#define EDIT_TEXT_KEY_DELETE 0x110004u

typedef struct {
    // Keep both the state and value buffer alive while the field is rendered.
    char *value;
    // Includes space for the null terminator.
    size_t capacity;
    size_t cursorPosition;
    char displayValue[EDIT_TEXT_DISPLAY_CAPACITY];
} EditTextState;

#endif
