#ifndef window_models_h
#define window_models_h

#include "../binder.h"

typedef struct WindowTab{
    Clay_String title;
    void(*child_layout)(void);
    void(*onClick)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData);
} WindowTab;

typedef struct TabNoteModel{
    TabModel tab;
    MenuState menu;
    void(*child_layout)(TabModel *);
    void(*onClick)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData);
    void(*onClose)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData);
    
} TabNoteModel;

#endif