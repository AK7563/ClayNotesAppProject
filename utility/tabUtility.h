#ifndef TAB_UTILITY_H
#define TAB_UTILITY_H

struct BlockUnt;
struct BlockRow;
struct BlockCol;
struct TabModel;
struct TabNoteModel;

/** Reconnects a copied block's edit-text state to the destination buffer. */
void CopyBlockText(struct BlockUnt *dest, const struct BlockUnt *src);
/** Reconnects edit-text buffers throughout a copied tab. */
void CopyTabTexts(struct TabModel *dest, const struct TabModel *src);
/** Rebases row column pointers after tab storage has been copied or moved. */
void RebaseBlockRowColumns(
    struct BlockRow *row,
    const struct TabNoteModel *src,
    struct TabNoteModel *dest,
    const struct BlockCol *srcColumns,
    struct BlockCol *destColumns
);
void RebaseBlockColumnRows(
    struct BlockCol *column,
    const struct TabNoteModel *src,
    struct TabNoteModel *dest,
    const struct BlockRow *srcRows,
    struct BlockRow *destRows
);

#endif
