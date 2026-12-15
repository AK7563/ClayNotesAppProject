#include "../binder.h"

/* Render the side menu when open, or its collapsed menu handle otherwise. */
static void MakeSidebar(
    MenuState menuState
){
    Clay_FloatingElementConfig floatCfg = {
        .attachTo = CLAY_ATTACH_TO_PARENT,
        .attachPoints = {
            .element = CLAY_ATTACH_POINT_RIGHT_TOP,
            .parent = CLAY_ATTACH_POINT_RIGHT_TOP
        },
    };
    if(menuState.isMenuOpen){
        Clay_LayoutConfig floatLayout = {
            .sizing = {CLAY_SIZING_GROW(), CLAY_SIZING_GROW()},
            .padding = CLAY_PADDING_ALL(PADDING_STD),
            .childAlignment = CLAY_ALIGN_X_RIGHT
        };
        CLAY_AUTO_ID({
            .floating = floatCfg,
            .layout = floatLayout,
            .backgroundColor = {100,100,100,100},
            .cornerRadius= CLAY_CORNER_RADIUS(MARGIN_STD)
        }){
            CLAY_AUTO_ID({
                .layout = {
                    .sizing = {CLAY_SIZING_PERCENT(0.25), CLAY_SIZING_GROW()},
                    .padding = CLAY_PADDING_ALL(PADDING_STD),
                    .layoutDirection = CLAY_TOP_TO_BOTTOM,
                    .childGap = MARGIN_STD,
                },
                .backgroundColor = COLOR_WHITE,
                .cornerRadius= CLAY_CORNER_RADIUS(MARGIN_STD) 
            }){
                //Top Button
                CLAY_AUTO_ID({
                    .layout = {
                        .sizing = {CLAY_SIZING_GROW(), CLAY_SIZING_FIT()},
                        .layoutDirection = CLAY_LEFT_TO_RIGHT,
                        .childGap = MARGIN_STD,
                    },
                }){
                    //Back Button
                    MainButton(
                        CLAY_STRING("Delete"), 
                        (Clay_Color)COLOR_PRIMARY, 
                        menuState.OnMenuClick, 
                        (void *)NULL
                    );
                    // Print Button
                    MainButton(
                        CLAY_STRING("Print"), 
                        (Clay_Color)COLOR_PRIMARY, 
                        menuState.OnPrintClick, 
                        (void *)NULL
                    );
                }

                //Border
                CLAY_AUTO_ID({
                    .layout = {
                        .sizing = {CLAY_SIZING_GROW(), CLAY_SIZING_FIXED(2)},
                    },
                    .backgroundColor = COLOR_OFFWHITE,
                }){}

                //Contents
                CLAY(CLAY_ID("sidebar_content_scroll"), {
                    .layout = {
                        .sizing = {CLAY_SIZING_GROW(), CLAY_SIZING_GROW()},
                        .layoutDirection = CLAY_TOP_TO_BOTTOM,
                        .childGap = MARGIN_STD,
                    },
                    .clip = {
                        .vertical = true,
                        .childOffset = Clay_GetScrollOffset()
                    }
                }){
                    //Button Layout Loop
                    for (int i = 0; i < menuState.menuCount; i++){
                        MainButton(
                            menuState.menuItems[i].name, 
                            (Clay_Color)COLOR_DETAIL, 
                            menuState.menuItems[i].OnItemClick, 
                            (void *)NULL
                        );
                    }

                    //Border
                    CLAY_AUTO_ID({
                        .layout = {
                            .sizing = {CLAY_SIZING_GROW(), CLAY_SIZING_FIXED(2)},
                        },
                        .backgroundColor = COLOR_OFFWHITE,
                    }){}

                    //Custom Menu Loop
                    for (int i = 0; i < menuState.customMenuCount; i++){
                        CustomMenu menu = menuState.customMenuItems[i];
                        WindowSide(menu.MenuLayout, menu.title);
                    }
                }
                MainButton(CLAY_STRING("Back"), (Clay_Color)COLOR_DETAIL, menuState.OnMenuClick, (void *)NULL);
            }
        }
    }
    else{
        Clay_TextElementConfig textConfig = CLAY_TEXT_CONFIG({ .fontSize = 24, .textColor = COLOR_BLACK });
        CLAY_AUTO_ID({
            .floating = floatCfg,
            .layout = { 
                .padding = CLAY_PADDING_ALL(PADDING_STD),
                .sizing = { 
                    CLAY_SIZING_FIT(), 
                    CLAY_SIZING_FIT() 
                },
                .layoutDirection = CLAY_LEFT_TO_RIGHT,
                .childAlignment = CLAY_ALIGN_X_CENTER,
                .childGap = MARGIN_STD
            }, 
            .backgroundColor = COLOR_DETAIL,
            .cornerRadius= {0, 8, 8, 0} 
        }) {
            CLAY_TEXT(CLAY_STRING("Menu"), textConfig);
            Clay_OnHover(menuState.OnMenuClick, (void *)NULL);
        }
    } 
}

/* Render the main application frame around tab content. */
void WindowMain(
    void (children)(TabModel *),
    TabModel *tab,
    MenuState menuState
){
    Clay_LayoutConfig border_cfg = {
        .sizing = { CLAY_SIZING_GROW(), CLAY_SIZING_GROW() },
        .padding = CLAY_PADDING_ALL(PADDING_STD),
    };

    CLAY(CLAY_ID("window_main_root"), {
        .layout = border_cfg,
        .backgroundColor = COLOR_ACCENT,
        .cornerRadius= CLAY_CORNER_RADIUS(MARGIN_STD * 3),
    }) {
        CLAY_AUTO_ID({
            .layout = border_cfg,
            .backgroundColor = COLOR_DETAIL,
            .cornerRadius= CLAY_CORNER_RADIUS(MARGIN_STD * 2) 
        }) {
            CLAY_AUTO_ID({
                .layout = border_cfg,
                .backgroundColor = COLOR_PRIMARY,
                .cornerRadius= CLAY_CORNER_RADIUS(MARGIN_STD) 
            }) {
                children(tab);
                if (!menuState.isSnapShot){
                    MakeSidebar(menuState);
                }
            }
        }
    }
}

/* Render a titled panel with custom content in the side menu. */
void WindowSide(
    void (child)(void),
    Clay_String title
){
    Clay_LayoutConfig border_cfg = {
        .sizing = { CLAY_SIZING_GROW(), CLAY_SIZING_FIT(PADDING_STD * 5) },
        .padding = CLAY_PADDING_ALL(PADDING_STD/4),
    };

    Clay_LayoutConfig bg_cfg = {
        .sizing = { CLAY_SIZING_GROW(), CLAY_SIZING_FIT(PADDING_STD * 5) }
    };
    
    CLAY_AUTO_ID({
        .layout = (Clay_LayoutConfig){
            .layoutDirection = CLAY_TOP_TO_BOTTOM,
            .sizing = {CLAY_SIZING_GROW(), CLAY_SIZING_GROW()}
        }
    }){

        TabButton(title, (Clay_Color)COLOR_DETAIL, NULL, NULL, 0);
        CLAY_AUTO_ID({
            .layout = border_cfg,
            .backgroundColor = COLOR_DETAIL,
            .cornerRadius= {0, PADDING_STD, PADDING_STD, PADDING_STD}
        }) {
            CLAY_AUTO_ID({
                .layout = bg_cfg,
                .backgroundColor = COLOR_WHITE,
                .cornerRadius= CLAY_CORNER_RADIUS(PADDING_STD - PADDING_STD/4) 
            }) {
                child();
            }
        }
    }
    
}

/* Render the tab strip and selected tab, with snapshot mode special-cased. */
void TabbedWindow(
    TabNoteModel tabs[],
    int tab_count,
    int tab_index,
    void(*OnAddTabClicked)(Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData)
){
    if(tabs[tab_index].menu.isSnapShot){
        WindowMain(tabs[tab_index].child_layout, &tabs[tab_index].tab, tabs[tab_index].menu);
    }
    else{
        Clay_Color tab_color_list[] = {
            COLOR_ACCENT,
            COLOR_DETAIL
        };
        Clay_Color window_color     = (tab_index == 0) ? tab_color_list[0] : tab_color_list[1];
        int        window_radius    = MARGIN_STD * 3;
        CLAY_AUTO_ID({
            .layout = {
                .layoutDirection = CLAY_TOP_TO_BOTTOM,
                .sizing          = { CLAY_SIZING_GROW(), CLAY_SIZING_GROW() }
            }
        }){
            CLAY_AUTO_ID({
                .layout = {
                    .childGap = MARGIN_STD/4,
                    .layoutDirection = CLAY_LEFT_TO_RIGHT,
                    .sizing          = { CLAY_SIZING_GROW(), CLAY_SIZING_FIT() }
                }
            }){
                for (int i = 0; i < tab_count; i++){
                    Clay_Color tab_color;
                    int offset;
                    if(i == tab_index){
                        tab_color = tab_color_list[0];
                        offset    = 0;
                    }
                    else{
                        tab_color = tab_color_list[1];
                        offset    = MARGIN_STD;
                    }
                    if(tabs[i].onClick == NULL){
                        if(i < MAX_TAB){
                            CLAY(CLAY_IDI("tab_window", i),{
                                .clip = {
                                    .childOffset = {0, offset},
                                    .vertical    = true,
                                }
                            }){
                                Clay_OnHover(OnAddTabClicked, (void *)NULL);
                                AddTabButton();
                            }
                        }
                        break;
                    }
                    
                    CLAY(CLAY_IDI("tab_window", i),{
                        .clip = {
                            .childOffset = {0, offset},
                            .vertical    = true,
                        }
                    }){
                        TabButton(tabs[i].tab.title, tab_color, tabs[i].onClick, tabs[i].onClose, i);
                    }
                }
            }
            
            CLAY_AUTO_ID({
                .backgroundColor = window_color,
                .cornerRadius = {
                    0, 
                    window_radius, 
                    window_radius, 
                    window_radius
                },
                .layout = {
                    .sizing = { 
                        CLAY_SIZING_GROW(), 
                        CLAY_SIZING_GROW() 
                    }
                }
            }){
                WindowMain(tabs[tab_index].child_layout, &tabs[tab_index].tab, tabs[tab_index].menu);
            }
        }
    }
}
