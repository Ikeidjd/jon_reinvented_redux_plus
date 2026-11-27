#pragma once

#include "typedef_utils.h"
#include "string_view.h"
#include "dynamic_array.h"

typedef DynamicArray(char) Dyna_Char;

void read_until(Dyna_Char* chars, bool (*predicate)(char c));
void read_while(Dyna_Char* chars, bool (*predicate)(char c));

void read_skip_whitespace(void);
void readln(Dyna_Char* chars);

SvToIntResult read_i64(i64* out);
bool read_f64(f64* out);
char read_char(void);
bool read_bool(bool* out);

SvToIntResult readln_i64(i64* out);
bool readln_f64(f64* out);
bool readln_char(char* out);
bool readln_bool(bool* out);
