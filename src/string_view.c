#include "string_view.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "char_utils.h"

StringView sv_cstr(const char* str) {
    return sv_new(str, strlen(str));
}

StringView sv_new(const char* str, size_t length) {
    return (StringView) {
        .data = str,
        .length = length,
    };
}

StringView sv_slice(StringView sv, size_t start, size_t length) {
    return (StringView) {
        .data = sv.data + start,
        .length = length,
    };
}

StringView sv_slice_from(StringView sv, size_t start) {
    return sv_slice(sv, start, sv.length - start);
}

StringView sv_slice_until(StringView sv, size_t length) {
    return sv_slice(sv, 0, length);
}

StringView sv_first_line(StringView sv) {
    size_t i = 0;

    for (; i < sv.length; i++) {
        if (sv.data[i] == '\n') break;
    }

    return sv_slice_until(sv, i);
}

StringView sv_trim_left(StringView sv) {
    size_t start = 0;

    for (; start < sv.length; start++) {
        if (!is_ascii_whitespace(sv.data[start])) break;
    }

    return sv_slice_from(sv, start);
}

StringView sv_trim_right(StringView sv) {
    size_t length = sv.length;

    for (; length > 0; length--) {
        if (!is_ascii_whitespace(sv.data[length - 1])) break;
    }

    return sv_slice_until(sv, length);
}

StringView sv_trim(StringView sv) {
    return sv_trim_left(sv_trim_right(sv));
}

char sv_lshift(StringView* sv) {
    assert(sv->length > 0 && "Can't lshift empty StringView");
    char c = sv->data[0];
    *sv = sv_slice_from(*sv, 1);
    return c;
}

bool sv_eq(StringView a, StringView b) {
    if (a.length != b.length) return false;
    if (a.data == b.data) return true;

    for (size_t i = 0; i < a.length; i++) {
        if (a.data[i] != b.data[i]) return false;
    }

    return true;
}

bool sv_eq_cstr(StringView sv, const char* cstr) {
    for (size_t i = 0; i < sv.length; i++) {
        if (cstr[i] == '\0' || sv.data[i] != cstr[i]) return false;
    }

    return cstr[sv.length] == '\0';
}

SvToIntResult sv_to_u64(StringView sv, u64* out) {
    if (sv.length == 0) return SV_TO_INT_EMPTY;

    u64 n = 0;

    for (size_t i = 0; i < sv.length; i++) {
        if (!is_ascii_digit(sv.data[i])) return SV_TO_INT_INVALID_DIGIT;

        u64 prev = n;
        n *= 10;
        n += sv.data[i] - '0';

        // Overflow
        if (n < prev) return SV_TO_INT_TOO_LARGE;
    }

    *out = n;
    return SV_TO_INT_OK;
}

SvToIntResult sv_hex_to_u64(StringView sv, u64* out) {
    if (sv.length == 0) return SV_TO_INT_EMPTY;

    u64 n = 0;

    for (size_t i = 0; i < sv.length; i++) {
        if (!is_hex_digit(sv.data[i])) return SV_TO_INT_INVALID_DIGIT;

        u64 prev = n;
        n *= 16;
        n += hex_digit_to_int(sv.data[i]);

        // Overflow
        if (n < prev) return SV_TO_INT_TOO_LARGE;
    }

    *out = n;
    return SV_TO_INT_OK;
}

SvToIntResult sv_oct_to_u64(StringView sv, u64* out) {
    if (sv.length == 0) return SV_TO_INT_EMPTY;

    u64 n = 0;

    for (size_t i = 0; i < sv.length; i++) {
        if (!is_oct_digit(sv.data[i])) return SV_TO_INT_INVALID_DIGIT;

        u64 prev = n;
        n *= 8;
        n += sv.data[i] - '0';

        // Overflow
        if (n < prev) return SV_TO_INT_TOO_LARGE;
    }

    *out = n;
    return SV_TO_INT_OK;
}

SvToIntResult sv_bin_to_u64(StringView sv, u64* out) {
    if (sv.length == 0) return SV_TO_INT_EMPTY;

    u64 n = 0;

    for (size_t i = 0; i < sv.length; i++) {
        if (!is_bin_digit(sv.data[i])) return SV_TO_INT_INVALID_DIGIT;

        u64 prev = n;
        n *= 2;
        n += sv.data[i] - '0';

        // Overflow
        if (n < prev) return SV_TO_INT_TOO_LARGE;
    }

    *out = n;
    return SV_TO_INT_OK;
}

SvToIntResult sv_to_i64(StringView sv, i64* out) {
    bool negative = sv.length > 0 && sv.data[0] == '-';
    if (negative) sv = sv_slice_from(sv, 1);

    u64 unsigned_integer;
    SvToIntResult result = sv_to_u64(sv, &unsigned_integer);

    if (result != SV_TO_INT_OK) return result;
    if (unsigned_integer > (u64) INT64_MAX + 1 || (!negative && unsigned_integer > INT64_MAX)) return SV_TO_INT_TOO_LARGE;

    *out = negative ? -unsigned_integer : unsigned_integer;
    return SV_TO_INT_OK;
}

bool sv_to_f64(StringView sv, f64* out) {
    char buf[sv.length + 1];
    memcpy(buf, sv.data, sv.length);
    buf[sv.length] = '\0';

    char* end_ptr;
    double d = strtod(buf, &end_ptr);

    if (end_ptr != buf + sv.length) return false;

    *out = d;
    return true;
}

bool sv_to_bool(StringView sv, bool* out) {
    if (sv_eq_cstr(sv, "true")) {
        *out = true;
    } else if (sv_eq_cstr(sv, "false")) {
        *out = false;
    } else {
        return false;
    }

    return true;
}
