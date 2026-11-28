#pragma once

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

#include "print_utils.h"
#include "hash_table.h"

// IMPORTANT: you shouldn't allocate a Type directly, since some places assume that reference equality and value equality are equivalent for it
// Only allocate through TypeArena

typedef enum {
    TYPE_PRIMITIVE,
    TYPE_MONOSTATE,
    TYPE_STRING,
} TypeType;

typedef struct Type {
    TypeType type;
    hash_t hash;
} Type;

void type_fprint(FILE* file, const Type* type);

hash_t type_hash(Type* type);

bool type_eq(Type* a, Type* b);

PRINT_GEN_ALL(const Type*, type)

typedef enum {
    PRIMITIVE_TYPE_INT,
    PRIMITIVE_TYPE_FLOAT,
    PRIMITIVE_TYPE_BOOL,
    PRIMITIVE_TYPE_CHAR,
} PrimitiveTypeType;

typedef struct {
    Type header;
    PrimitiveTypeType type;
} PrimitiveType;

const char* primitive_type_to_string(PrimitiveTypeType type);

typedef struct {
    char* buf;
    size_t length;
    HashTable_Type hash_table;
} TypeArena;

void type_arena_init(TypeArena* arena);

void type_arena_destroy(TypeArena* arena);

PrimitiveType* primitive_type_new(TypeArena* arena, PrimitiveTypeType primitive_type);
Type* basic_type_new(TypeArena* arena, TypeType type_type);
