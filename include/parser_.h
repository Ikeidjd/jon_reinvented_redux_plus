#pragma once

#include "string_builder.h"
#include "token.h"
#include "node.h"

bool parse_program(Tokens tokens, Sega_Node* node_buffer, StringBuilder* string_literals, size_t src_code_length, Program* program);
