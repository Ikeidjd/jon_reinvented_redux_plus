#pragma once

#include "bytecode.h"
#include "gc.h"

#define STACK_CAPACITY 65536

typedef struct VM {
    Dyna_Value constant_pool;
    GC gc;
    Value stack[STACK_CAPACITY];
    u16 sp;
} VM;

void execute_chunk(Chunk chunk, Dyna_Value constant_pool);
