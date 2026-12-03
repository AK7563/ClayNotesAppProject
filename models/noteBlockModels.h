#ifndef note_block_model_h
#define note_block_model_h

#include "../binder.h"

typedef struct BlockRow BlockRow;
typedef struct BlockCol BlockCol;
typedef struct BlockUnt BlockUnt;
typedef struct TabModel TabModel;

struct BlockUnt
{
    Clay_String title;
    Clay_String content;
    char titleBuffer[128];
    char contentBuffer[1024];
    EditTextState titleState;
    EditTextState contentState;
    float dynamic;
    int size;
};

struct BlockCol
{
    float dynamic;
    int size;
    int size_row;
    int size_unt;
    BlockUnt block[MAX_UNT];
    BlockRow *row[MAX_ROW];
};

struct BlockRow
{
    float dynamic;
    int size;
    int size_col;
    int size_unt;
    BlockCol *collumn[MAX_COL];
    BlockUnt block[MAX_UNT];
};

struct TabModel
{
    Clay_String title;
    int size_col;
    int size_row;
    int size_unt;
    BlockCol collumn[MAX_COL];
    BlockUnt block[MAX_UNT];
    BlockRow row[MAX_ROW];
};

#endif