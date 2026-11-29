#pragma once

#include <stdio.h>

#include "typedef_utils.h"
#include "print_utils.h"
#include "dynamic_array.h"

typedef struct VM VM;

typedef enum {
    OBJECT_STRING,
} ObjectType;

typedef struct Object {
    ObjectType type;
    struct Object* next; // Linked list
    bool marked; // True if it should not be garbage collected
} Object;

typedef struct {
    Object header;
    char* data;
    size_t length;
} StringObject;

typedef enum {
    VALUE_INT,
    VALUE_FLOAT,
    VALUE_BOOL,
    VALUE_CHAR,
    VALUE_MONOSTATE,
    VALUE_OBJECT,
} ValueType;

typedef struct {
    union {
        i64 integer;
        f64 floating;
        bool boolean;
        char character;
        Object* object;
    } as;
    ValueType type;
} Value;

Value value_add(VM* vm, Value a, Value b);
Object* object_add(VM* vm, Object* a, Object* b);
Value value_sub(Value a, Value b);
Value value_mul(Value a, Value b);
Value value_div(Value a, Value b);
Value value_mod(Value a, Value b);

Value value_bit_and(Value a, Value b);
Value value_bit_xor(Value a, Value b);
Value value_bit_or(Value a, Value b);
Value value_bit_lshift(Value a, Value b);
Value value_bit_rshift(Value a, Value b);

bool value_eq(Value a, Value b);
bool value_ne(Value a, Value b);
bool value_lt(Value a, Value b);
bool value_le(Value a, Value b);
bool value_gt(Value a, Value b);
bool value_ge(Value a, Value b);

Value value_negate(Value value);
Value value_bit_not(Value value);
Value value_not(Value value);

Value value_cast_int(Value value);
Value value_cast_float(Value value);
Value value_cast_bool(Value value);
Value value_cast_char(Value value);
Value value_cast_string(VM* vm, Value value);

void value_mark_and_trace(Value value);
size_t object_free(Object* object); // Returns the size in bytes of the object + extra allocations (such as the length of a string)

void value_fprint(FILE* file, Value value);
PRINT_GEN_ALL(Value, value)

void value_repr_fprint(FILE* file, Value value);
PRINT_GEN_ALL(Value, value_repr)

void object_fprint(FILE* file, const Object* object);
PRINT_GEN_ALL(const Object*, object)

void object_repr_fprint(FILE* file, const Object* object);
PRINT_GEN_ALL(const Object*, object_repr)

typedef DynamicArray(Value) Dyna_Value;

void constant_pool_destroy(Dyna_Value* constant_pool);
