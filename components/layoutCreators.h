#ifndef layout_creator_h
#define layout_creator_h
#include "../binder.h"

void Create_Unt(BlockUnt data[MAX_UNT], size_t size_unt);
void Create_Col(BlockCol data[MAX_COL], size_t size_col);
void Create_Row(BlockRow data[MAX_ROW], size_t size_row);
void Create_Col_Ptr(BlockCol *data[MAX_COL], size_t size_col);
void Create_Row_Ptr(BlockRow *data[MAX_ROW], size_t size_row);
void Note_Layout(TabModel *tab);

#endif