#include "../binder.h"
#include "blockUtility.h"
#include "stringUtility.h"

void CopyBlockValue(BlockUnt *dest, const BlockUnt *src) {
    *dest = *src;
    if (src->titleState.value == src->titleBuffer) {
        dest->titleState.value = dest->titleBuffer;
    }
    if (src->contentState.value == src->contentBuffer) {
        dest->contentState.value = dest->contentBuffer;
    }
}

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

void InitializeColumn(BlockCol *column, const char *title) {
    *column = (BlockCol){ .size_unt = 1 };
    InitializeBlock(&column->block[0], title, "New Content");
}

void InitializeRow(BlockRow *row, const char *title) {
    *row = (BlockRow){ .size_unt = 1 };
    InitializeBlock(&row->block[0], title, "New Content");
}

static void GetColBlocks(
    const BlockCol *column,
    BlockUnt blocks[MAX_UNT],
    size_t *copiedCount,
    size_t *totalCount,
    size_t depth
);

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

void GetContainerBlocks(
    BlockControlNode container,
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
