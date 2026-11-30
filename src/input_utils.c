#include "input_utils.h"

#include <stdio.h>
#include <assert.h>

#include "char_utils.h"

void read_until(StringBuilder* sb, bool (*predicate)(char c)) {
    while (true) {
        char c = getchar();

        if (predicate(c)) {
            ungetc(c, stdin);
            return;
        }

        dyna_append(sb, c);
    }

    assert(false && "Unreachable");
}

void read_while(StringBuilder* sb, bool (*predicate)(char c)) {
    while (true) {
        char c = getchar();

        if (!predicate(c)) {
            ungetc(c, stdin);
            return;
        }

        dyna_append(sb, c);
    }

    assert(false && "Unreachable");
}

void read_skip_whitespace(void) {
    while (true) {
        char c = getchar();

        if (!is_ascii_whitespace(c)) {
            ungetc(c, stdin);
            break;
        }
    }
}

static bool is_newline(char c) {
    return c == '\n';
}

void readln(StringBuilder* sb) {
    read_until(sb, is_newline);
    getchar(); // Consume the newline
    if (sb->data[sb->length - 1] == '\r') sb->length--;
}

SvToIntResult read_i64(i64* out) {
    StringBuilder sb;
    dyna_init(&sb);

    read_skip_whitespace();

    char c = getchar();
    if (c == '-') {
        dyna_append(&sb, c);
    } else {
        ungetc(c, stdin);
    }

    read_while(&sb, is_ascii_digit);

    StringView sv = sv_new(sb.data, sb.length);
    SvToIntResult result = sv_to_i64(sv, out);

    dyna_destroy(&sb);
    return result;
}

bool read_f64(f64* out) {
    StringBuilder sb;
    dyna_init(&sb);

    read_skip_whitespace();

    char c = getchar();
    if (c == '-') {
        dyna_append(&sb, c);
    } else {
        ungetc(c, stdin);
    }

    read_while(&sb, is_ascii_digit);

    c = getchar();
    if (c == '.') {
        dyna_append(&sb, c);
        read_while(&sb, is_ascii_digit);
    } else {
        ungetc(c, stdin);
    }

    StringView sv = sv_new(sb.data, sb.length);
    bool result = sv_to_f64(sv, out);

    dyna_destroy(&sb);
    return result;
}

char read_char(void) {
    return getchar();
}

bool read_bool(bool* out) {
    StringBuilder sb;
    dyna_init(&sb);

    read_skip_whitespace();

    read_while(&sb, is_ascii_alpha);

    StringView sv = sv_new(sb.data, sb.length);
    bool result = sv_to_bool(sv, out);

    dyna_destroy(&sb);
    return result;
}

void read_string(StringBuilder* sb) {
    read_skip_whitespace();
    read_until(sb, is_ascii_whitespace);
}

SvToIntResult readln_i64(i64* out) {
    StringBuilder sb;
    dyna_init(&sb);

    readln(&sb);

    StringView sv = sv_new(sb.data, sb.length);
    SvToIntResult result = sv_to_i64(sv, out);

    dyna_destroy(&sb);
    return result;
}

bool readln_f64(f64* out) {
    StringBuilder sb;
    dyna_init(&sb);

    readln(&sb);

    StringView sv = sv_new(sb.data, sb.length);
    bool result = sv_to_f64(sv, out);

    dyna_destroy(&sb);
    return result;
}

bool readln_char(char* out) {
    StringBuilder sb;
    dyna_init(&sb);

    readln(&sb);

    bool result = sb.length == 1;
    if (result) *out = sb.data[0];

    dyna_destroy(&sb);
    return result;
}

bool readln_bool(bool* out) {
    StringBuilder sb;
    dyna_init(&sb);

    readln(&sb);

    StringView sv = sv_new(sb.data, sb.length);
    bool result = sv_to_bool(sv, out);

    dyna_destroy(&sb);
    return result;
}
