#ifndef windows_h
#define windows_h

#include "../binder.h"
/** Renders the main framed window and optionally its side menu. */
void WindowMain(void (children)(TabModel *tab), TabModel *tab, MenuState menuState);
/** Renders a titled custom-content window inside the side menu. */
void WindowSide(void (child)(void), Clay_String title);
/** Renders the tab strip and the currently selected tab window. */
void TabbedWindow(TabNoteModel tabs[], int tab_count, int tab_index, void(*OnAddTabClicked)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData));
#endif