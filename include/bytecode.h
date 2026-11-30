#pragma once

#include "enum_utils.h"
#include "typedef_utils.h"
#include "dynamic_array.h"
#include "value.h"

#define OPCODE_LIST() \
    X(OP_ADD) \
    X(OP_SUB) \
    X(OP_MUL) \
    X(OP_DIV) \
    X(OP_MOD) \
\
    X(OP_BIT_AND) \
    X(OP_BIT_XOR) \
    X(OP_BIT_OR) \
    X(OP_BIT_LSHIFT) \
    X(OP_BIT_RSHIFT) \
\
    X(OP_EQ) \
    X(OP_NE) \
    X(OP_LT) \
    X(OP_LE) \
    X(OP_GT) \
    X(OP_GE) \
\
    X(OP_NEGATE) \
    X(OP_BIT_NOT) \
    X(OP_NOT) \
\
    X(OP_CAST_INT) \
    X(OP_CAST_FLOAT) \
    X(OP_CAST_BOOL) \
    X(OP_CAST_CHAR) \
    X(OP_CAST_STRING) \
\
    X(OP_LOAD_INT) \
    X(OP_LOAD_FLOAT) \
    X(OP_LOAD_BOOL) \
    X(OP_LOAD_CHAR) \
    X(OP_LOAD_MONOSTATE) \
    X(OP_LOAD_CONSTANT) \
\
    X(OP_GET_LOCAL) \
    X(OP_SET_LOCAL) \
\
    X(OP_POP) \
    X(OP_DUP) \
    X(OP_END_BLOCK) \
\
    X(OP_JUMP) \
    X(OP_JUMP_IF_TRUE) \
    X(OP_JUMP_IF_FALSE) \
    X(OP_LOOP) /* Backwards jump */ \
\
    X(OP_PRINT) \
    X(OP_PRINTLN) \
\
    /* Make sure the reads are all stored together so that (opcode + OP_READLN_INT - OP_READ_INT) allows an upgrade from read to readln no matter the type */ \
    X(OP_READ_INT) \
    X(OP_READ_FLOAT) \
    X(OP_READ_BOOL) \
    X(OP_READ_CHAR) \
    X(OP_READ_STRING) \
\
    X(OP_READLN_INT) \
    X(OP_READLN_FLOAT) \
    X(OP_READLN_BOOL) \
    X(OP_READLN_CHAR) \
    X(OP_READLN_STRING)

typedef enum {
    #define X ENUM_ENTRY
    OPCODE_LIST()
    #undef X
} Opcode;

const char* opcode_to_string(Opcode opcode);

typedef struct {
    DynamicArray(u8) bytes;
    DynamicArray(size_t) lines;
} Chunk;

void chunk_init(Chunk* self);

void chunk_destroy(Chunk* self);

void chunk_emit(Chunk* self, Opcode opcode, size_t line);

void chunk_emit_args(Chunk* self, Opcode opcode, size_t n, u8 args[n], size_t line);

void chunk_emit_load_int(Chunk* self, i64 i, size_t line);

void chunk_emit_load_float(Chunk* self, f64 d, size_t line);

void chunk_emit_load_bool(Chunk* self, bool b, size_t line);

void chunk_emit_load_char(Chunk* self, char c, size_t line);

void chunk_emit_get_local(Chunk* self, u16 index, size_t line);

void chunk_emit_set_local(Chunk* self, u16 index, size_t line);

size_t chunk_emit_jump(Chunk* self, Opcode opcode, size_t line);

void chunk_patch_jump(Chunk* self, size_t src);

void chunk_emit_loop(Chunk* self, size_t dst, size_t line);

void chunk_disassemble_one(Chunk self, Dyna_Value constant_pool, size_t offset);

void chunk_disassemble(Chunk self, Dyna_Value constant_pool);
