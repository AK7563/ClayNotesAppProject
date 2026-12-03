#ifndef BLOCK_CONTROL_UTILITY_H
#define BLOCK_CONTROL_UTILITY_H

#include <stdbool.h>
#include <stddef.h>
#include "../models/blockControlModels.h"

struct TabModel;

size_t ClampCount(int count, size_t maxCount);
BlockControlType GetActiveControlKind(
    const struct TabModel *tab,
    BlockControlType emptyKind
);
size_t GetControlCount(const struct TabModel *tab, BlockControlType kind);
bool GetControlChildList(
    BlockControlNode parent,
    BlockControlType emptyKind,
    BlockControlType *kind,
    size_t *count
);
bool GetControlChild(
    BlockControlNode parent,
    BlockControlType childKind,
    size_t index,
    BlockControlNode *child
);
bool GetSelectedSizeTarget(BlockControlNode node, float **dynamic, int **fixed);

#endif
