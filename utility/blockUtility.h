#ifndef BLOCK_UTILITY_H
#define BLOCK_UTILITY_H

#include <stddef.h>
#include "../models/blockControlModels.h"
#include "../resources/values.h"

struct BlockUnt;
struct BlockCol;
struct BlockRow;
struct TabModel;

void CopyBlockValue(struct BlockUnt *dest, const struct BlockUnt *src);
void InitializeBlock(struct BlockUnt *block, const char *title, const char *content);
void InitializeColumn(struct BlockCol *column, const char *title);
void InitializeRow(struct BlockRow *row, const char *title);
void GetTabBlocks(
    const struct TabModel *tab,
    struct BlockUnt *blocks,
    size_t *copiedCount,
    size_t *totalCount
);
void GetContainerBlocks(
    BlockControlNode container,
    struct BlockUnt *blocks,
    size_t *copiedCount,
    size_t *totalCount
);

#endif
