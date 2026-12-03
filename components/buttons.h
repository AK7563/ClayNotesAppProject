#ifndef buttons_h
#define buttons_h
#include "../binder.h"

void MainButton(Clay_String buttonText, Clay_Color color, void(*onClick)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData), void *userData);
void TabButton(Clay_String buttonText, Clay_Color color, void(*onClick)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData), void(*onClose)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData), int index);
void AddTabButton();
void DropDownButton(DropDownModel *model, Clay_String buttonText, Clay_Color color);
void DropDownItemButton(Clay_String buttonText,void(*OnClick)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData),void *arg, uint8_t size, uint8_t idx);
void SecondaryButton(void);

#endif