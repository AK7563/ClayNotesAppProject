#ifndef DROPDOWN_MODELS_H
#define DROPDOWN_MODELS_H
#include "../binder.h"

typedef struct DropDownModel DropDownModel;

typedef struct DropDownItem {
    Clay_String title;
    void (*OnItemClick)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData);
    void *arg;
    DropDownModel *model;
    uint8_t index;
} DropDownItem;

struct DropDownModel {
    bool show;
    uint8_t count;
    uint8_t selIdx;
    DropDownItem items[255];
};

#endif