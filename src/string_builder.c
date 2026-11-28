#include "string_builder.h"

#include <stdio.h>
#include <stdarg.h>

void sb_appendf(StringBuilder* sb, const char* fmt, ...) {
    va_list args;

    va_start(args, fmt);
    int n = vsnprintf(NULL, 0, fmt, args);
    printf("YO %d\n", n);
    va_end(args);

    size_t target_length = sb->length + n + 1; // Includes the null terminator
    dyna_expand_to_at_least(sb, target_length);

    va_start(args, fmt);
    vsnprintf(sb->data + sb->length, n + 1, fmt, args); // Includes the null terminator
    va_end(args);

    sb->length += n;
}
