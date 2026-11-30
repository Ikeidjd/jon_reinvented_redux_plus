#pragma once

#include "typedef_utils.h"
#include "string_view.h"
#include "string_builder.h"

void read_until(StringBuilder* sb, bool (*predicate)(char c));
void read_while(StringBuilder* sb, bool (*predicate)(char c));

void read_skip_whitespace(void);
void readln(StringBuilder* sb);

SvToIntResult read_i64(i64* out);
bool read_f64(f64* out);
char read_char(void);
bool read_bool(bool* out);
void read_string(StringBuilder* sb);

SvToIntResult readln_i64(i64* out);
bool readln_f64(f64* out);
bool readln_char(char* out);
bool readln_bool(bool* out);
