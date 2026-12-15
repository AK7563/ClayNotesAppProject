#ifndef UNUSED_H
#define UNUSED_H
#include "./binder.h"

TabNoteModel tab = (TabNoteModel){
    .tab = {
        .title = CLAY_STRING("Haaaiiii :3"),
        .size_col = 2,
        .collumn = {
            {
                .size_unt = 1,
                .block = {
                    {
                        .title = CLAY_STRING("Hewwwoooo X3"),
                        .content = CLAY_STRING("It took so many hours for me to make this project >w<")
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
                                .title = CLAY_STRING("Mew Corner"),
                                .content = CLAY_STRING("Mrrrrpp Mrowww Mew Meeooowwww Prrrrrrrrr")
                            }
                        }
                    },
                    &(BlockRow){
                        .size_unt = 1,
                        .block = {
                            {
                                .title = CLAY_STRING("Haiiiiiii"),
                                .content = CLAY_STRING("Created by SN(\"Essen/Karri\")75HC595")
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
        // .OnMenuClick  = OnMenuClicked,
        // .OnPrintClick = OnPrintClicked
    },
    .child_layout = Note_Layout,
    // .onClick = OnTabClicked,
    // .onClose = OnCloseTabClicked
};

#endif