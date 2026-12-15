#ifndef EDIT_TEXT_H
#define EDIT_TEXT_H
#include "../binder.h"

/** Renders editable text and an optional cursor marker for its state. */
void EditText(EditTextState *state, Clay_TextElementConfig cfg, Clay_Sizing layout_sizing);
/** Applies a keyboard code point or navigation command to the focused field. */
CLAY_WASM_EXPORT("EditText_HandleKey") void EditText_HandleKey(uint32_t codePoint);
/** Clears focus from the currently edited field. */
CLAY_WASM_EXPORT("EditText_Blur") void EditText_Blur(void);
/** Returns the in-memory address of the focused field's value. */
CLAY_WASM_EXPORT("EditText_GetValuePointer") uint32_t EditText_GetValuePointer(void);
/** Returns the current string length of the focused field. */
CLAY_WASM_EXPORT("EditText_GetValueLength") uint32_t EditText_GetValueLength(void);

#endif