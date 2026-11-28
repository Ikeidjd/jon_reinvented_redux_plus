#include "input_utils.h"

#include <stdio.h>
#include <assert.h>

#include "char_utils.h"

void read_until(StringBuilder* chars, bool (*predicate)(char c)) {
    while (true) {
        char c = getchar();

        if (predicate(c)) {
            ungetc(c, stdin);
            return;
        }

        dyna_append(chars, c);
    }

    assert(false && "Unreachable");
}

void read_while(StringBuilder* chars, bool (*predicate)(char c)) {
    while (true) {
        char c = getchar();

        if (!predicate(c)) {
            ungetc(c, stdin);
            return;
        }

        dyna_append(chars, c);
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

void readln(StringBuilder* chars) {
    read_until(chars, is_newline);
    getchar(); // Consume the newline
    if (chars->data[chars->length - 1] == '\r') chars->length--;
}

SvToIntResult read_i64(i64* out) {
    StringBuilder chars;
    dyna_init(&chars);

    read_skip_whitespace();

    char c = getchar();
    if (c == '-') {
        dyna_append(&chars, c);
    } else {
        ungetc(c, stdin);
    }

    read_while(&chars, is_ascii_digit);

    StringView sv = sv_new(chars.data, chars.length);
    SvToIntResult result = sv_to_i64(sv, out);

    dyna_destroy(&chars);
    return result;
}

bool read_f64(f64* out) {
    StringBuilder chars;
    dyna_init(&chars);

    read_skip_whitespace();

    char c = getchar();
    if (c == '-') {
        dyna_append(&chars, c);
    } else {
        ungetc(c, stdin);
    }

    read_while(&chars, is_ascii_digit);

    c = getchar();
    if (c == '.') {
        dyna_append(&chars, c);
        read_while(&chars, is_ascii_digit);
    } else {
        ungetc(c, stdin);
    }

    StringView sv = sv_new(chars.data, chars.length);
    bool result = sv_to_f64(sv, out);

    dyna_destroy(&chars);
    return result;
}

char read_char(void) {
    return getchar();
}

bool read_bool(bool* out) {
    StringBuilder chars;
    dyna_init(&chars);

    read_skip_whitespace();

    read_while(&chars, is_ascii_alpha);

    StringView sv = sv_new(chars.data, chars.length);
    bool result = sv_to_bool(sv, out);

    dyna_destroy(&chars);
    return result;
}

SvToIntResult readln_i64(i64* out) {
    StringBuilder chars;
    dyna_init(&chars);

    readln(&chars);

    StringView sv = sv_new(chars.data, chars.length);
    SvToIntResult result = sv_to_i64(sv, out);

    dyna_destroy(&chars);
    return result;
}

bool readln_f64(f64* out) {
    StringBuilder chars;
    dyna_init(&chars);

    readln(&chars);

    StringView sv = sv_new(chars.data, chars.length);
    bool result = sv_to_f64(sv, out);

    dyna_destroy(&chars);
    return result;
}

bool readln_char(char* out) {
    StringBuilder chars;
    dyna_init(&chars);

    readln(&chars);

    bool result = chars.length == 1;
    if (result) *out = chars.data[0];

    dyna_destroy(&chars);
    return result;
}

bool readln_bool(bool* out) {
    StringBuilder chars;
    dyna_init(&chars);

    readln(&chars);

    StringView sv = sv_new(chars.data, chars.length);
    bool result = sv_to_bool(sv, out);

    dyna_destroy(&chars);
    return result;
}
