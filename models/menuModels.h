#ifndef MENU_MODELS_H
#define MENU_MODELS_H
#include "../binder.h"

typedef struct MenuItem{
    Clay_String name;
    void(*OnItemClick)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData);
} MenuItem;

typedef struct CustomMenu{
    Clay_String title;
    void(*MenuLayout)(void);
} CustomMenu;

typedef struct MenuState{
    bool isMenuOpen;
    bool isSnapShot;
    int  menuCount;
    int  customMenuCount;
    MenuItem   menuItems[MAX_ITM];
    CustomMenu customMenuItems[MAX_ITM];
    void(*OnMenuClick) (Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData);
    void(*OnPrintClick)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData);
} MenuState;

#endif