#include "../binder.h"
#include "blockUtility.h"
#include "stringUtility.h"

/* Copy a block, keeping edit-text pointers connected to the destination block. */
void CopyBlockValue(BlockUnt *dest, const BlockUnt *src) {
    *dest = *src;
    if (src->titleState.value == src->titleBuffer) {
        dest->titleState.value = dest->titleBuffer;
    }
    if (src->contentState.value == src->contentBuffer) {
        dest->contentState.value = dest->contentBuffer;
    }
}

/* Initialize a block's model strings and clear its editable state. */
void InitializeBlock(BlockUnt *block, const char *title, const char *content) {
    *block = (BlockUnt){0};
    block->title = (Clay_String){
        .isStaticallyAllocated = true,
        .length = (int32_t)StringLength(title),
        .chars = title
    };
    block->content = (Clay_String){
        .isStaticallyAllocated = true,
        .length = (int32_t)StringLength(content),
        .chars = content
    };
}

/* Initialize a column with one default block. */
void InitializeColumn(BlockCol *column, const char *title) {
    *column = (BlockCol){ .size_unt = 1 };
    InitializeBlock(&column->block[0], title, "New Content");
}

/* Initialize a row with one default block. */
void InitializeRow(BlockRow *row, const char *title) {
    *row = (BlockRow){ .size_unt = 1 };
    InitializeBlock(&row->block[0], title, "New Content");
}

/* Recursively collect blocks below a column. */
static void GetColBlocks(
    const BlockCol *column,
    BlockUnt blocks[MAX_UNT],
    size_t *copiedCount,
    size_t *totalCount,
    size_t depth
);

/* Recursively collect blocks below a row. */
static void GetRowBlocks(
    const BlockRow *row,
    BlockUnt blocks[MAX_UNT],
    size_t *copiedCount,
    size_t *totalCount,
    size_t depth
) {
    if (row == NULL || depth > MAX_ROW + MAX_COL) {
        return;
    }
    size_t blockCount = ClampCount(row->size_unt, MAX_UNT);
    for (size_t i = 0; i < blockCount; i++) {
        (*totalCount)++;
        if (*copiedCount < MAX_UNT) {
            CopyBlockValue(&blocks[(*copiedCount)++], &row->block[i]);
        }
    }
    size_t columnCount = ClampCount(row->size_col, MAX_COL);
    for (size_t i = 0; i < columnCount; i++) {
        if (row->collumn[i] != NULL) {
            GetColBlocks(row->collumn[i], blocks, copiedCount, totalCount, depth + 1);
        }
    }
}

/* Recursively collect blocks below a column. */
static void GetColBlocks(
    const BlockCol *column,
    BlockUnt blocks[MAX_UNT],
    size_t *copiedCount,
    size_t *totalCount,
    size_t depth
) {
    if (column == NULL || depth > MAX_ROW + MAX_COL) {
        return;
    }
    size_t blockCount = ClampCount(column->size_unt, MAX_UNT);
    for (size_t i = 0; i < blockCount; i++) {
        (*totalCount)++;
        if (*copiedCount < MAX_UNT) {
            CopyBlockValue(&blocks[(*copiedCount)++], &column->block[i]);
        }
    }
    size_t rowCount = ClampCount(column->size_row, MAX_ROW);
    for (size_t i = 0; i < rowCount; i++) {
        if (column->row[i] != NULL) {
            GetRowBlocks(column->row[i], blocks, copiedCount, totalCount, depth + 1);
        }
    }
}

/* Collect every block reachable from a tab. */
void GetTabBlocks(
    const TabModel *tab,
    BlockUnt blocks[MAX_UNT],
    size_t *copiedCount,
    size_t *totalCount
) {
    *copiedCount = 0;
    *totalCount = 0;
    if (tab->size_unt > 0) {
        size_t count = ClampCount(tab->size_unt, MAX_UNT);
        for (size_t i = 0; i < count; i++) {
            (*totalCount)++;
            if (*copiedCount < MAX_UNT) {
                CopyBlockValue(&blocks[(*copiedCount)++], &tab->block[i]);
            }
        }
    }
    for (size_t i = 0; i < ClampCount(tab->size_col, MAX_COL); i++) {
        GetColBlocks(&tab->collumn[i], blocks, copiedCount, totalCount, 0);
    }
    for (size_t i = 0; i < ClampCount(tab->size_row, MAX_ROW); i++) {
        GetRowBlocks(&tab->row[i], blocks, copiedCount, totalCount, 0);
    }
}

/* Collect blocks reachable from a selected row or column. */
void GetContainerBlocks(
    BlockCtrlNode container,
    BlockUnt blocks[MAX_UNT],
    size_t *copiedCount,
    size_t *totalCount
) {
    *copiedCount = 0;
    *totalCount = 0;
    if (container.selType == BLOCK_CONTROL_ROW) {
        BlockRow *row = container.value.row;
        for (size_t i = 0; i < ClampCount(row->size_col, MAX_COL); i++) {
            if (row->collumn[i] != NULL) {
                GetColBlocks(
                    row->collumn[i],
                    blocks,
                    copiedCount,
                    totalCount,
                    0
                );
            }
        }
    } else if (container.selType == BLOCK_CONTROL_COLUMN) {
        BlockCol *column = container.value.col;
        for (size_t i = 0; i < ClampCount(column->size_row, MAX_ROW); i++) {
            if (column->row[i] != NULL) {
                GetRowBlocks(
                    column->row[i],
                    blocks,
                    copiedCount,
                    totalCount,
                    0
                );
            }
        }
    }
}
