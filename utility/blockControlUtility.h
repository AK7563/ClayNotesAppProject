#ifndef BLOCK_CONTROL_UTILITY_H
#define BLOCK_CONTROL_UTILITY_H

#include <stdbool.h>
#include <stddef.h>
#include "../models/blockControlModels.h"

struct TabModel;

/** Clamps a possibly-negative integer to the inclusive range from zero to maxCount. */
size_t ClampCount(int count, size_t maxCount);
/** Finds the highest-priority active control kind in a tab. */
BlockCtrlType GetActiveControlKind(
    const struct TabModel *tab,
    BlockCtrlType emptyKind
);
/** Returns the number of controls of one kind in a tab. */
size_t GetControlCount(const struct TabModel *tab, BlockCtrlType kind);
/** Resolves the child kind and count for a control node. */
bool GetControlChildList(
    BlockCtrlNode parent,
    BlockCtrlType emptyKind,
    BlockCtrlType *kind,
    size_t *count
);
/** Resolves a child node at an index for a parent control. */
bool GetCtrlChild(
    BlockCtrlNode parent,
    BlockCtrlType childKind,
    size_t index,
    BlockCtrlNode *child
);
/** Returns pointers to the dynamic and fixed sizing fields of a control. */
bool GetSelSizing(BlockCtrlNode node, float **dynamic, int **fixed);

#endif
