#ifndef NUMBER_UTILITY_H
#define NUMBER_UTILITY_H

#include <stdbool.h>
#include <stddef.h>

/** Parses a non-negative integer or optional-decimal number. */
bool ParseControlNumber(const char *text, bool allowDecimal, float *result);
/** Appends a decimal integer to a caller-managed output buffer. */
void AppendLabelNumber(char *output, size_t *length, size_t value);

#endif
