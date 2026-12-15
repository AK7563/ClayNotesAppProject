#ifndef buttons_h
#define buttons_h
#include "../binder.h"

/** Renders a growing button with a text label and hover callback. */
void MainButton(Clay_String buttonText, Clay_Color color, void(*onClick)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData), void *userData);
/** Renders a tab button, optionally including a close button. */
void TabButton(Clay_String buttonText, Clay_Color color, void(*onClick)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData), void(*onClose)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData), int index);
/** Renders the add-tab control. */
void AddTabButton();
/** Renders a dropdown trigger and its open item list. */
void DropDownButton(DropDownModel *model, Clay_String buttonText, Clay_Color color);
/** Renders one selectable item in a dropdown list. */
void DropDownItemButton(Clay_String buttonText,void(*OnClick)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData),void *arg, uint8_t size, uint8_t idx);
/** Renders the compact secondary button style. */
void SecondaryButton(void);

#endif