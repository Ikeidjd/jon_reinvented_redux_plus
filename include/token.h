#pragma once

#include <stdio.h>

#include "enum_utils.h"
#include "string_view.h"
#include "dynamic_array.h"

#define TOKEN_TYPE_LIST() \
    X(TT_INT) \
    X(TT_FLOAT) \
    X(TT_CHAR) \
    X(TT_STRING) \
\
    X(TT_PLUS) \
    X(TT_MINUS) \
    X(TT_TIMES) \
    X(TT_DIV) \
    X(TT_MOD) \
\
    X(TT_AND) \
    X(TT_XOR) \
    X(TT_OR) \
    X(TT_LTLT) \
    X(TT_GTGT) \
    X(TT_TILDE) \
\
    X(TT_ANDAND) \
    X(TT_OROR) \
    X(TT_BANG) \
\
    X(TT_EQEQ) \
    X(TT_BANG_EQ) \
    X(TT_LT) \
    X(TT_LTEQ) \
    X(TT_GT) \
    X(TT_GTEQ) \
\
    X(TT_EQ) \
\
    X(TT_LPAREN) \
    X(TT_RPAREN) \
\
    X(TT_LBRACE) \
    X(TT_RBRACE) \
\
    X(TT_COLON) \
    X(TT_SEMI) \
\
    X(TT_ID) \
\
    X(TT_KW_LET) \
    X(TT_KW_MUT) \
\
    X(TT_KW_IF) \
    X(TT_KW_ELSE) \
\
    X(TT_KW_WHILE) \
\
    X(TT_KW_PRINT) \
    X(TT_KW_PRINTLN) \
\
    X(TT_KW_READ) \
    X(TT_KW_READLN) \
\
    X(TT_KW_AS) \
\
    X(TT_KW_INT) \
    X(TT_KW_FLOAT) \
    X(TT_KW_BOOL) \
    X(TT_KW_TRUE) \
    X(TT_KW_FALSE) \
    X(TT_KW_CHAR) \
    X(TT_KW_MONOSTATE) \
    X(TT_KW_STRING) \
\
    X(TT_EOF)

typedef enum {
    #define X ENUM_ENTRY
    TOKEN_TYPE_LIST()
    #undef X
} TokenType;

const char* tt_repr(TokenType tt);

const char* tt_error_message_name(TokenType tt);

bool tt_is_keyword(TokenType tt);

typedef struct {
    TokenType type;
    StringView text;
    StringView line_text;
    size_t line_number;
    size_t start_col;
    size_t end_col;
} Token;

void token_show_in_line(FILE* file, Token token);

typedef DynamicArray(Token) Tokens;
