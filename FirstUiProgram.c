#define CLAY_IMPLEMENTATION
#include "binder.h"

void OnTabClicked     (Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData);
void OnCloseTabClicked(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData);
void OnAddTabClicked  (Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData);
void OnMenuClicked    (Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData);
void OnPrintClicked   (Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData);
void OpenEditTabName  (Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData);
void SaveEditTabName  (Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData);
void CloseOverlay     (Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData);
void AddColumn        (Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData);
static void AddRow(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData);
static void AddBlock(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData);
static bool GetControlParentAt(size_t depth, BlockControlNode *parent);
static bool GetSelectedControlAt(size_t depth, BlockControlNode *selected);
static bool GetDeepestSelectedControl(BlockControlNode *selected);
static void SetBlockControlMessage(const char *message);
static BlockRow *AllocateStoredRows(size_t count);
static BlockCol *AllocateStoredColumns(size_t count);
static void SelectChildControl(size_t parentDepth, size_t childIndex);
static void SelectSizeTarget(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData);
static void SelCtrlType(BlockControlType kind);
static void SelectControlDropdownItem(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData);
static void CloseControlDropdowns(void);
static void SyncSizeEditor(BlockControlNode node);
static void SetBlockSize(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData);
static void BlockControlButton(Clay_String label, void (*onClick)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData), void *userData);
static bool BackupRootRows(size_t tabIndex, TabModel *tab);
static bool BackupRootColumns(size_t tabIndex, TabModel *tab);
void OpenOverlay(OverlayModel model);
void Note_Layout(TabModel *tab);
static void BlockControls(void);

uint8_t tab_idx = 0;
static BlockRow tabRowObj[MAX_TAB][255];
static BlockCol tabColObj[MAX_TAB][255];
static size_t tabRowBackupCount[MAX_TAB];
static size_t tabColumnBackupCount[MAX_TAB];
static char tabNameBuffers[MAX_TAB][128];
static char blockSizeBuffer[32] = "0";
static EditTextState blockSizeState = {
    .value = blockSizeBuffer,
    .capacity = sizeof(blockSizeBuffer)
};
static char editTabNameBuffer[128];
static EditTextState editTabNameState = {
    .value = editTabNameBuffer,
    .capacity = sizeof(editTabNameBuffer)
};
static size_t selectedControlChild[MAX_BLOCK_CONTROL_DEPTH];
static BlockControlType emptyTabControlKind = BLOCK_CONTROL_BLOCK;
static BlockControlNode blockSizeTarget = { .selType = BLOCK_CONTROL_NONE };
static BlockControlType lastSizeEditorKind = BLOCK_CONTROL_NONE;
static void *lastSizeEditorTarget;
static char blockControlMessage[128];
static char blockSelectionLabels[MAX_BLOCK_CONTROL_DEPTH][64];
static char blockDropdownItemLabels[MAX_BLOCK_CONTROL_DEPTH][255][32];
static DropDownModel blockControlDropdowns[MAX_BLOCK_CONTROL_DEPTH];
TabNoteModel notes[MAX_TAB] = {
    {
        .tab  = {
            .title = CLAY_STRING("Welcome Tab"),
            .size_col = 2,
            .collumn = {
                {
                    .size_unt = 1,
                    .block = {
                        {
                            .title = CLAY_STRING("Welcome To Dynamic Notes"),
                            .content = CLAY_STRING("Try writing here")
                        },
                    }
                },
                {
                    .size_row = 2,
                    .row = {
                       &(BlockRow){
                            .size_unt = 1,
                            .block = {
                                {
                                    .title = CLAY_STRING("Or try writing here"),
                                    .content = CLAY_STRING("Maybe even here")
                                }
                            }
                        },
                        &(BlockRow){
                            .size_unt = 1,
                            .block = {
                                {
                                    .title = CLAY_STRING("Every title is customisable"),
                                    .content = CLAY_STRING("You can even add more blocks")
                                }
                            }
                        }
                    },
                    .dynamic = 0.3
                }
            }
        },
        .menu = {
            .isMenuOpen   = false,
            .isSnapShot   = false,
            .OnMenuClick  = OnMenuClicked,
            .OnPrintClick = OnPrintClicked,
            .menuItems = {
                (MenuItem){
                    .name = CLAY_STRING("Edit Tab Name"),
                    .OnItemClick = OpenEditTabName
                },
                (MenuItem){
                    .name = CLAY_STRING("Add Column"),
                    .OnItemClick = AddColumn
                }
            },
            .menuCount = 2,
            .customMenuCount = 1,
            .customMenuItems = {
                (CustomMenu){
                    .title = CLAY_STRING("Block Control"),
                    .MenuLayout = BlockControls
                }
            }
        },
        .child_layout = Note_Layout,
        .onClick = OnTabClicked,
        .onClose = OnCloseTabClicked
    }
};
static bool snapshotFrame   = false;
static bool showOverlay     = false;
static bool showEditTabName = false;
static bool showSizeOverlay = false;
OverlayModel overlay;


#pragma region Tab Control

static void MoveTab(int destIdx, int srcIdx) {
    TabNoteModel *dest = &notes[destIdx];
    TabNoteModel *src = &notes[srcIdx];
    BlockRow *srcRows = tabRowObj[srcIdx];
    BlockRow *destRows = tabRowObj[destIdx];
    BlockCol *srcColumns = tabColObj[srcIdx];
    BlockCol *destColumns = tabColObj[destIdx];

    *dest = *src;
    tabRowBackupCount[destIdx] = tabRowBackupCount[srcIdx];
    tabColumnBackupCount[destIdx] = tabColumnBackupCount[srcIdx];
    if (src->tab.title.chars == tabNameBuffers[srcIdx]) {
        for (size_t i = 0; i < sizeof(tabNameBuffers[destIdx]); i++) {
            tabNameBuffers[destIdx][i] = tabNameBuffers[srcIdx][i];
        }
        dest->tab.title.chars = tabNameBuffers[destIdx];
    }
    for (size_t i = 0; i < 255; i++) {
        destRows[i] = srcRows[i];
        destColumns[i] = srcColumns[i];
        for (size_t j = 0; j < MAX_UNT; j++) {
            CopyBlockText(&destRows[i].block[j], &srcRows[i].block[j]);
            CopyBlockText(&destColumns[i].block[j], &srcColumns[i].block[j]);
        }
    }
    CopyTabTexts(&dest->tab, &src->tab);

    for (size_t i = 0; i < MAX_ROW; i++) {
        RebaseBlockRowColumns(&dest->tab.row[i], src, dest, srcColumns, destColumns);
    }
    for (size_t i = 0; i < 255; i++) {
        RebaseBlockRowColumns(&destRows[i], src, dest, srcColumns, destColumns);
    }
    for (size_t i = 0; i < MAX_COL; i++) {
        RebaseBlockColumnRows(&dest->tab.collumn[i], src, dest, srcRows, destRows);
    }
    for (size_t i = 0; i < 255; i++) {
        RebaseBlockColumnRows(&destColumns[i], src, dest, srcRows, destRows);
    }
}

static bool BackupRootRows(size_t tabIndex, TabModel *tab) {
    size_t base = MAX_ROW + tabRowBackupCount[tabIndex];
    if (base + MAX_ROW > 255) {
        return false;
    }

    BlockRow *backupRows = &tabRowObj[tabIndex][base];
    for (size_t i = 0; i < MAX_ROW; i++) {
        backupRows[i] = tab->row[i];
        for (size_t j = 0; j < MAX_UNT; j++) {
            CopyBlockText(&backupRows[i].block[j], &tab->row[i].block[j]);
        }
    }
    for (size_t columnIndex = 0; columnIndex < MAX_COL; columnIndex++) {
        BlockCol *column = &tab->collumn[columnIndex];
        for (size_t rowIndex = 0; rowIndex < MAX_ROW; rowIndex++) {
            for (size_t sourceRow = 0; sourceRow < MAX_ROW; sourceRow++) {
                if (column->row[rowIndex] == &tab->row[sourceRow]) {
                    column->row[rowIndex] = &backupRows[sourceRow];
                    break;
                }
            }
        }
    }
    size_t storedColumnCount = tabColumnBackupCount[tabIndex];
    for (size_t columnIndex = 0; columnIndex < storedColumnCount; columnIndex++) {
        BlockCol *column = &tabColObj[tabIndex][columnIndex];
        for (size_t rowIndex = 0; rowIndex < MAX_ROW; rowIndex++) {
            for (size_t sourceRow = 0; sourceRow < MAX_ROW; sourceRow++) {
                if (column->row[rowIndex] == &tab->row[sourceRow]) {
                    column->row[rowIndex] = &backupRows[sourceRow];
                    break;
                }
            }
        }
    }
    tabRowBackupCount[tabIndex] += MAX_ROW;
    return true;
}

static bool BackupRootColumns(size_t tabIndex, TabModel *tab) {
    size_t base = tabColumnBackupCount[tabIndex];
    if (base + MAX_COL > 255) {
        return false;
    }

    BlockCol *backupColumns = &tabColObj[tabIndex][base];
    for (size_t i = 0; i < MAX_COL; i++) {
        backupColumns[i] = tab->collumn[i];
        for (size_t j = 0; j < MAX_UNT; j++) {
            CopyBlockText(&backupColumns[i].block[j], &tab->collumn[i].block[j]);
        }
    }
    for (size_t rowIndex = 0; rowIndex < MAX_ROW; rowIndex++) {
        for (size_t columnIndex = 0; columnIndex < MAX_COL; columnIndex++) {
            for (size_t sourceColumn = 0; sourceColumn < MAX_COL; sourceColumn++) {
                if (tab->row[rowIndex].collumn[columnIndex] == &tab->collumn[sourceColumn]) {
                    tab->row[rowIndex].collumn[columnIndex] = &backupColumns[sourceColumn];
                    break;
                }
            }
        }
    }
    for (size_t rowIndex = 0; rowIndex < 255; rowIndex++) {
        for (size_t columnIndex = 0; columnIndex < MAX_COL; columnIndex++) {
            for (size_t sourceColumn = 0; sourceColumn < MAX_COL; sourceColumn++) {
                if (tabRowObj[tabIndex][rowIndex].collumn[columnIndex] == &tab->collumn[sourceColumn]) {
                    tabRowObj[tabIndex][rowIndex].collumn[columnIndex] = &backupColumns[sourceColumn];
                    break;
                }
            }
        }
    }
    tabColumnBackupCount[tabIndex] += MAX_COL;
    return true;
}

#pragma endregion


#pragma region Click Listeners

void OnTabClicked(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData){
    if (pointerInfo.state == CLAY_POINTER_DATA_PRESSED_THIS_FRAME){
        tab_idx = (uint8_t)(intptr_t)userData;
        CloseControlDropdowns();
        for (size_t i = 0; i < MAX_BLOCK_CONTROL_DEPTH; i++) {
            selectedControlChild[i] = 0;
        }
        blockSizeTarget.selType = BLOCK_CONTROL_NONE;
        lastSizeEditorKind = BLOCK_CONTROL_NONE;
        lastSizeEditorTarget = NULL;
        EditText_Blur();
        SetBlockControlMessage("");
    }
}

void CloseTab(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData){
    if (pointerInfo.state == CLAY_POINTER_DATA_PRESSED_THIS_FRAME){
        int idx = (int)(intptr_t)userData;
        int tabCount = 0;
        while (tabCount < MAX_TAB && notes[tabCount].onClick != NULL) {
            tabCount++;
        }
        if (idx < 0 || idx >= tabCount || tabCount <= 1) {
            return;
        }

        EditText_Blur();
        uint8_t selIdx = tab_idx;
        for (int i = idx; i < tabCount - 1; i++) {
            MoveTab(i, i + 1);
        }
        notes[tabCount - 1] = (TabNoteModel){0};
        tabRowBackupCount[tabCount - 1] = 0;
        tabColumnBackupCount[tabCount - 1] = 0;

        if (selIdx > idx) {
            tab_idx = selIdx - 1;
        } else if (selIdx == idx) {
            tab_idx = (uint8_t)(idx < tabCount - 1 ? idx : tabCount - 2);
        }

        showOverlay = false;
        showEditTabName = false;
        showSizeOverlay = false;
        CloseControlDropdowns();
        EditText_Blur();
    }
}

void OnCloseTabClicked(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData){
    if (pointerInfo.state == CLAY_POINTER_DATA_PRESSED_THIS_FRAME){
        int idx = (int)(intptr_t)userData;
        OpenOverlay(
            (OverlayModel){
                .title = CLAY_STRING("Warning"),
                .content = CLAY_STRING("Do you want to delete the tab?"),
                .onClick = CloseTab,
                .clickArg = (void *)(intptr_t)idx
            }
        );
    }
}

void OnAddTabClicked(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData){
    if (pointerInfo.state == CLAY_POINTER_DATA_PRESSED_THIS_FRAME){
        for (size_t k = 0; k < MAX_TAB; k++){
            if(notes[k].onClick == NULL){
                tabRowBackupCount[k] = 0;
                tabColumnBackupCount[k] = 0;
                tabRowObj[k][0] = (BlockRow){
                    .size_unt = 1,
                    .block = {
                        {
                            .title = CLAY_STRING("New Siding"),
                            .content = CLAY_STRING("Siding Content")
                        }
                    }
                };
                tabRowObj[k][1] = (BlockRow){
                    .size_unt = 1,
                    .block = {
                        {
                            .title = CLAY_STRING("New Siding"),
                            .content = CLAY_STRING("Siding Content")
                        }
                    }
                };
                TabNoteModel template = {
                    .tab = {
                        .title = CLAY_STRING("New Tab"),
                        .size_col = 2,
                        .collumn = {
                            {
                                .size_unt = 1,
                                .block = {
                                    {
                                        .title = CLAY_STRING("New Titile"),
                                        .content = CLAY_STRING("New Content")
                                    },
                                }
                            },
                            {
                                .size_row = 2,
                                .row = {
                                    &tabRowObj[k][0],
                                    &tabRowObj[k][1]
                                },
                                .dynamic = 0.3
                            }
                        }
                    },
                    .menu = {
                        .isMenuOpen   = false,
                        .isSnapShot   = false,
                        .OnMenuClick  = OnMenuClicked,
                        .OnPrintClick = OnPrintClicked,
                        .menuItems = {
                            {
                                .name = CLAY_STRING("Edit Tab Name"),
                                .OnItemClick = OpenEditTabName
                            },
                            {
                                .name = CLAY_STRING("Add Column"),
                                .OnItemClick = AddColumn
                            }
                        },
                        .menuCount = 2,
                        .customMenuCount = 1,
                        .customMenuItems = {
                            {
                                .title = CLAY_STRING("Block Control"),
                                .MenuLayout = BlockControls
                            }
                        }
                    },
                    .child_layout = Note_Layout,
                    .onClick = OnTabClicked,
                    .onClose = OnCloseTabClicked
                };
                notes[k] = template;
                tab_idx = k;
                for (size_t i = 0; i < MAX_BLOCK_CONTROL_DEPTH; i++) {
                    selectedControlChild[i] = 0;
                }
                blockSizeTarget.selType = BLOCK_CONTROL_NONE;
                lastSizeEditorKind = BLOCK_CONTROL_NONE;
                lastSizeEditorTarget = NULL;
                emptyTabControlKind = BLOCK_CONTROL_BLOCK;
                EditText_Blur();
                SetBlockControlMessage("");
                break;
            }
        }
    }
}

void OnMenuClicked(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData){
    if (pointerInfo.state == CLAY_POINTER_DATA_PRESSED_THIS_FRAME){
        notes[tab_idx].menu.isMenuOpen = !notes[tab_idx].menu.isMenuOpen;
    }
}

void OnPrintClicked(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData){
    if (pointerInfo.state == CLAY_POINTER_DATA_PRESSED_THIS_FRAME){
        notes[tab_idx].menu.isMenuOpen = false;
        notes[tab_idx].menu.isSnapShot = true;
    }
}

void OpenEditTabName(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData){
    if (pointerInfo.state == CLAY_POINTER_DATA_PRESSED_THIS_FRAME &&
        tab_idx < MAX_TAB && notes[tab_idx].onClick != NULL){
        Clay_String title = notes[tab_idx].tab.title;
        size_t length = title.length > 0 ? (size_t)title.length : 0;
        if (title.chars == NULL) {
            length = 0;
        }
        if (length >= sizeof(editTabNameBuffer)) {
            length = sizeof(editTabNameBuffer) - 1;
        }
        for (size_t i = 0; i < length; i++) {
            editTabNameBuffer[i] = title.chars[i];
        }
        editTabNameBuffer[length] = '\0';
        editTabNameState.cursorPosition = length;
        notes[tab_idx].menu.isMenuOpen = false;
        EditText_Blur();
        showOverlay = false;
        showSizeOverlay = false;
        showEditTabName = true;
    }
}

void SaveEditTabName(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData){
    if (pointerInfo.state != CLAY_POINTER_DATA_PRESSED_THIS_FRAME ||
        tab_idx >= MAX_TAB || notes[tab_idx].onClick == NULL){
        return;
    }

    size_t length = 0;
    while (length < sizeof(editTabNameBuffer) && editTabNameBuffer[length] != '\0') {
        length++;
    }
    if (length >= sizeof(tabNameBuffers[tab_idx])) {
        length = sizeof(tabNameBuffers[tab_idx]) - 1;
    }
    for (size_t i = 0; i < length; i++) {
        tabNameBuffers[tab_idx][i] = editTabNameBuffer[i];
    }
    tabNameBuffers[tab_idx][length] = '\0';
    notes[tab_idx].tab.title = (Clay_String){
        .isStaticallyAllocated = false,
        .length = (int32_t)length,
        .chars = tabNameBuffers[tab_idx]
    };
    showEditTabName = false;
    EditText_Blur();
}

#pragma endregion


#pragma region Overlay Control

void OpenOverlay(OverlayModel model){
    overlay = model;
    showOverlay = true;
    showEditTabName = false;
    showSizeOverlay = false;
}

static void ShowModalFrame(float width, void (*overlayContent)(void)) {
    Clay_FloatingElementConfig floatCfg = {
        .attachTo = CLAY_ATTACH_TO_ROOT,
        .attachPoints = {
            .element = CLAY_ATTACH_POINT_CENTER_CENTER,
            .parent  = CLAY_ATTACH_POINT_CENTER_CENTER
        },
    };
    Clay_LayoutConfig floatLayout = {
        .sizing = { CLAY_SIZING_GROW(), CLAY_SIZING_GROW() },
        .padding = CLAY_PADDING_ALL(PADDING_STD),
        .childAlignment = {
            .x = CLAY_ALIGN_X_CENTER,
            .y = CLAY_ALIGN_Y_CENTER
        }
    };
    Clay_LayoutConfig modalLayout = {
        .sizing = { CLAY_SIZING_PERCENT(width), CLAY_SIZING_FIT() },
        .padding = CLAY_PADDING_ALL(PADDING_STD),
        .layoutDirection = CLAY_TOP_TO_BOTTOM,
        .childGap = MARGIN_STD,
        .childAlignment = {
            .x = CLAY_ALIGN_X_CENTER,
            .y = CLAY_ALIGN_Y_CENTER
        }
    };
    CLAY_AUTO_ID({
        .floating = floatCfg,
        .layout = floatLayout,
        .backgroundColor = {100, 100, 100, 100}
    }) {
        CLAY_AUTO_ID({
            .layout = modalLayout,
            .backgroundColor = COLOR_WHITE,
            .cornerRadius = CLAY_CORNER_RADIUS(MARGIN_STD * 2)
        }) {
            overlayContent();
        }
    }
}

static void ShowOverlayContent(void) {
    Clay_TextElementConfig titleConfig = CLAY_TEXT_CONFIG({
        .fontSize = 24,
        .textColor = COLOR_BLACK
    });
    Clay_TextElementConfig contentConfig = CLAY_TEXT_CONFIG({
        .fontSize = 24,
        .textColor = COLOR_BLACK
    });
    CLAY_TEXT(overlay.title, titleConfig);
    CLAY_TEXT(overlay.content, contentConfig);
    CLAY_AUTO_ID({
        .layout = {
            .sizing = { CLAY_SIZING_GROW(), CLAY_SIZING_FIT() },
            .layoutDirection = CLAY_LEFT_TO_RIGHT,
            .childGap = MARGIN_STD
        }
    }) {
        MainButton(CLAY_STRING("Back"), (Clay_Color)COLOR_DETAIL, CloseOverlay, NULL);
        MainButton(
            CLAY_STRING("Continue"),
            (Clay_Color)COLOR_DETAIL,
            overlay.onClick,
            overlay.clickArg
        );
    }
}

static void ShowOverlay(void) {
    ShowModalFrame(0.25f, ShowOverlayContent);
}

static void ShowSizeOverlayContent(void) {
    Clay_TextElementConfig labelConfig = CLAY_TEXT_CONFIG({
        .fontSize = 20,
        .textColor = COLOR_BLACK
    });
    Clay_TextElementConfig inputConfig = CLAY_TEXT_CONFIG({
        .fontSize = 20,
        .textColor = COLOR_BLACK,
        .wrapMode = CLAY_TEXT_WRAP_NONE
    });
    CLAY_TEXT(CLAY_STRING("Set Size"), labelConfig);
    if (blockSizeTarget.selType == BLOCK_CONTROL_COLUMN) {
        CLAY_TEXT(CLAY_STRING("Selected column"), labelConfig);
    } else if (blockSizeTarget.selType == BLOCK_CONTROL_ROW) {
        CLAY_TEXT(CLAY_STRING("Selected row"), labelConfig);
    } else {
        CLAY_TEXT(CLAY_STRING("Selected block"), labelConfig);
    }
    CLAY_TEXT(
        CLAY_STRING("Dynamic uses percent; Fixed uses pixels."),
        labelConfig
    );
    EditText(
        &blockSizeState,
        inputConfig,
        (Clay_Sizing){ CLAY_SIZING_GROW(), CLAY_SIZING_FIT() }
    );
    CLAY_AUTO_ID({
        .layout = {
            .sizing = { CLAY_SIZING_GROW(), CLAY_SIZING_FIT() },
            .layoutDirection = CLAY_LEFT_TO_RIGHT,
            .childGap = MARGIN_STD
        }
    }) {
        MainButton(
            CLAY_STRING("Dynamic"),
            (Clay_Color)COLOR_DETAIL,
            SetBlockSize,
            (void *)(intptr_t)1
        );
        MainButton(
            CLAY_STRING("Fixed"),
            (Clay_Color)COLOR_DETAIL,
            SetBlockSize,
            (void *)(intptr_t)2
        );
        MainButton(
            CLAY_STRING("Grow"),
            (Clay_Color)COLOR_DETAIL,
            SetBlockSize,
            (void *)(intptr_t)0
        );
    }
    if (blockControlMessage[0] != '\0') {
        Clay_String message = {
            .isStaticallyAllocated = false,
            .length = (int32_t)StringLength(blockControlMessage),
            .chars = blockControlMessage
        };
        CLAY_TEXT(message, labelConfig);
    }
    MainButton(CLAY_STRING("Cancel"), (Clay_Color)COLOR_DETAIL, CloseOverlay, NULL);
}

static void ShowSizeOverlay(void) {
    ShowModalFrame(0.35f, ShowSizeOverlayContent);
}

static void ShowEditTabNameContent(void) {
    Clay_TextElementConfig titleConfig = CLAY_TEXT_CONFIG({
        .fontSize = 24,
        .textColor = COLOR_BLACK
    });
    Clay_TextElementConfig inputConfig = CLAY_TEXT_CONFIG({
        .fontSize = 24,
        .textColor = COLOR_BLACK,
        .wrapMode = CLAY_TEXT_WRAP_NONE
    });
    CLAY_TEXT(CLAY_STRING("Edit Tab Name"), titleConfig);
    EditText(
        &editTabNameState,
        inputConfig,
        (Clay_Sizing){ CLAY_SIZING_GROW(), CLAY_SIZING_FIT() }
    );
    CLAY_AUTO_ID({
        .layout = {
            .sizing = { CLAY_SIZING_GROW(), CLAY_SIZING_FIT() },
            .layoutDirection = CLAY_LEFT_TO_RIGHT,
            .childGap = MARGIN_STD
        }
    }) {
        MainButton(CLAY_STRING("Cancel"), (Clay_Color)COLOR_DETAIL, CloseOverlay, NULL);
        MainButton(CLAY_STRING("Save"), (Clay_Color)COLOR_DETAIL, SaveEditTabName, NULL);
    }
}

static void ShowEditTabName(void) {
    ShowModalFrame(0.25f, ShowEditTabNameContent);
}

void CloseOverlay(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData){
    if (pointerInfo.state == CLAY_POINTER_DATA_PRESSED_THIS_FRAME){
        showOverlay = false;
        showEditTabName = false;
        showSizeOverlay = false;
        EditText_Blur();
    }
}

#pragma endregion


#pragma region Block Control

static BlockRow *AllocateStoredRows(size_t count) {
    size_t base = MAX_ROW + tabRowBackupCount[tab_idx];
    if (count == 0 || base + count > 255) {
        return NULL;
    }
    BlockRow *rows = &tabRowObj[tab_idx][base];
    for (size_t i = 0; i < count; i++) {
        rows[i] = (BlockRow){0};
    }
    tabRowBackupCount[tab_idx] += count;
    return rows;
}

static BlockCol *AllocateStoredColumns(size_t count) {
    size_t base = tabColumnBackupCount[tab_idx];
    if (count == 0 || base + count > 255) {
        return NULL;
    }
    BlockCol *columns = &tabColObj[tab_idx][base];
    for (size_t i = 0; i < count; i++) {
        columns[i] = (BlockCol){0};
    }
    tabColumnBackupCount[tab_idx] += count;
    return columns;
}

static void SelectChildControl(size_t parentDepth, size_t childIndex) {
    size_t childDepth = parentDepth + 1;
    if (childDepth >= MAX_BLOCK_CONTROL_DEPTH) {
        return;
    }
    selectedControlChild[childDepth] = childIndex;
    for (size_t depth = childDepth + 1; depth < MAX_BLOCK_CONTROL_DEPTH; depth++) {
        selectedControlChild[depth] = 0;
    }
    CloseControlDropdowns();
    blockSizeTarget.selType = BLOCK_CONTROL_NONE;
    lastSizeEditorKind = BLOCK_CONTROL_NONE;
    lastSizeEditorTarget = NULL;
    EditText_Blur();
}

static void SelectSizeTarget(
    Clay_ElementId elementId,
    Clay_PointerData pointerInfo,
    void *userData
) {
    (void)elementId;
    if (pointerInfo.state != CLAY_POINTER_DATA_PRESSED_THIS_FRAME ||
        tab_idx >= MAX_TAB || notes[tab_idx].onClick == NULL) {
        return;
    }
    intptr_t encodedDepth = (intptr_t)userData;
    if (encodedDepth <= 0) {
        return;
    }
    BlockControlNode selected;
    if (!GetSelectedControlAt((size_t)encodedDepth - 1, &selected)) {
        SetBlockControlMessage("Selected size target is unavailable.");
        return;
    }
    blockSizeTarget = selected;
    CloseControlDropdowns();
    lastSizeEditorKind = BLOCK_CONTROL_NONE;
    lastSizeEditorTarget = NULL;
    EditText_Blur();
    SyncSizeEditor(selected);
    showOverlay = false;
    showEditTabName = false;
    showSizeOverlay = true;
    SetBlockControlMessage("");
}

static void AddColumnToSelectedRow(size_t depth) {
    if (depth + 1 >= MAX_BLOCK_CONTROL_DEPTH) {
        SetBlockControlMessage("Maximum control depth reached.");
        return;
    }
    BlockControlNode selected;
    if (!GetSelectedControlAt(depth, &selected) ||
        selected.selType != BLOCK_CONTROL_ROW) {
        SetBlockControlMessage("Select a row before adding a column.");
        return;
    }

    BlockRow *row = selected.value.row;
    size_t columnCount = ClampCount(row->size_col, MAX_COL);
    size_t blockCount = ClampCount(row->size_unt, MAX_UNT);
    if (row->size_col > 0 && row->size_unt > 0) {
        SetBlockControlMessage("Selected row has conflicting children.");
        return;
    }
    if (columnCount >= MAX_COL) {
        SetBlockControlMessage("Column limit reached for this row.");
        return;
    }

    bool convertBlocks = blockCount > 0;
    size_t allocationCount = convertBlocks ? 2 : 1;
    BlockCol *columns = AllocateStoredColumns(allocationCount);
    if (columns == NULL) {
        SetBlockControlMessage("Column storage is full.");
        return;
    }

    size_t newColumnIndex;
    if (convertBlocks) {
        columns[0].size_unt = (int)blockCount;
        for (size_t i = 0; i < blockCount; i++) {
            CopyBlockValue(&columns[0].block[i], &row->block[i]);
        }
        InitializeColumn(&columns[1], "New Column");
        row->collumn[0] = &columns[0];
        row->collumn[1] = &columns[1];
        row->size_unt = 0;
        row->size_col = 2;
        newColumnIndex = 1;
    } else {
        InitializeColumn(&columns[0], "New Column");
        row->collumn[columnCount] = &columns[0];
        row->size_col = (int)(columnCount + 1);
        newColumnIndex = columnCount;
    }

    SelectChildControl(depth, newColumnIndex);
    SetBlockControlMessage("");
}

static void AddRowToSelectedColumn(size_t depth) {
    if (depth + 1 >= MAX_BLOCK_CONTROL_DEPTH) {
        SetBlockControlMessage("Maximum control depth reached.");
        return;
    }
    BlockControlNode selected;
    if (!GetSelectedControlAt(depth, &selected) ||
        selected.selType != BLOCK_CONTROL_COLUMN) {
        SetBlockControlMessage("Select a column before adding a row.");
        return;
    }

    BlockCol *column = selected.value.col;
    size_t rowCount = ClampCount(column->size_row, MAX_ROW);
    size_t blockCount = ClampCount(column->size_unt, MAX_UNT);
    if (column->size_row > 0 && column->size_unt > 0) {
        SetBlockControlMessage("Selected column has conflicting children.");
        return;
    }
    if (rowCount >= MAX_ROW) {
        SetBlockControlMessage("Row limit reached for this column.");
        return;
    }

    bool convertBlocks = blockCount > 0;
    size_t allocationCount = convertBlocks ? 2 : 1;
    BlockRow *rows = AllocateStoredRows(allocationCount);
    if (rows == NULL) {
        SetBlockControlMessage("Row storage is full.");
        return;
    }

    size_t newRowIndex;
    if (convertBlocks) {
        rows[0].size_unt = (int)blockCount;
        for (size_t i = 0; i < blockCount; i++) {
            CopyBlockValue(&rows[0].block[i], &column->block[i]);
        }
        InitializeRow(&rows[1], "New Row");
        column->row[0] = &rows[0];
        column->row[1] = &rows[1];
        column->size_unt = 0;
        column->size_row = 2;
        newRowIndex = 1;
    } else {
        InitializeRow(&rows[0], "New Row");
        column->row[rowCount] = &rows[0];
        column->size_row = (int)(rowCount + 1);
        newRowIndex = rowCount;
    }

    SelectChildControl(depth, newRowIndex);
    SetBlockControlMessage("");
}

static void AddBlockToSelectedContainer(size_t depth) {
    if (depth + 1 >= MAX_BLOCK_CONTROL_DEPTH) {
        SetBlockControlMessage("Maximum control depth reached.");
        return;
    }
    BlockControlNode selected;
    if (!GetSelectedControlAt(depth, &selected) ||
        (selected.selType != BLOCK_CONTROL_ROW &&
         selected.selType != BLOCK_CONTROL_COLUMN)) {
        SetBlockControlMessage("Select a row or column before adding a block.");
        return;
    }

    size_t count;
    size_t copiedCount = 0;
    size_t totalCount = 0;
    int *childCount = NULL;
    int *alternateCount = NULL;
    BlockUnt *blocks = NULL;
    if (selected.selType == BLOCK_CONTROL_ROW) {
        childCount = &selected.value.row->size_unt;
        alternateCount = &selected.value.row->size_col;
        blocks = selected.value.row->block;
    } else {
        childCount = &selected.value.col->size_unt;
        alternateCount = &selected.value.col->size_row;
        blocks = selected.value.col->block;
    }

    if (*childCount > 0 && *alternateCount > 0) {
        SetBlockControlMessage("Selected container has conflicting children.");
        return;
    }
    bool converting = *alternateCount > 0;
    if (converting) {
        BlockUnt flattened[MAX_UNT] = {0};
        GetContainerBlocks(selected, flattened, &copiedCount, &totalCount);
        for (size_t i = 0; i < copiedCount; i++) {
            CopyBlockValue(&blocks[i], &flattened[i]);
        }
        *alternateCount = 0;
        *childCount = (int)copiedCount;
    }

    count = ClampCount(*childCount, MAX_UNT);
    if (count >= MAX_UNT) {
        SetBlockControlMessage(converting && totalCount > copiedCount
            ? "Flattened blocks; some exceeded capacity."
            : "Block limit reached for this container.");
        SelectChildControl(depth, count - 1);
        return;
    }

    InitializeBlock(&blocks[count], "New Block", "New Content");
    *childCount = (int)(count + 1);
    SelectChildControl(depth, count);
    if (converting && totalCount > copiedCount) {
        SetBlockControlMessage("Flattened blocks; some exceeded capacity.");
    } else {
        SetBlockControlMessage("");
    }
}

void AddColumn(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData){
    (void)elementId;
    if (pointerInfo.state != CLAY_POINTER_DATA_PRESSED_THIS_FRAME ||
        tab_idx >= MAX_TAB || notes[tab_idx].onClick == NULL) {
        return;
    }
    intptr_t targetDepth = (intptr_t)userData;
    if (targetDepth > 0) {
        AddColumnToSelectedRow((size_t)targetDepth - 1);
        return;
    }

    TabModel *tab = &notes[tab_idx].tab;
    BlockControlType kind = GetActiveControlKind(tab, emptyTabControlKind);
    if (kind == BLOCK_CONTROL_COLUMN) {
        size_t count = ClampCount(tab->size_col, MAX_COL);
        if (count >= MAX_COL) {
            SetBlockControlMessage("Column limit reached.");
            return;
        }
        InitializeColumn(&tab->collumn[count], "New Column");
        tab->size_col = (int)(count + 1);
        SelCtrlType(BLOCK_CONTROL_COLUMN);
        selectedControlChild[0] = count;
        SetBlockControlMessage("");
        return;
    }

    if (kind == BLOCK_CONTROL_ROW) {
        size_t rowCount = ClampCount(tab->size_row, MAX_ROW);
        if (rowCount == 0 || MAX_COL < 2) {
            SetBlockControlMessage("Cannot add a column here.");
            return;
        }
        if (!BackupRootColumns(tab_idx, tab)) {
            SetBlockControlMessage("Column conversion storage is full.");
            return;
        }
        BlockCol wrapper = { .size_row = (int)rowCount };
        for (size_t i = 0; i < rowCount; i++) {
            wrapper.row[i] = &tab->row[i];
        }
        tab->collumn[0] = wrapper;
        tab->size_col = 1;
        tab->size_row = 0;
        tab->size_unt = 0;
        InitializeColumn(&tab->collumn[1], "New Column");
        tab->size_col = 2;
        SelCtrlType(BLOCK_CONTROL_COLUMN);
        selectedControlChild[0] = 1;
        SetBlockControlMessage("");
        return;
    }

    BlockUnt blocks[MAX_UNT];
    size_t blockCount = 0;
    for (size_t i = 0; i < ClampCount(tab->size_unt, MAX_UNT); i++) {
        CopyBlockValue(&blocks[blockCount++], &tab->block[i]);
    }
    tab->collumn[0] = (BlockCol){ .size_unt = (int)blockCount };
    for (size_t i = 0; i < blockCount; i++) {
        CopyBlockValue(&tab->collumn[0].block[i], &blocks[i]);
    }
    tab->size_unt = 0;
    tab->size_col = 1;
    InitializeColumn(&tab->collumn[1], "New Column");
    tab->size_col = 2;
    SelCtrlType(BLOCK_CONTROL_COLUMN);
    selectedControlChild[0] = 1;
    SetBlockControlMessage("");
}

static void AddRow(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData){
    (void)elementId;
    if (pointerInfo.state != CLAY_POINTER_DATA_PRESSED_THIS_FRAME ||
        tab_idx >= MAX_TAB || notes[tab_idx].onClick == NULL) {
        return;
    }
    intptr_t targetDepth = (intptr_t)userData;
    if (targetDepth > 0) {
        AddRowToSelectedColumn((size_t)targetDepth - 1);
        return;
    }

    TabModel *tab = &notes[tab_idx].tab;
    BlockControlType kind = GetActiveControlKind(tab, emptyTabControlKind);
    if (kind == BLOCK_CONTROL_ROW) {
        size_t count = ClampCount(tab->size_row, MAX_ROW);
        if (count >= MAX_ROW) {
            SetBlockControlMessage("Row limit reached.");
            return;
        }
        InitializeRow(&tab->row[count], "New Row");
        tab->size_row = (int)(count + 1);
        SelCtrlType(BLOCK_CONTROL_ROW);
        selectedControlChild[0] = count;
        SetBlockControlMessage("");
        return;
    }

    if (kind == BLOCK_CONTROL_COLUMN) {
        size_t columnCount = ClampCount(tab->size_col, MAX_COL);
        if (columnCount == 0 || MAX_ROW < 2) {
            SetBlockControlMessage("Cannot add a row here.");
            return;
        }
        if (!BackupRootRows(tab_idx, tab)) {
            SetBlockControlMessage("Row conversion storage is full.");
            return;
        }
        BlockRow wrapper = { .size_col = (int)columnCount };
        for (size_t i = 0; i < columnCount; i++) {
            wrapper.collumn[i] = &tab->collumn[i];
        }
        tab->row[0] = wrapper;
        tab->size_row = 1;
        tab->size_col = 0;
        tab->size_unt = 0;
        InitializeRow(&tab->row[1], "New Row");
        tab->size_row = 2;
        SelCtrlType(BLOCK_CONTROL_ROW);
        selectedControlChild[0] = 1;
        SetBlockControlMessage("");
        return;
    }

    BlockUnt blocks[MAX_UNT];
    size_t blockCount = 0;
    for (size_t i = 0; i < ClampCount(tab->size_unt, MAX_UNT); i++) {
        CopyBlockValue(&blocks[blockCount++], &tab->block[i]);
    }
    tab->row[0] = (BlockRow){ .size_unt = (int)blockCount };
    for (size_t i = 0; i < blockCount; i++) {
        CopyBlockValue(&tab->row[0].block[i], &blocks[i]);
    }
    tab->size_unt = 0;
    tab->size_row = 1;
    InitializeRow(&tab->row[1], "New Row");
    tab->size_row = 2;
    SelCtrlType(BLOCK_CONTROL_ROW);
    selectedControlChild[0] = 1;
    SetBlockControlMessage("");
}

static void AddBlock(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData){
    (void)elementId;
    if (pointerInfo.state != CLAY_POINTER_DATA_PRESSED_THIS_FRAME ||
        tab_idx >= MAX_TAB || notes[tab_idx].onClick == NULL) {
        return;
    }
    intptr_t targetDepth = (intptr_t)userData;
    if (targetDepth > 0) {
        AddBlockToSelectedContainer((size_t)targetDepth - 1);
        return;
    }

    TabModel *tab = &notes[tab_idx].tab;
    BlockControlType kind = GetActiveControlKind(tab, emptyTabControlKind);
    if (kind != BLOCK_CONTROL_BLOCK) {
        BlockUnt flattened[MAX_UNT] = {0};
        size_t copiedCount = 0;
        size_t totalCount = 0;
        GetTabBlocks(tab, flattened, &copiedCount, &totalCount);
        for (size_t i = 0; i < copiedCount; i++) {
            CopyBlockValue(&tab->block[i], &flattened[i]);
        }
        tab->size_col = 0;
        tab->size_row = 0;
        tab->size_unt = (int)copiedCount;
        if (totalCount > copiedCount) {
            SetBlockControlMessage("Flattened blocks; some exceeded capacity.");
        } else {
            SetBlockControlMessage("");
        }
    }

    size_t count = ClampCount(tab->size_unt, MAX_UNT);
    if (count >= MAX_UNT) {
        if (blockControlMessage[0] == '\0') {
            SetBlockControlMessage("Block limit reached.");
        }
        SelCtrlType(BLOCK_CONTROL_BLOCK);
        selectedControlChild[0] = count > 0 ? count - 1 : 0;
        return;
    }
    InitializeBlock(&tab->block[count], "New Block", "New Content");
    tab->size_unt = (int)(count + 1);
    SelCtrlType(BLOCK_CONTROL_BLOCK);
    selectedControlChild[0] = count;
    if (blockControlMessage[0] == '\0') {
        SetBlockControlMessage("");
    }
}

static bool GetControlParentAt(size_t depth, BlockControlNode *parent) {
    parent->selType = BLOCK_CONTROL_ROOT;
    parent->value.tab = &notes[tab_idx].tab;
    for (size_t level = 0; level < depth; level++) {
        BlockControlType childKind;
        size_t count;
        if (!GetControlChildList(*parent, emptyTabControlKind, &childKind, &count) || count == 0) {
            return false;
        }
        if (selectedControlChild[level] >= count) {
            selectedControlChild[level] = count - 1;
        }
        BlockControlNode child;
        if (!GetControlChild(*parent, childKind, selectedControlChild[level], &child) ||
            child.selType == BLOCK_CONTROL_BLOCK) {
            return false;
        }
        *parent = child;
    }
    return true;
}

static bool GetSelectedControlAt(size_t depth, BlockControlNode *selected) {
    BlockControlNode parent;
    if (depth >= MAX_BLOCK_CONTROL_DEPTH ||
        !GetControlParentAt(depth, &parent)) {
        return false;
    }
    BlockControlType childKind;
    size_t count;
    if (!GetControlChildList(parent, emptyTabControlKind, &childKind, &count) || count == 0) {
        return false;
    }
    if (selectedControlChild[depth] >= count) {
        selectedControlChild[depth] = count - 1;
    }
    return GetControlChild(parent, childKind, selectedControlChild[depth], selected);
}

static bool GetDeepestSelectedControl(BlockControlNode *selected) {
    BlockControlNode parent = {
        .selType = BLOCK_CONTROL_ROOT,
        .value.tab = &notes[tab_idx].tab
    };
    for (size_t depth = 0; depth < MAX_BLOCK_CONTROL_DEPTH; depth++) {
        BlockControlType childKind;
        size_t count;
        if (!GetControlChildList(parent, emptyTabControlKind, &childKind, &count) || count == 0) {
            return false;
        }
        if (selectedControlChild[depth] >= count) {
            selectedControlChild[depth] = count - 1;
        }
        if (!GetControlChild(parent, childKind, selectedControlChild[depth], selected)) {
            return false;
        }
        if (selected->selType == BLOCK_CONTROL_BLOCK) {
            return true;
        }
        parent = *selected;
        if (!GetControlChildList(parent, emptyTabControlKind, &childKind, &count) || count == 0) {
            return true;
        }
    }
    return selected->selType != BLOCK_CONTROL_NONE;
}

static void SetBlockControlMessage(const char *message) {
    size_t i = 0;
    while (message[i] != '\0' && i + 1 < sizeof(blockControlMessage)) {
        blockControlMessage[i] = message[i];
        i++;
    }
    blockControlMessage[i] = '\0';
}

static void SelCtrlType(BlockControlType kind) {
    emptyTabControlKind = kind;
    CloseControlDropdowns();
    for (size_t i = 0; i < MAX_BLOCK_CONTROL_DEPTH; i++) {
        selectedControlChild[i] = 0;
    }
    blockSizeTarget.selType = BLOCK_CONTROL_NONE;
    lastSizeEditorKind = BLOCK_CONTROL_NONE;
    lastSizeEditorTarget = NULL;
    EditText_Blur();
}

static void CloseControlDropdowns(void) {
    for (size_t depth = 0; depth < MAX_BLOCK_CONTROL_DEPTH; depth++) {
        blockControlDropdowns[depth].show = false;
    }
}

static void SelectControlDropdownItem(
    Clay_ElementId elementId,
    Clay_PointerData pointerInfo,
    void *userData
) {
    (void)elementId;
    if (pointerInfo.state != CLAY_POINTER_DATA_PRESSED_THIS_FRAME ||
        tab_idx >= MAX_TAB || notes[tab_idx].onClick == NULL) {
        return;
    }
    uintptr_t encodedSelection = (uintptr_t)userData;
    size_t encodedDepth = encodedSelection >> 8;
    if (encodedDepth == 0) {
        return;
    }
    size_t depth = encodedDepth - 1;
    size_t index = encodedSelection & 0xFF;
    if (depth >= MAX_BLOCK_CONTROL_DEPTH) {
        return;
    }

    BlockControlNode parent;
    if (!GetControlParentAt(depth, &parent)) {
        return;
    }
    BlockControlType kind;
    size_t count;
    if (!GetControlChildList(parent, emptyTabControlKind, &kind, &count)) {
        return;
    }
    (void)kind;
    if (index >= count) {
        return;
    }
    selectedControlChild[depth] = index;
    for (size_t i = depth + 1; i < MAX_BLOCK_CONTROL_DEPTH; i++) {
        selectedControlChild[i] = 0;
    }
    CloseControlDropdowns();
    blockSizeTarget.selType = BLOCK_CONTROL_NONE;
    lastSizeEditorKind = BLOCK_CONTROL_NONE;
    lastSizeEditorTarget = NULL;
    EditText_Blur();
    SetBlockControlMessage("");
}

static void SyncSizeEditor(BlockControlNode node) {
    void *target = NULL;
    switch (node.selType) {
        case BLOCK_CONTROL_COLUMN: target = node.value.col; break;
        case BLOCK_CONTROL_ROW: target = node.value.row; break;
        case BLOCK_CONTROL_BLOCK: target = node.value.unt; break;
        case BLOCK_CONTROL_ROOT:
        case BLOCK_CONTROL_NONE: return;
    }
    if (lastSizeEditorKind == node.selType && lastSizeEditorTarget == target) {
        return;
    }
    float *dynamic = NULL;
    int *fixed = NULL;
    char value[32] = "0";
    if (GetSelectedSizeTarget(node, &dynamic, &fixed)) {
        unsigned int displayed = *fixed > 0
            ? (unsigned int)*fixed
            : (unsigned int)(*dynamic * 100.0f + 0.5f);
        size_t length = 0;
        if (displayed == 0) {
            value[length++] = '0';
        } else {
            char reversed[16];
            size_t digits = 0;
            while (displayed > 0 && digits < sizeof(reversed)) {
                reversed[digits++] = (char)('0' + displayed % 10);
                displayed /= 10;
            }
            while (digits > 0) {
                value[length++] = reversed[--digits];
            }
        }
        value[length] = '\0';
    }
    size_t length = StringLength(value);
    for (size_t i = 0; i <= length; i++) {
        blockSizeBuffer[i] = value[i];
    }
    blockSizeState.cursorPosition = length;
    lastSizeEditorKind = node.selType;
    lastSizeEditorTarget = target;
}

static void SetBlockSize(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData) {
    (void)elementId;
    if (pointerInfo.state != CLAY_POINTER_DATA_PRESSED_THIS_FRAME ||
        tab_idx >= MAX_TAB || notes[tab_idx].onClick == NULL) {
        return;
    }
    BlockControlNode selected = blockSizeTarget;
    float *dynamic = NULL;
    int *fixed = NULL;
    if ((selected.selType == BLOCK_CONTROL_NONE &&
         !GetDeepestSelectedControl(&selected)) ||
        !GetSelectedSizeTarget(selected, &dynamic, &fixed)) {
        SetBlockControlMessage("Add an item before setting its size.");
        return;
    }
    intptr_t mode = (intptr_t)userData;
    if (mode == 0) {
        *dynamic = 0.0f;
        *fixed = 0;
        SetBlockControlMessage("Size set to Grow.");
        showSizeOverlay = false;
        EditText_Blur();
        return;
    }
    if (blockSizeBuffer[0] == '\0') {
        *dynamic = 0.0f;
        *fixed = 0;
        SetBlockControlMessage("Empty size set to Grow.");
        showSizeOverlay = false;
        EditText_Blur();
        return;
    }

    float value = 0.0f;
    if (!ParseControlNumber(blockSizeBuffer, mode == 1, &value) ||
        (mode == 1 && (value <= 0.0f || value > 100.0f)) ||
        (mode == 2 && (value < 1.0f || value > 1000000.0f))) {
        SetBlockControlMessage(mode == 1
            ? "Enter a dynamic percent from 0 to 100."
            : "Enter a fixed size in pixels.");
        return;
    }
    if (mode == 1) {
        *dynamic = value / 100.0f;
        *fixed = 0;
        SetBlockControlMessage("Dynamic size applied.");
    } else {
        *fixed = (int)value;
        *dynamic = 0.0f;
        SetBlockControlMessage("Fixed size applied.");
    }
    showSizeOverlay = false;
    EditText_Blur();
}

static void BlockControls(void){
    if (tab_idx >= MAX_TAB || notes[tab_idx].onClick == NULL) {
        return;
    }
    Clay_TextElementConfig labelConfig = CLAY_TEXT_CONFIG({
        .fontSize = 18,
        .textColor = COLOR_BLACK
    });
    CLAY_AUTO_ID({
        .layout = {
            .sizing = { CLAY_SIZING_GROW(), CLAY_SIZING_FIT() },
            .padding = CLAY_PADDING_ALL(PADDING_STD),
            .layoutDirection = CLAY_TOP_TO_BOTTOM,
            .childGap = PADDING_STD
        },
        .cornerRadius = CLAY_CORNER_RADIUS(PADDING_STD)
    }) {
        BlockControlNode parent = {
            .selType = BLOCK_CONTROL_ROOT,
            .value.tab = &notes[tab_idx].tab
        };
        BlockControlNode selected = { .selType = BLOCK_CONTROL_NONE };

        CLAY_AUTO_ID({
            .layout = {
                .sizing = { CLAY_SIZING_GROW(), CLAY_SIZING_FIT() },
                .layoutDirection = CLAY_LEFT_TO_RIGHT,
                .childGap = PADDING_STD
            }
        }) {
            MainButton(CLAY_STRING("+Column"), (Clay_Color)COLOR_PRIMARY, AddColumn, NULL);
            MainButton(CLAY_STRING("+Row"), (Clay_Color)COLOR_PRIMARY, AddRow, NULL);
            MainButton(CLAY_STRING("+Block"), (Clay_Color)COLOR_PRIMARY, AddBlock, NULL);
        }

        CLAY_AUTO_ID({
            .layout = {
                .sizing = {CLAY_SIZING_GROW(), CLAY_SIZING_FIXED(2)},
            },
            .backgroundColor = COLOR_OFFWHITE,
        }){}

        for (size_t depth = 0; depth < MAX_BLOCK_CONTROL_DEPTH; depth++) {
            BlockControlType childKind;
            size_t count;
            if (!GetControlChildList(parent, emptyTabControlKind, &childKind, &count) || count == 0) {
                CLAY_TEXT(
                    CLAY_STRING("No child items."),
                    labelConfig
                );
                break;
            }
            if (selectedControlChild[depth] >= count) {
                selectedControlChild[depth] = count - 1;
            }
            if (!GetControlChild(parent, childKind, selectedControlChild[depth], &selected)) {
                CLAY_TEXT(CLAY_STRING("Selected item is unavailable."), labelConfig);
                break;
            }

            const char *kindName = childKind == BLOCK_CONTROL_COLUMN
                ? "Column"
                : (childKind == BLOCK_CONTROL_ROW ? "Row" : "Block");
            char *labelBuffer = blockSelectionLabels[depth];
            size_t labelLength = 0;
            const char prefix[] = "Selected ";
            for (size_t i = 0; prefix[i] != '\0'; i++) {
                labelBuffer[labelLength++] = prefix[i];
            }
            for (size_t i = 0; kindName[i] != '\0'; i++) {
                labelBuffer[labelLength++] = kindName[i];
            }
            labelBuffer[labelLength++] = ' ';
            labelBuffer[labelLength++] = '(';
            AppendLabelNumber(labelBuffer, &labelLength, selectedControlChild[depth] + 1);
            labelBuffer[labelLength++] = '/';
            AppendLabelNumber(labelBuffer, &labelLength, count);
            labelBuffer[labelLength++] = ')';
            labelBuffer[labelLength] = '\0';
            Clay_String label = {
                .isStaticallyAllocated = false,
                .length = (int32_t)labelLength,
                .chars = labelBuffer
            };
            DropDownModel *dropdownModel = &blockControlDropdowns[depth];
            dropdownModel->count = (uint8_t)count;
            dropdownModel->selIdx = (uint8_t)selectedControlChild[depth];
            for (size_t option = 0; option < count; option++) {
                char *itemLabel = blockDropdownItemLabels[depth][option];
                size_t itemLabelLength = 0;
                for (size_t i = 0; kindName[i] != '\0'; i++) {
                    itemLabel[itemLabelLength++] = kindName[i];
                }
                itemLabel[itemLabelLength++] = ' ';
                AppendLabelNumber(itemLabel, &itemLabelLength, option + 1);
                itemLabel[itemLabelLength] = '\0';
                dropdownModel->items[option] = (DropDownItem){
                    .title = {
                        .isStaticallyAllocated = false,
                        .length = (int32_t)itemLabelLength,
                        .chars = itemLabel
                    },
                    .OnItemClick = SelectControlDropdownItem,
                    .arg = (void *)(intptr_t)(((depth + 1) << 8) | option)
                };
            }
            CLAY_AUTO_ID({
                .layout = {
                    .sizing = { CLAY_SIZING_GROW(), CLAY_SIZING_FIT() },
                    .layoutDirection = CLAY_TOP_TO_BOTTOM,
                    .childGap = PADDING_STD
                }
            }) {
                DropDownButton(dropdownModel, label, (Clay_Color)COLOR_DETAIL);
                MainButton(
                    CLAY_STRING("Size"),
                    (Clay_Color)COLOR_PRIMARY,
                    SelectSizeTarget,
                    (void *)(intptr_t)(depth + 1)
                );
            }
            if (selected.selType == BLOCK_CONTROL_ROW ||
                selected.selType == BLOCK_CONTROL_COLUMN) {
                CLAY_AUTO_ID({
                    .layout = {
                        .sizing = { CLAY_SIZING_GROW(), CLAY_SIZING_FIT() },
                        .layoutDirection = CLAY_LEFT_TO_RIGHT,
                        .childGap = PADDING_STD
                    }
                }) {
                    if (selected.selType == BLOCK_CONTROL_ROW) {
                        MainButton(
                            CLAY_STRING("+Column"),
                            (Clay_Color)COLOR_ACCENT,
                            AddColumn,
                            (void *)(intptr_t)(depth + 1)
                        );
                    } else {
                        MainButton(
                            CLAY_STRING("+Row"),
                            (Clay_Color)COLOR_ACCENT,
                            AddRow,
                            (void *)(intptr_t)(depth + 1)
                        );
                    }
                    MainButton(
                        CLAY_STRING("+Block"),
                        (Clay_Color)COLOR_ACCENT,
                        AddBlock,
                        (void *)(intptr_t)(depth + 1)
                    );
                }
            }

            CLAY_AUTO_ID({
                .layout = {
                    .sizing = {CLAY_SIZING_GROW(), CLAY_SIZING_FIXED(2)},
                },
                .backgroundColor = COLOR_OFFWHITE,
            }){}
            
            if (selected.selType == BLOCK_CONTROL_BLOCK) {
                break;
            }
            parent = selected;
            if (depth + 1 == MAX_BLOCK_CONTROL_DEPTH) {
                CLAY_TEXT(CLAY_STRING("Maximum control depth reached."), labelConfig);
            }
        }
        if (blockControlMessage[0] != '\0') {
            Clay_String message = {
                .isStaticallyAllocated = false,
                .length = (int32_t)StringLength(blockControlMessage),
                .chars = blockControlMessage
            };
            CLAY_TEXT(message, labelConfig);
        }
    }
}

#pragma endregion


#pragma region Exports

Clay_RenderCommandArray CreateLayout() {

    Clay_BeginLayout();
    snapshotFrame = notes[tab_idx].menu.isSnapShot;

    CLAY(CLAY_ID("panel"), {
        .layout = {
            .sizing = { CLAY_SIZING_GROW(), CLAY_SIZING_GROW() },
            .padding = CLAY_PADDING_ALL(PADDING_STD * 3),
        },
        .backgroundColor = COLOR_PRIMARY,
    }) {
        TabbedWindow(notes, sizeof(notes) / sizeof(notes[0]), tab_idx, OnAddTabClicked);
        if(showOverlay){
            ShowOverlay();
        }
        else if(showEditTabName){
            ShowEditTabName();
        }
        else if(showSizeOverlay){
            ShowSizeOverlay();
        }
    }
    
    return Clay_EndLayout(0);
}

CLAY_WASM_EXPORT("IsWindowMainSnapshotFrame")
bool IsWindowMainSnapshotFrame(void) {
    return snapshotFrame;
}

CLAY_WASM_EXPORT("GetWindowMainBounds")
bool GetWindowMainBounds(uint32_t outputAddress) {
    Clay_ElementData elementData = Clay_GetElementData(CLAY_ID("window_main_root"));
    if (!elementData.found) {
        return false;
    }

    float *bounds = (float *)(uintptr_t)outputAddress;
    bounds[0] = elementData.boundingBox.x;
    bounds[1] = elementData.boundingBox.y;
    bounds[2] = elementData.boundingBox.width;
    bounds[3] = elementData.boundingBox.height;
    return true;
}

CLAY_WASM_EXPORT("CompleteWindowMainSnapshot")
void CompleteWindowMainSnapshot(void) {
    if (tab_idx < MAX_TAB && notes[tab_idx].onClick != NULL) {
        notes[tab_idx].menu.isSnapShot = false;
    }
    snapshotFrame = false;
}

CLAY_WASM_EXPORT("InitializeClay") void InitializeClay(
    uint32_t arenaAddress, 
    float width, 
    float height
) {
    Clay_Arena *arena = (Clay_Arena *)(uintptr_t)arenaAddress;
    Clay_Initialize(*arena, (Clay_Dimensions){width, height}, (Clay_ErrorHandler){0});
}

CLAY_WASM_EXPORT("UpdateDrawFrame") Clay_RenderCommandArray UpdateDrawFrame(
    float width, 
    float height, 
    float mouseWheelX, 
    float mouseWheelY, 
    float mousePositionX, 
    float mousePositionY, 
    bool isTouchDown, 
    bool isMouseDown, 
    float deltaTime
){
    Clay_SetDebugModeEnabled(false);
    Clay_SetLayoutDimensions((Clay_Dimensions){width, height});
    Clay_SetPointerState((Clay_Vector2) {mousePositionX, mousePositionY}, isMouseDown || isTouchDown);
    Clay_UpdateScrollContainers(isTouchDown, (Clay_Vector2) {mouseWheelX, mouseWheelY}, deltaTime);
    return CreateLayout();
}

#pragma endregion


int main() {
    return 0;
}