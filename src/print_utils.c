#include "print_utils.h"

#include "char_utils.h"

void char_repr_fprint(FILE* file, char c) {
    switch (c) {
        case '\a': {
            fprintf(file, "\\a");
        } break;
        case '\b': {
            fprintf(file, "\\b");
        } break;
        case '\e': {
            fprintf(file, "\\e");
        } break;
        case '\f': {
            fprintf(file, "\\f");
        } break;
        case '\n': {
            fprintf(file, "\\n");
        } break;
        case '\r': {
            fprintf(file, "\\r");
        } break;
        case '\t': {
            fprintf(file, "\\t");
        } break;
        case '\v': {
            fprintf(file, "\\v");
        } break;
        case '\\': {
            fprintf(file, "\\\\");
        } break;
        case '\'': {
            fprintf(file, "\\\'");
        } break;
        case '\"': {
            fprintf(file, "\\\"");
        } break;
        default: {
            if (is_ascii_printable(c)) {
                fputc(c, file);
            } else {
                fprintf(file, "\\x%x", (unsigned char) c);
            }
        } break;
    }
}

void char_repr_quoted_fprint(FILE* file, char c) {
    fputc('\'', file);
    char_repr_fprint(file, c);
    fputc('\'', file);
}
