#include "../binder.h"

/* Copy an initial Clay string into an edit-text buffer before first render. */
static void InitEditText(
    EditTextState *state,
    char *buffer,
    size_t capacity,
    Clay_String value
){
    if (state->value != NULL || buffer == NULL || capacity == 0) {
        return;
    }

    size_t length = value.length > 0 ? (size_t)value.length : 0;
    if (value.chars == NULL) {
        length = 0;
    }
    if (length >= capacity) {
        length = capacity - 1;
    }
    for (size_t character = 0; character < length; character++) {
        buffer[character] = value.chars[character];
    }
    buffer[length] = '\0';
    state->value = buffer;
    state->capacity = capacity;
    state->cursorPosition = length;
}

/* Render blocks stored directly in an array. */
void Create_Unt(BlockUnt data[MAX_UNT], size_t size_unt){
    Clay_TextElementConfig content_cfg = CLAY_TEXT_CONFIG({ .fontSize = MARGIN_STD * 3, .textColor = { 0, 0, 0, 255 } });
    Clay_TextElementConfig title_cfg   = CLAY_TEXT_CONFIG({ .fontSize = MARGIN_STD * 4, .textColor = { 0, 0, 0, 255 } });

    
    Clay_Sizing contetn_sizing = {
        CLAY_SIZING_GROW(),
        CLAY_SIZING_GROW()
    };
    Clay_Sizing title_sizing = {
        CLAY_SIZING_GROW(),
        CLAY_SIZING_FIT()
    };
    for (size_t i = 0; i < size_unt; i++){
        BlockUnt *block = &data[i];
        InitEditText(
            &block->titleState,
            block->titleBuffer,
            sizeof(block->titleBuffer),
            block->title
        );
        InitEditText(
            &block->contentState,
            block->contentBuffer,
            sizeof(block->contentBuffer),
            block->content
        );

        Clay_LayoutConfig block_cfg;
        if(block->size != 0){
            block_cfg = (struct Clay_LayoutConfig){
                .sizing  = { CLAY_SIZING_FIXED(block->size), CLAY_SIZING_GROW() },
                .padding = CLAY_PADDING_ALL(PADDING_STD),
                .layoutDirection = CLAY_TOP_TO_BOTTOM
            };
        }
        else if(block->dynamic != 0.0){
            block_cfg = (struct Clay_LayoutConfig){
                .sizing  = { CLAY_SIZING_PERCENT(block->dynamic), CLAY_SIZING_GROW() },
                .padding = CLAY_PADDING_ALL(PADDING_STD),
                .layoutDirection = CLAY_TOP_TO_BOTTOM
            };
        }
        else{
            block_cfg = (struct Clay_LayoutConfig){
                .sizing  = { CLAY_SIZING_GROW(), CLAY_SIZING_GROW() },
                .padding = CLAY_PADDING_ALL(PADDING_STD),
                .layoutDirection = CLAY_TOP_TO_BOTTOM
            };
        }
        CLAY_AUTO_ID({
            .layout = block_cfg,
            .cornerRadius = CLAY_CORNER_RADIUS(MARGIN_STD),
            .backgroundColor = COLOR_WHITE
        }){
            EditText(&block->titleState, title_cfg, title_sizing);
            EditText(&block->contentState, content_cfg, contetn_sizing);
        }
    }
}

/* Render columns stored directly in an array. */
void Create_Col(BlockCol data[MAX_COL], size_t size_col){
    for (size_t i = 0; i < size_col; i++){
        Clay_LayoutConfig container_cfg = {
            .sizing  = { CLAY_SIZING_GROW(), CLAY_SIZING_GROW() },
            .childGap = MARGIN_STD
        };
        int rowSize = data[i].size_row;
        int untSize = data[i].size_unt;

        if(data[i].size != 0){
            container_cfg.sizing  = (Clay_Sizing){ CLAY_SIZING_FIXED(data[i].size), CLAY_SIZING_GROW() };
        }
        else if(data[i].dynamic != 0.0){
            container_cfg.sizing  = (Clay_Sizing){ CLAY_SIZING_PERCENT(data[i].dynamic), CLAY_SIZING_GROW() };
        }
        else{
            container_cfg.sizing  = (Clay_Sizing){ CLAY_SIZING_GROW(), CLAY_SIZING_GROW() };
        }

        //Safety purposes :3
        if(rowSize != 0 && untSize != 0){
            continue;
        }
        else if(rowSize != 0){
            container_cfg.layoutDirection = CLAY_TOP_TO_BOTTOM;
            CLAY_AUTO_ID({
                .layout = container_cfg
            }){
                Create_Row_Ptr(data[i].row, rowSize);
            }
        }
        else if(untSize != 0){
            container_cfg.layoutDirection = CLAY_LEFT_TO_RIGHT;
            CLAY_AUTO_ID({
                .layout = container_cfg
            }){
                Create_Unt(data[i].block, untSize);
            }
        }
    }
    
}

/* Render pointer-backed columns used by nested rows. */
void Create_Col_Ptr(BlockCol *data[MAX_COL], size_t size_col){
    for (size_t i = 0; i < size_col; i++){
        Clay_LayoutConfig container_cfg = {
            .sizing  = { CLAY_SIZING_GROW(), CLAY_SIZING_GROW() },
            .childGap = MARGIN_STD
        };
        int rowSize = data[i]->size_row;
        int untSize = data[i]->size_unt;

        if(data[i]->size != 0){
            container_cfg.sizing  = (Clay_Sizing){ CLAY_SIZING_FIXED(data[i]->size), CLAY_SIZING_GROW() };
        }
        else if(data[i]->dynamic != 0.0){
            container_cfg.sizing  = (Clay_Sizing){ CLAY_SIZING_PERCENT(data[i]->dynamic), CLAY_SIZING_GROW() };
        }
        else{
            container_cfg.sizing  = (Clay_Sizing){ CLAY_SIZING_GROW(), CLAY_SIZING_GROW() };
        }

        //Safety purposes :3
        if(rowSize != 0 && untSize != 0){
            continue;
        }
        else if(rowSize != 0){
            container_cfg.layoutDirection = CLAY_TOP_TO_BOTTOM;
            CLAY_AUTO_ID({
                .layout = container_cfg
            }){
                Create_Row_Ptr(data[i]->row, rowSize);
            }
        }
        else if(untSize != 0){
            container_cfg.layoutDirection = CLAY_LEFT_TO_RIGHT;
            CLAY_AUTO_ID({
                .layout = container_cfg
            }){
                Create_Unt(data[i]->block, untSize);
            }
        }
    }
    
}

/* Render rows stored directly in an array. */
void Create_Row(BlockRow data[MAX_ROW], size_t size_row){
    for (size_t j = 0; j < size_row; j++){
        Clay_LayoutConfig container_cfg = {
            .sizing  = { CLAY_SIZING_GROW(), CLAY_SIZING_GROW() },
            .childGap = MARGIN_STD
        };
        int colSize = data[j].size_col;
        int untSize = data[j].size_unt;

        if(data[j].size != 0){
            container_cfg.sizing  = (Clay_Sizing){ CLAY_SIZING_GROW(), CLAY_SIZING_FIXED(data[j].size) };
        }
        else if(data[j].dynamic != 0.0){
            container_cfg.sizing  = (Clay_Sizing){ CLAY_SIZING_GROW(), CLAY_SIZING_PERCENT(data[j].dynamic) };
        }
        else{
            container_cfg.sizing  = (Clay_Sizing){ CLAY_SIZING_GROW(), CLAY_SIZING_GROW() };
        }

        //Safety purposes :3
        if(colSize != 0 && untSize != 0){
            continue;
        }
        else if(colSize != 0){
            container_cfg.layoutDirection = CLAY_LEFT_TO_RIGHT;
            CLAY_AUTO_ID({
                .layout = container_cfg
            }){
                Create_Col_Ptr(data[j].collumn, colSize);
            }
        }
        else if(untSize != 0){
            container_cfg.layoutDirection = CLAY_LEFT_TO_RIGHT;
            CLAY_AUTO_ID({
                .layout = container_cfg
            }){
                Create_Unt(data[j].block, untSize);
            }
        }
    }
}

/* Render pointer-backed rows used by nested columns. */
void Create_Row_Ptr(BlockRow *data[MAX_ROW], size_t size_row){
    for (size_t j = 0; j < size_row; j++){
        Clay_LayoutConfig container_cfg = {
            .sizing  = { CLAY_SIZING_GROW(), CLAY_SIZING_GROW() },
            .childGap = MARGIN_STD,
        };
        int colSize = data[j]->size_col;
        int untSize = data[j]->size_unt;

        if(data[j]->size != 0){
            container_cfg.sizing  = (Clay_Sizing){ CLAY_SIZING_GROW(), CLAY_SIZING_FIXED(data[j]->size) };
        }
        else if(data[j]->dynamic != 0.0){
            container_cfg.sizing  = (Clay_Sizing){ CLAY_SIZING_GROW(), CLAY_SIZING_PERCENT(data[j]->dynamic) };
        }
        else{
            container_cfg.sizing  = (Clay_Sizing){ CLAY_SIZING_GROW(), CLAY_SIZING_GROW() };
        }

        //Safety purposes :3
        if(colSize != 0 && untSize != 0){
            continue;
        }
        else if(colSize != 0){
            container_cfg.layoutDirection = CLAY_LEFT_TO_RIGHT;
            CLAY_AUTO_ID({
                .layout = container_cfg
            }){
                Create_Col_Ptr(data[j]->collumn, colSize);
            }
        }
        else if(untSize != 0){
            container_cfg.layoutDirection = CLAY_LEFT_TO_RIGHT;
            CLAY_AUTO_ID({
                .layout = container_cfg
            }){
                Create_Unt(data[j]->block, untSize);
            }
        }
    }
}

/* Render the top-level layout for one note tab. */
void Note_Layout(TabModel *tab){
    Clay_LayoutConfig container_cfg = {
        .sizing  = { CLAY_SIZING_GROW(), CLAY_SIZING_GROW() },
        .childGap = MARGIN_STD,
        .layoutDirection = CLAY_LEFT_TO_RIGHT
    };

    int rowSize = tab->size_row;
    int colSize = tab->size_col;
    int untSize = tab->size_unt;
    
    //Safety purposes :3
    if(rowSize != 0){
        container_cfg.layoutDirection = CLAY_TOP_TO_BOTTOM;
        CLAY_AUTO_ID({
            .layout = container_cfg
        }){
            Create_Row(tab->row, rowSize);
        }
    }
    else if(colSize != 0){
        container_cfg.layoutDirection = CLAY_LEFT_TO_RIGHT;
        CLAY_AUTO_ID({
            .layout = container_cfg
        }){
            Create_Col(tab->collumn, colSize);
        }
    }
    else if(untSize != 0){
        container_cfg.layoutDirection = CLAY_LEFT_TO_RIGHT;
        CLAY_AUTO_ID({
            .layout = container_cfg
        }){
            Create_Unt(tab->block, untSize);
        }
    }
}