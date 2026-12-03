#ifndef NUMBER_UTILITY_H
#define NUMBER_UTILITY_H

#include <stdbool.h>
#include <stddef.h>

bool ParseControlNumber(const char *text, bool allowDecimal, float *result);
void AppendLabelNumber(char *output, size_t *length, size_t value);

#endif
