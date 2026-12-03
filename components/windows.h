#ifndef windows_h
#define windows_h

#include "../binder.h"
void WindowMain(void (children)(TabModel *tab), TabModel *tab, MenuState menuState);
void WindowSide(void (child)(void), Clay_String title);
void TabbedWindow(TabNoteModel tabs[], int tab_count, int tab_index, void(*OnAddTabClicked)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData));
#endif