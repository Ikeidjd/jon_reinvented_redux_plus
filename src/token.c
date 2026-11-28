#include "token.h"

#include <assert.h>

static const char* repr[] = {
    #define X ENUM_REPR_ENTRY
    TOKEN_TYPE_LIST()
    #undef X
};

const char* tt_repr(TokenType tt) {
    return repr[tt];
}

const char* tt_error_message_name(TokenType tt) {
    switch (tt) {
        case TT_INT:
            return "int";
        case TT_FLOAT:
            return "float";
        case TT_CHAR:
            return "char";
        case TT_STRING:
            return "string";
        case TT_PLUS:
            return "'+'";
        case TT_MINUS:
            return "'-'";
        case TT_TIMES:
            return "'*'";
        case TT_DIV:
            return "'/'";
        case TT_MOD:
            return "'%'";
        case TT_AND:
            return "'&'";
        case TT_XOR:
            return "'^'";
        case TT_OR:
            return "'|'";
        case TT_LTLT:
            return "'<<'";
        case TT_GTGT:
            return "'>>'";
        case TT_TILDE:
            return "'~'";
        case TT_ANDAND:
            return "'&&'";
        case TT_OROR:
            return "'||'";
        case TT_BANG:
            return "'!'";
        case TT_EQEQ:
            return "'=='";
        case TT_BANG_EQ:
            return "'!='";
        case TT_LT:
            return "'<'";
        case TT_LTEQ:
            return "'<='";
        case TT_GT:
            return "'>'";
        case TT_GTEQ:
            return "'>='";
        case TT_EQ:
            return "'='";
        case TT_LPAREN:
            return "'('";
        case TT_RPAREN:
            return "')'";
        case TT_LBRACE:
            return "'{'";
        case TT_RBRACE:
            return "'}'";
        case TT_COLON:
            return "':'";
        case TT_SEMI:
            return "';'";
        case TT_ID:
            return "identifier";
        case TT_KW_LET:
            return "keyword 'let'";
        case TT_KW_MUT:
            return "keyword 'mut'";
        case TT_KW_IF:
            return "keyword 'if'";
        case TT_KW_ELSE:
            return "keyword 'else'";
        case TT_KW_WHILE:
            return "keyword 'while'";
        case TT_KW_PRINT:
            return "keyword 'print'";
        case TT_KW_PRINTLN:
            return "keyword 'println'";
        case TT_KW_READ:
            return "keyword 'read'";
        case TT_KW_READLN:
            return "keyword 'readln'";
        case TT_KW_AS:
            return "keyword 'as'";
        case TT_KW_INT:
            return "keyword 'int'";
        case TT_KW_FLOAT:
            return "keyword 'float'";
        case TT_KW_BOOL:
            return "keyword 'bool'";
        case TT_KW_TRUE:
            return "keyword 'true'";
        case TT_KW_FALSE:
            return "keyword 'false'";
        case TT_KW_CHAR:
            return "keyword 'char'";
        case TT_KW_MONOSTATE:
            return "keyword 'monostate'";
        case TT_KW_STRING:
            return "keyword 'string'";
        case TT_EOF:
            return "end of file";
    }

    assert(false && "Unreachable");
}

bool tt_is_keyword(TokenType tt) {
    switch (tt) {
        case TT_INT:
        case TT_FLOAT:
        case TT_CHAR:
        case TT_STRING:
        case TT_PLUS:
        case TT_MINUS:
        case TT_TIMES:
        case TT_DIV:
        case TT_MOD:
        case TT_AND:
        case TT_XOR:
        case TT_OR:
        case TT_LTLT:
        case TT_GTGT:
        case TT_TILDE:
        case TT_ANDAND:
        case TT_OROR:
        case TT_BANG:
        case TT_EQEQ:
        case TT_BANG_EQ:
        case TT_LT:
        case TT_LTEQ:
        case TT_GT:
        case TT_GTEQ:
        case TT_EQ:
        case TT_LPAREN:
        case TT_RPAREN:
        case TT_LBRACE:
        case TT_RBRACE:
        case TT_COLON:
        case TT_SEMI:
        case TT_ID:
        case TT_EOF:
            return false;
        case TT_KW_LET:
        case TT_KW_MUT:
        case TT_KW_IF:
        case TT_KW_ELSE:
        case TT_KW_WHILE:
        case TT_KW_PRINT:
        case TT_KW_PRINTLN:
        case TT_KW_READ:
        case TT_KW_READLN:
        case TT_KW_AS:
        case TT_KW_INT:
        case TT_KW_FLOAT:
        case TT_KW_BOOL:
        case TT_KW_TRUE:
        case TT_KW_FALSE:
        case TT_KW_CHAR:
        case TT_KW_MONOSTATE:
        case TT_KW_STRING:
            return true;
    }

    assert(false && "Unreachable");
}

void token_show_in_line(FILE* file, Token token) {
    fprintf(file, SV_FMT"\n", SV_ARG(token.line_text));

    for (size_t i = 0; i < token.start_col; i++) {
        fputc(' ', file);
    }

    for (size_t i = token.start_col; i < token.end_col; i++) {
        fputc('^', file);
    }

    fputc('\n', file);
}
