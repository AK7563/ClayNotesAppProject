#ifndef OVERLAY_MODEL
#define OVERLAY_MODEL
#include "../binder.h"

typedef struct OverlayModel{
    Clay_String title;
    Clay_String content;
    void(*onClick)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData);
    void* clickArg;
} OverlayModel;

#endif