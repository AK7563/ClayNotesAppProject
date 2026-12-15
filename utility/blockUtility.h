#ifndef BLOCK_UTILITY_H
#define BLOCK_UTILITY_H

#include <stddef.h>
#include "../models/blockControlModels.h"
#include "../resources/values.h"

struct BlockUnt;
struct BlockCol;
struct BlockRow;
struct TabModel;

/** Copies a block while rebasing pointers to its embedded edit buffers. */
void CopyBlockValue(struct BlockUnt *dest, const struct BlockUnt *src);
/** Initializes a note block with a title and content. */
void InitializeBlock(struct BlockUnt *block, const char *title, const char *content);
/** Initializes a column containing one default block. */
void InitializeColumn(struct BlockCol *column, const char *title);
/** Initializes a row containing one default block. */
void InitializeRow(struct BlockRow *row, const char *title);
/** Collects all blocks reachable from a tab, up to the output capacity. */
void GetTabBlocks(
    const struct TabModel *tab,
    struct BlockUnt *blocks,
    size_t *copiedCount,
    size_t *totalCount
);
/** Collects blocks contained by a selected row or column. */
void GetContainerBlocks(
    BlockCtrlNode container,
    struct BlockUnt *blocks,
    size_t *copiedCount,
    size_t *totalCount
);

#endif
