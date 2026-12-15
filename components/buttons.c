#include "buttons.h"
#include "../binder.h"


static DropDownModel *activeDropDownModel;

/* Toggle a dropdown from pointer press and close any other open dropdown. */
static void OnDropDownClick(
    Clay_ElementId elementId,
    Clay_PointerData pointerInfo,
    void *userData
) {
    (void)elementId;
    if (pointerInfo.state != CLAY_POINTER_DATA_PRESSED_THIS_FRAME) {
        return;
    }
    DropDownModel *model = userData;
    if (activeDropDownModel == model && model->show) {
        model->show = false;
        activeDropDownModel = NULL;
        return;
    }
    if (activeDropDownModel != NULL) {
        activeDropDownModel->show = false;
    }
    model->show = true;
    activeDropDownModel = model;
}

/* Select a dropdown item and invoke its callback. */
static void OnDropDownItemClick(
    Clay_ElementId elementId,
    Clay_PointerData pointerInfo,
    void *userData
) {
    if (pointerInfo.state != CLAY_POINTER_DATA_PRESSED_THIS_FRAME) {
        return;
    }
    DropDownItem *item = userData;
    DropDownModel *model = item->model;
    if (model == NULL) {
        return;
    }
    model->selIdx = item->index;
    model->show = false;
    if (activeDropDownModel == model) {
        activeDropDownModel = NULL;
    }
    if (item->OnItemClick != NULL) {
        item->OnItemClick(elementId, pointerInfo, item->arg);
    }
}

/* Render a general-purpose labeled button. */
void MainButton(
    Clay_String buttonText,
    Clay_Color color,
    void(*onClick)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData),
    void* userData
){
    Clay_TextElementConfig textConfig = CLAY_TEXT_CONFIG({ .fontSize = 24, .textColor = { 0, 0, 0, 255 } });
    CLAY_AUTO_ID({ 
        .layout = { 
            .padding = CLAY_PADDING_ALL(8),
            .sizing = {CLAY_SIZING_GROW(), CLAY_SIZING_FIT()}
        }, 
        .backgroundColor = color,
        .cornerRadius= CLAY_CORNER_RADIUS(PADDING_STD) 
    }) {
        CLAY_TEXT(buttonText, textConfig);
        Clay_OnHover(onClick, userData);
    }
}

/* Render a tab label and optional close control. */
void TabButton(
    Clay_String buttonText, 
    Clay_Color color, 
    void(*onClick)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData), 
    void(*onClose)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData), 
    int index
){
    Clay_TextElementConfig textConfig = CLAY_TEXT_CONFIG({ .fontSize = 24, .textColor = { 0, 0, 0, 255 } });
    CLAY_AUTO_ID({ 
        .layout = { 
            .padding = CLAY_PADDING_ALL(8),
            .sizing          = { 
                CLAY_SIZING_FIT(SIZE_BTN_DESK, 0), 
                CLAY_SIZING_FIT() 
            },
            .layoutDirection = CLAY_LEFT_TO_RIGHT,
            .childAlignment = CLAY_ALIGN_X_CENTER,
            .childGap = MARGIN_STD
        }, 
        .backgroundColor = color,
        .cornerRadius= (onClose != NULL) ? (Clay_CornerRadius){8, 0, 0, 0} : (Clay_CornerRadius){8, 8, 0, 0} 
    }) {
        CLAY_TEXT(buttonText, textConfig);
        Clay_OnHover(onClick, (void *)(intptr_t)index);
    }
    if(onClose != NULL){
        CLAY_AUTO_ID({ 
            .layout = { 
                .padding = CLAY_PADDING_ALL(8),
                .sizing          = { 
                    CLAY_SIZING_FIT(), 
                    CLAY_SIZING_FIT() 
                },
                .layoutDirection = CLAY_LEFT_TO_RIGHT,
                .childAlignment = CLAY_ALIGN_X_CENTER,
                .childGap = MARGIN_STD
            }, 
            .backgroundColor = color,
            .cornerRadius= {0, 8, 0, 0} 
        }) {
            Clay_OnHover(onClose, (void *)(intptr_t)index);
            CLAY_TEXT(CLAY_STRING("x"), textConfig);
        }
    }
}

/* Render the plus control used to add a tab. */
void AddTabButton(){
    Clay_TextElementConfig textConfig = CLAY_TEXT_CONFIG({ .fontSize = 24, .textColor = { 0, 0, 0, 255 } });
    CLAY_AUTO_ID({ 
        .layout = { 
            .padding = CLAY_PADDING_ALL(8),
            .sizing          = { 
                CLAY_SIZING_FIT(), 
                CLAY_SIZING_FIT() 
            }
            
        }, 
        .backgroundColor = COLOR_DETAIL,
        .cornerRadius= {8, 8, 0, 0} 
    }) {
        CLAY_TEXT(CLAY_STRING("+"), textConfig);
    }
}

/* Render the floating list of dropdown items. */
static void DropDownList(DropDownModel *model) {
    Clay_FloatingElementConfig floatingConfig = {
        .attachPoints = {
            .element = CLAY_ATTACH_POINT_LEFT_TOP,
            .parent = CLAY_ATTACH_POINT_LEFT_BOTTOM
        },
        .attachTo = CLAY_ATTACH_TO_PARENT
    };
    Clay_LayoutConfig layoutConfig = {
        .layoutDirection = CLAY_TOP_TO_BOTTOM,
        .sizing = {
            CLAY_SIZING_FIXED(SIZE_BTN_DESK),
            CLAY_SIZING_FIT()
        }
    };
    CLAY(CLAY_ID("DropDown"), {
        .layout = layoutConfig,
        .floating = floatingConfig,
        .cornerRadius = PADDING_STD
    }) {
        for (size_t i = 0; i < model->count; i++) {
            DropDownItem *item = &model->items[i];
            item->model = model;
            item->index = (uint8_t)i;
            DropDownItemButton(
                item->title,
                OnDropDownItemClick,
                item,
                model->count,
                (uint8_t)i
            );
        }
    }
}

/* Render a dropdown trigger and open its item list when selected. */
void DropDownButton(
    DropDownModel *model,
    Clay_String buttonText,
    Clay_Color color
) {
    if (model == NULL) {
        return;
    }
    MainButton(buttonText, color, OnDropDownClick, model);
    if (model->show && model->count > 0) {
        DropDownList(model);
    }
}

/* Render one dropdown item with a corner radius based on its position. */
void DropDownItemButton(
    Clay_String buttonText,
    void(*OnClick)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData),
    void *arg,
    uint8_t size,
    uint8_t idx
){
    Clay_CornerRadius radius = 
        (idx != 0 && idx != size - 1) ? 
        (Clay_CornerRadius){0,0,0,0} : 
        (idx == 0) ? (Clay_CornerRadius){PADDING_STD, PADDING_STD, 0 , 0} :
        (Clay_CornerRadius){0, 0, PADDING_STD, PADDING_STD};
    
    Clay_TextElementConfig textConfig = CLAY_TEXT_CONFIG({ .fontSize = 24, .textColor = { 0, 0, 0, 255 } });
    CLAY_AUTO_ID({ 
        .layout = { 
            .padding = CLAY_PADDING_ALL(8),
            .sizing  = {CLAY_SIZING_GROW(), CLAY_SIZING_FIT()}
        }, 
        .backgroundColor = COLOR_ACCENT,
        .cornerRadius = radius
    }) {
        CLAY_TEXT(buttonText, textConfig);
        Clay_OnHover(OnClick, arg);
    }
}

/* Render the secondary button variant. */
void SecondaryButton(void){

}