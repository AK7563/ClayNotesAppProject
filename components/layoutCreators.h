#ifndef layout_creator_h
#define layout_creator_h
#include "../binder.h"

/** Renders a fixed array of note blocks. */
void Create_Unt(BlockUnt data[MAX_UNT], size_t size_unt);
/** Renders a fixed array of columns. */
void Create_Col(BlockCol data[MAX_COL], size_t size_col);
/** Renders a fixed array of rows. */
void Create_Row(BlockRow data[MAX_ROW], size_t size_row);
/** Renders an array of pointer-backed columns. */
void Create_Col_Ptr(BlockCol *data[MAX_COL], size_t size_col);
/** Renders an array of pointer-backed rows. */
void Create_Row_Ptr(BlockRow *data[MAX_ROW], size_t size_row);
/** Chooses the top-level row, column, or block layout for a tab. */
void Note_Layout(TabModel *tab);

#endif