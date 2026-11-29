#include <stdio.h>

#include <string.h>

#include "debug.h"
#include "file.h"
#include "string_view.h"
#include "dynamic_array.h"
#include "segment_array.h"
#include "token.h"
#include "node.h"
#include "lexer.h"
#include "parser_.h"
#include "semantic_analyzer.h"
#include "compiler.h"
#include "vm.h"

static void dyna_test(void) {
    struct {
        int* data;
        size_t length;
        size_t capacity;
    } dyna;

    dyna_init(&dyna);

    for (size_t i = 0; i < 32; i++) {
        dyna_append(&dyna, i);
    }

    for (size_t i = 32; i--;) {
        printf("%d\n", dyna.data[i]);
    }
}

static void sega_test(void) {
    SegmentArray(int) sega;
    sega_init(&sega);

    for (size_t i = 0; i < 512; i++) {
        size_t index_of_segment, index_in_segment;
        sega_get_indices(i, &index_of_segment, &index_in_segment);
        printf("%zu %zu %zu\n", i, index_of_segment, index_in_segment);
    }

    printf("\n");

    for (int i = 0; i < 512; i++) {
        sega_append(&sega, i);
        printf("%p\n", (void*) &sega_get(&sega, i));
    }

    printf("\n");

    for (size_t i = 512; i--;) {
        printf("%d\n", sega_get(&sega, i));
        printf("%p\n", (void*) &sega_get(&sega, i));
    }
}

int main(int argc, char** argv) {
    if (argc == 3 && strcmp(argv[1], "test") == 0) {
        if (strcmp(argv[2], "dyna") == 0) {
            dyna_test();
        } else if (strcmp(argv[2], "sega") == 0) {
            sega_test();
        } else {
            fprintf(stderr, "bro respeta\n");
            return -1;
        }

        return 0;
    }

    if (argc != 2) {
        fprintf(stderr, "Usage: jon <file_path>");
        return -1;
    }

    const char* file_path = argv[1];

    size_t length;
    char* src_cstr = file_read(file_path, &length);

    if (src_cstr == NULL) {
        fprintf(stderr, "Could not read file '%s'.", file_path);
        return -1;
    }

#ifdef DEBUG_LOG_FILE
    printf("FILE_START\n%s\nFILE_END\n\n", src_cstr);
#endif // DEBUG_LOG_FILE

    StringView src = sv_new(src_cstr, length);

    Tokens tokens;
    dyna_init(&tokens);

    if (!lex_program(src, &tokens)) return -1;

#ifdef DEBUG_LOG_TOKENS
    printf("LEXER_START\n");

    for (size_t i = 0; i < tokens.length; i++) {
        Token token = tokens.data[i];
        printf("'"SV_FMT"' (%s aka %s)\n", SV_ARG(token.text), tt_repr(token.type), tt_error_message_name(token.type));
    }

    printf("LEXER_END\n\n");
#endif // DEBUG_LOG_TOKENS

    Sega_Node nodes;
    sega_init(&nodes);

    StringBuilder string_literals;
    dyna_init(&string_literals);

    Program program;
    dyna_init(&program);

    bool b = parse_program(tokens, &nodes, &string_literals, src.length, &program);
    dyna_destroy(&tokens);

    if (!b) return -1;

#ifdef DEBUG_LOG_AST_PARSER
    printf("PARSER START\n");
    program_println(program);
    printf("PARSER END\n\n");
#endif // DEBUG_LOG_AST_PARSER

    TypeArena arena;
    type_arena_init(&arena);

    int out = 0;

    if (!analyze_program(&program, &arena)) {
        out = -1;
        goto End;
    }

#ifdef DEBUG_LOG_AST_SEMANTIC_ANALYZER
    printf("SEMANTIC ANALYZER START\n");
    program_println(program);
    printf("SEMANTIC ANALYZER END\n\n");
#endif // DEBUG_LOG_AST_SEMANTIC_ANALYZER

    Chunk chunk;
    chunk_init(&chunk);

    Dyna_Value constant_pool;
    dyna_init(&constant_pool);
    compile_program(program, &constant_pool, &chunk);

#ifdef DEBUG_LOG_BYTECODE
    printf("COMPILER START\n");
    chunk_disassemble(chunk, constant_pool);
    printf("COMPILER END\n\n");
#endif // DEBUG_LOG_BYTECODE

#ifdef DEBUG_LOG_EXECUTION
    printf("EXECUTION START\n");
#endif // DEBUG_LOG_EXECUTION

    execute_chunk(chunk, constant_pool);

#ifdef DEBUG_LOG_EXECUTION
    printf("EXECUTION END\n\n");
#endif // DEBUG_LOG_EXECUTION

    constant_pool_destroy(&constant_pool);
    chunk_destroy(&chunk);

    End:
    type_arena_destroy(&arena);
    dyna_destroy(&program);
    dyna_destroy(&string_literals); // Important: do not destroy string_literals until after execution, since the VM's string literals point to it
    sega_node_destroy(&nodes);
    file_unread(src_cstr);
    return out;
}
