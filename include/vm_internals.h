#pragma once

#include "bytecode.h"
#include "value.h"
#include "vm.h"

static void vm_init(VM* self, Dyna_Value constant_pool);

static void vm_execute_chunk(VM* self, Chunk chunk);

static void vm_panic(VM* self, size_t line, const char* fmt, ...);

static void vm_push(VM* self, Value value);

static Value vm_pop(VM* self);

static void vm_popn(VM* self, u16 n);

static void vm_dup(VM* self);

static Value vm_top(VM* self);

static void vm_print_stack(VM* self);
