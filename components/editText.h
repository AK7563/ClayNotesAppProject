#ifndef EDIT_TEXT_H
#define EDIT_TEXT_H
#include "../binder.h"

void EditText(EditTextState *state, Clay_TextElementConfig cfg, Clay_Sizing layout_sizing);
CLAY_WASM_EXPORT("EditText_HandleKey") void EditText_HandleKey(uint32_t codePoint);
CLAY_WASM_EXPORT("EditText_Blur") void EditText_Blur(void);
CLAY_WASM_EXPORT("EditText_GetValuePointer") uint32_t EditText_GetValuePointer(void);
CLAY_WASM_EXPORT("EditText_GetValueLength") uint32_t EditText_GetValueLength(void);

#endif