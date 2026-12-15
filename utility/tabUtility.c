#include "../binder.h"
#include "tabUtility.h"

/* Reconnect a copied block to the edit buffer stored in the destination block. */
void CopyBlockText(BlockUnt *dest, const BlockUnt *src) {
    if (src->titleState.value == src->titleBuffer) {
        dest->titleState.value = dest->titleBuffer;
    }
    if (src->contentState.value == src->contentBuffer) {
        dest->contentState.value = dest->contentBuffer;
    }
}

/* Reconnect all known edit-text buffers after copying a tab. */
void CopyTabTexts(TabModel *dest, const TabModel *src) {
    for (size_t i = 0; i < MAX_UNT; i++) {
        CopyBlockText(&dest->block[i], &src->block[i]);
    }
    for (size_t i = 0; i < MAX_COL; i++) {
        for (size_t j = 0; j < MAX_UNT; j++) {
            CopyBlockText(&dest->collumn[i].block[j], &src->collumn[i].block[j]);
        }
    }
    for (size_t i = 0; i < MAX_ROW; i++) {
        for (size_t j = 0; j < MAX_UNT; j++) {
            CopyBlockText(&dest->row[i].block[j], &src->row[i].block[j]);
        }
    }
}

/* Reconnect copied row-to-column pointers to the destination tab arrays. */
void RebaseBlockRowColumns(
    BlockRow *row,
    const TabNoteModel *src,
    TabNoteModel *dest,
    const BlockCol *srcColumns,
    BlockCol *destColumns
) {
    for (size_t columnIndex = 0; columnIndex < MAX_COL; columnIndex++) {
        for (size_t sourceColumn = 0; sourceColumn < MAX_COL; sourceColumn++) {
            if (row->collumn[columnIndex] == &src->tab.collumn[sourceColumn]) {
                row->collumn[columnIndex] = &dest->tab.collumn[sourceColumn];
                break;
            }
        }
        for (size_t sourceColumn = 0; sourceColumn < 255; sourceColumn++) {
            if (row->collumn[columnIndex] == &srcColumns[sourceColumn]) {
                row->collumn[columnIndex] = &destColumns[sourceColumn];
                break;
            }
        }
    }
}

/* Reconnect copied column-to-row pointers to the destination tab arrays. */
void RebaseBlockColumnRows(
    BlockCol *column,
    const TabNoteModel *src,
    TabNoteModel *dest,
    const BlockRow *srcRows,
    BlockRow *destRows
) {
    for (size_t rowIndex = 0; rowIndex < MAX_ROW; rowIndex++) {
        for (size_t sourceRow = 0; sourceRow < MAX_ROW; sourceRow++) {
            if (column->row[rowIndex] == &src->tab.row[sourceRow]) {
                column->row[rowIndex] = &dest->tab.row[sourceRow];
                break;
            }
            if (column->row[rowIndex] == &srcRows[sourceRow]) {
                column->row[rowIndex] = &destRows[sourceRow];
                break;
            }
        }
        for (size_t sourceRow = MAX_ROW; sourceRow < 255; sourceRow++) {
            if (column->row[rowIndex] == &srcRows[sourceRow]) {
                column->row[rowIndex] = &destRows[sourceRow];
                break;
            }
        }
    }
}
