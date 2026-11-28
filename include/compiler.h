#pragma once

#include "node.h"
#include "bytecode.h"
#include "value.h"

void compile_program(Program program, Dyna_Value* constant_pool, Chunk* chunk);
