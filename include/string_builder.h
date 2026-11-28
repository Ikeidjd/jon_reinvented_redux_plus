#pragma once

#include "dynamic_array.h"

typedef DynamicArray(char) StringBuilder;

void sb_appendf(StringBuilder* sb, const char* fmt, ...) __attribute__((format(printf, 2, 3)));
