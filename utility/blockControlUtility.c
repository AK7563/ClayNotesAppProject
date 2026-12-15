#include "../binder.h"
#include "blockControlUtility.h"

/* Clamp a control count to an available array capacity. */
size_t ClampCount(int count, size_t maxCount) {
    if (count <= 0) {
        return 0;
    }
    return (size_t)count > maxCount ? maxCount : (size_t)count;
}

/* Find the first active root control kind, or return the supplied fallback. */
BlockCtrlType GetActiveControlKind(
    const TabModel *tab,
    BlockCtrlType emptyKind
) {
    if (tab->size_row > 0) {
        return BLOCK_CONTROL_ROW;
    }
    if (tab->size_col > 0) {
        return BLOCK_CONTROL_COLUMN;
    }
    if (tab->size_unt > 0) {
        return BLOCK_CONTROL_BLOCK;
    }
    return emptyKind;
}

/* Return the bounded number of controls of the requested kind. */
size_t GetControlCount(const TabModel *tab, BlockCtrlType kind) {
    switch (kind) {
        case BLOCK_CONTROL_COLUMN: return ClampCount(tab->size_col, MAX_COL);
        case BLOCK_CONTROL_ROW: return ClampCount(tab->size_row, MAX_ROW);
        case BLOCK_CONTROL_BLOCK: return ClampCount(tab->size_unt, MAX_UNT);
        case BLOCK_CONTROL_NONE:
        case BLOCK_CONTROL_ROOT:
            return 0;
    }
    return 0;
}

/* Resolve a node's valid child kind and child count. */
bool GetControlChildList(
    BlockCtrlNode parent,
    BlockCtrlType emptyKind,
    BlockCtrlType *kind,
    size_t *count
) {
    *kind = BLOCK_CONTROL_NONE;
    *count = 0;
    switch (parent.selType) {
        case BLOCK_CONTROL_ROOT:
            *kind = GetActiveControlKind(parent.value.tab, emptyKind);
            *count = GetControlCount(parent.value.tab, *kind);
            return *count > 0;
        case BLOCK_CONTROL_COLUMN: {
            BlockCol *column = parent.value.col;
            if (column->size_row > 0 && column->size_unt == 0) {
                *kind = BLOCK_CONTROL_ROW;
                *count = ClampCount(column->size_row, MAX_ROW);
            } else if (column->size_unt > 0 && column->size_row == 0) {
                *kind = BLOCK_CONTROL_BLOCK;
                *count = ClampCount(column->size_unt, MAX_UNT);
            }
            return *count > 0;
        }
        case BLOCK_CONTROL_ROW: {
            BlockRow *row = parent.value.row;
            if (row->size_col > 0 && row->size_unt == 0) {
                *kind = BLOCK_CONTROL_COLUMN;
                *count = ClampCount(row->size_col, MAX_COL);
            } else if (row->size_unt > 0 && row->size_col == 0) {
                *kind = BLOCK_CONTROL_BLOCK;
                *count = ClampCount(row->size_unt, MAX_UNT);
            }
            return *count > 0;
        }
        case BLOCK_CONTROL_BLOCK:
        case BLOCK_CONTROL_NONE:
            return false;
    }
    return false;
}

/* Resolve one child node beneath a root, row, or column. */
bool GetCtrlChild(
    BlockCtrlNode parent,
    BlockCtrlType childKind,
    size_t index,
    BlockCtrlNode *child
) {
    child->selType = childKind;
    switch (parent.selType) {
        case BLOCK_CONTROL_ROOT:
            switch (childKind) {
                case BLOCK_CONTROL_COLUMN:
                    child->value.col = &parent.value.tab->collumn[index];
                    return true;
                case BLOCK_CONTROL_ROW:
                    child->value.row = &parent.value.tab->row[index];
                    return true;
                case BLOCK_CONTROL_BLOCK:
                    child->value.unt = &parent.value.tab->block[index];
                    return true;
                default:
                    return false;
            }
        case BLOCK_CONTROL_COLUMN:
            if (childKind == BLOCK_CONTROL_ROW) {
                child->value.row = parent.value.col->row[index];
                return child->value.row != NULL;
            }
            if (childKind == BLOCK_CONTROL_BLOCK) {
                child->value.unt = &parent.value.col->block[index];
                return true;
            }
            return false;
        case BLOCK_CONTROL_ROW:
            if (childKind == BLOCK_CONTROL_COLUMN) {
                child->value.col = parent.value.row->collumn[index];
                return child->value.col != NULL;
            }
            if (childKind == BLOCK_CONTROL_BLOCK) {
                child->value.unt = &parent.value.row->block[index];
                return true;
            }
            return false;
        case BLOCK_CONTROL_BLOCK:
        case BLOCK_CONTROL_NONE:
            return false;
    }
    return false;
}

/* Return sizing-field pointers for a supported control node. */
bool GetSelSizing(
    BlockCtrlNode node,
    float **dynamic,
    int **fixed
) {
    switch (node.selType) {
        case BLOCK_CONTROL_COLUMN:
            *dynamic = &node.value.col->dynamic;
            *fixed = &node.value.col->size;
            return true;
        case BLOCK_CONTROL_ROW:
            *dynamic = &node.value.row->dynamic;
            *fixed = &node.value.row->size;
            return true;
        case BLOCK_CONTROL_BLOCK:
            *dynamic = &node.value.unt->dynamic;
            *fixed = &node.value.unt->size;
            return true;
        case BLOCK_CONTROL_ROOT:
        case BLOCK_CONTROL_NONE:
            return false;
    }
    return false;
}
