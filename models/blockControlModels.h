#ifndef BLOCK_CONTROL_MODELS_H
#define BLOCK_CONTROL_MODELS_H

#define MAX_BLOCK_CONTROL_DEPTH 16

typedef enum BlockControlType {
    BLOCK_CONTROL_NONE = 0,
    BLOCK_CONTROL_ROOT,
    BLOCK_CONTROL_COLUMN,
    BLOCK_CONTROL_ROW,
    BLOCK_CONTROL_BLOCK
} BlockControlType;

typedef struct BlockControlNode {
    BlockControlType selType;
    union {
        struct TabModel *tab;
        struct BlockCol *col;
        struct BlockRow *row;
        struct BlockUnt *unt;
    } value;
} BlockControlNode;

#endif
