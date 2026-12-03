#ifndef TAB_UTILITY_H
#define TAB_UTILITY_H

struct BlockUnt;
struct BlockRow;
struct BlockCol;
struct TabModel;
struct TabNoteModel;

void CopyBlockText(struct BlockUnt *dest, const struct BlockUnt *src);
void CopyTabTexts(struct TabModel *dest, const struct TabModel *src);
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
