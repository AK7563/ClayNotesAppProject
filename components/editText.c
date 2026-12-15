#include "../binder.h"

static EditTextState *focusedEditText;

/* Return the length of a bounded, null-terminated UTF-8 string. */
static size_t EditText_Length(const char *text, size_t capacity) {
    size_t length = 0;
    while (length < capacity && text[length] != '\0') {
        length++;
    }
    return length;
}

/* Move a cursor index back to the start of the previous UTF-8 character. */
static size_t EditText_PreviousCharacter(const char *text, size_t position) {
    if (position == 0) {
        return 0;
    }
    position--;
    while (position > 0 && ((unsigned char)text[position] & 0xC0) == 0x80) {
        position--;
    }
    return position;
}

/* Move a cursor index forward to the start of the next UTF-8 character. */
static size_t EditText_NextCharacter(const char *text, size_t length, size_t position) {
    if (position >= length) {
        return length;
    }
    position++;
    while (position < length && ((unsigned char)text[position] & 0xC0) == 0x80) {
        position++;
    }
    return position;
}

/* Delete a range and shift the remaining text to the start position. */
static void EditText_DeleteRange(char *text, size_t length, size_t start, size_t end) {
    size_t destination = start;
    for (size_t source = end; source <= length; source++) {
        text[destination++] = text[source];
    }
}

/* Focus an edit field when its rendered element receives a pointer press. */
static void EditText_OnHover(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData) {
    (void)elementId;
    if (pointerInfo.state == CLAY_POINTER_DATA_PRESSED_THIS_FRAME) {
        focusedEditText = (EditTextState *)userData;
    }
}

/* Render editable text with focus styling and a visible cursor. */
void EditText(EditTextState *state, Clay_TextElementConfig cfg, Clay_Sizing layout_sizing) {
    if (state == NULL || state->value == NULL || state->capacity == 0) {
        return;
    }

    bool focused = focusedEditText == state;
    size_t length = EditText_Length(state->value, state->capacity);
    const char *displayValue = state->value;
    size_t displayLength = length;
    if (focused && length + 2 <= sizeof(state->displayValue)) {
        size_t cursor = state->cursorPosition;
        if (cursor > length) {
            cursor = length;
        }
        while (cursor > 0 && cursor < length &&
            ((unsigned char)state->value[cursor] & 0xC0) == 0x80) {
            cursor--;
        }
        state->cursorPosition = cursor;
        size_t output = 0;
        for (size_t i = 0; i < cursor; i++) {
            state->displayValue[output++] = state->value[i];
        }
        state->displayValue[output++] = '|';
        for (size_t i = cursor; i < length; i++) {
            state->displayValue[output++] = state->value[i];
        }
        state->displayValue[output] = '\0';
        displayValue = state->displayValue;
        displayLength = output;
    }
    Clay_String text = {
        .isStaticallyAllocated = false,
        .length = (int32_t)displayLength,
        .chars = displayValue
    };
    Clay_Color backgroundColor = focused ? (Clay_Color)COLOR_PRIMARY : (Clay_Color)COLOR_WHITE;
    Clay_Sizing _sizing = (length == 0 && focused) ? (Clay_Sizing){CLAY_SIZING_GROW(), CLAY_SIZING_FIT(MARGIN_STD)} : layout_sizing;

    CLAY_AUTO_ID({
        .layout = {
            .sizing = _sizing
        },
        .backgroundColor = backgroundColor,
        .cornerRadius = CLAY_CORNER_RADIUS(4),
    }) {
        Clay_OnHover(EditText_OnHover, state);
        CLAY_TEXT(text, cfg);
    }
}

CLAY_WASM_EXPORT("EditText_HandleKey")
/* Apply text insertion, deletion, and cursor commands to the focused field. */
void EditText_HandleKey(uint32_t codePoint) {
    if (focusedEditText == NULL || focusedEditText->value == NULL || focusedEditText->capacity == 0) {
        return;
    }

    char *value = focusedEditText->value;
    size_t capacity = focusedEditText->capacity;
    size_t length = EditText_Length(value, capacity);
    size_t cursor = focusedEditText->cursorPosition;
    if (cursor > length) {
        cursor = length;
    }
    while (cursor > 0 && cursor < length &&
        ((unsigned char)value[cursor] & 0xC0) == 0x80) {
        cursor--;
    }
    focusedEditText->cursorPosition = cursor;

    if (codePoint == 8) {
        if (cursor == 0 || length == capacity) {
            return;
        }
        size_t previous = EditText_PreviousCharacter(value, cursor);
        EditText_DeleteRange(value, length, previous, cursor);
        focusedEditText->cursorPosition = previous;
        return;
    }

    if (codePoint == EDIT_TEXT_KEY_DELETE) {
        size_t next = EditText_NextCharacter(value, length, cursor);
        if (next != cursor && length != capacity) {
            EditText_DeleteRange(value, length, cursor, next);
        }
        return;
    }

    if (codePoint == EDIT_TEXT_KEY_LEFT) {
        focusedEditText->cursorPosition = EditText_PreviousCharacter(value, cursor);
        return;
    }
    if (codePoint == EDIT_TEXT_KEY_RIGHT) {
        focusedEditText->cursorPosition = EditText_NextCharacter(value, length, cursor);
        return;
    }
    if (codePoint == EDIT_TEXT_KEY_HOME) {
        while (cursor > 0 && value[cursor - 1] != '\n') {
            cursor = EditText_PreviousCharacter(value, cursor);
        }
        focusedEditText->cursorPosition = cursor;
        return;
    }
    if (codePoint == EDIT_TEXT_KEY_END) {
        while (cursor < length && value[cursor] != '\n') {
            cursor = EditText_NextCharacter(value, length, cursor);
        }
        focusedEditText->cursorPosition = cursor;
        return;
    }

    if (codePoint == 13) {
        codePoint = '\n';
    }
    if ((codePoint < 32 && codePoint != '\n') ||
        (codePoint >= 0xD800 && codePoint <= 0xDFFF) ||
        codePoint > 0x10FFFF || length == capacity) {
        return;
    }

    uint8_t bytes[4];
    size_t byteCount;
    if (codePoint <= 0x7F) {
        bytes[0] = (uint8_t)codePoint;
        byteCount = 1;
    } else if (codePoint <= 0x7FF) {
        bytes[0] = (uint8_t)(0xC0 | (codePoint >> 6));
        bytes[1] = (uint8_t)(0x80 | (codePoint & 0x3F));
        byteCount = 2;
    } else if (codePoint <= 0xFFFF) {
        bytes[0] = (uint8_t)(0xE0 | (codePoint >> 12));
        bytes[1] = (uint8_t)(0x80 | ((codePoint >> 6) & 0x3F));
        bytes[2] = (uint8_t)(0x80 | (codePoint & 0x3F));
        byteCount = 3;
    } else {
        bytes[0] = (uint8_t)(0xF0 | (codePoint >> 18));
        bytes[1] = (uint8_t)(0x80 | ((codePoint >> 12) & 0x3F));
        bytes[2] = (uint8_t)(0x80 | ((codePoint >> 6) & 0x3F));
        bytes[3] = (uint8_t)(0x80 | (codePoint & 0x3F));
        byteCount = 4;
    }

    if (length + byteCount >= capacity || focusedEditText->cursorPosition > length) {
        return;
    }
    cursor = focusedEditText->cursorPosition;
    for (size_t i = length + 1; i > cursor; i--) {
        value[i + byteCount - 1] = value[i - 1];
    }
    for (size_t i = 0; i < byteCount; i++) {
        value[cursor + i] = (char)bytes[i];
    }
    focusedEditText->cursorPosition = cursor + byteCount;
}

CLAY_WASM_EXPORT("EditText_Blur")
/* Remove focus from the active edit field. */
void EditText_Blur(void) {
    focusedEditText = NULL;
}

CLAY_WASM_EXPORT("EditText_GetValuePointer")
/* Export the address of the focused field value to WebAssembly. */
uint32_t EditText_GetValuePointer(void) {
    if (focusedEditText == NULL || focusedEditText->value == NULL || focusedEditText->capacity == 0) {
        return 0;
    }
    return (uint32_t)(uintptr_t)focusedEditText->value;
}

CLAY_WASM_EXPORT("EditText_GetValueLength")
/* Export the byte length of the focused field value to WebAssembly. */
uint32_t EditText_GetValueLength(void) {
    if (focusedEditText == NULL || focusedEditText->value == NULL || focusedEditText->capacity == 0) {
        return 0;
    }
    return (uint32_t)EditText_Length(focusedEditText->value, focusedEditText->capacity);
}