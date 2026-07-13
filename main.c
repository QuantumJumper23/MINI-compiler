#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"
#include "parser.h"
#include "symbol_table.h"
#include "token.h"

extern Token curr_token;
extern Lexer lexer;

const char *token_to_string(Token_Type type)
{
    switch(type)
    {
    case TOKEN_INT: return "TOKEN_INT";
    case TOKEN_IDENTIFIER: return "TOKEN_IDENTIFIER";
    case TOKEN_NUMBER: return "TOKEN_NUMBER";
    case TOKEN_PLUS: return "TOKEN_PLUS";
    case TOKEN_STRING: return "TOKEN_STRING";
    case TOKEN_RETURN: return "TOKEN_RETURN";
    case TOKEN_COMMA: return "TOKEN_COMMA";
    case TOKEN_MINUS: return "TOKEN_MINUS";
    case TOKEN_MUL: return "TOKEN_MUL";
    case TOKEN_DIV: return "TOKEN_DIV";
    case TOKEN_ASSIGN: return "TOKEN_ASSIGN";
    case TOKEN_SEMICOLON: return "TOKEN_SEMICOLON";
    case TOKEN_LPAREN: return "TOKEN_LPAREN";
    case TOKEN_RPAREN: return "TOKEN_RPAREN";
    case TOKEN_LBRACE: return "TOKEN_LBRACE";
    case TOKEN_RBRACE: return "TOKEN_RBRACE";
    case TOKEN_EOF: return "TOKEN_EOF";
    case TOKEN_IF: return "TOKEN_IF";
    case TOKEN_FLOAT: return "TOKEN_FLOAT";
    case TOKEN_CHAR: return "TOKEN_CHAR";
    case TOKEN_WHILE: return "TOKEN_WHILE";
    case TOKEN_FOR: return "TOKEN_FOR";
    case TOKEN_ELSE: return "TOKEN_ELSE";
    case TOKEN_EQ: return "TOKEN_EQ";
    case TOKEN_VOID: return "TOKEN_VOID";
    case TOKEN_NEQ: return "TOKEN_NEQ";
    case TOKEN_GT: return "TOKEN_GT";
    case TOKEN_LT: return "TOKEN_LT";
    case TOKEN_GTE: return "TOKEN_GTE";
    case TOKEN_LTE: return "TOKEN_LTE";
    default: return "UNKNOWN";
    }
}

char *read_file(char *filename, long *size_out)
{
    FILE *fp = fopen(filename, "r");
    if (!fp)
    {
        printf("Cannot open file\n");
        exit(1);
    }
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    rewind(fp);
    char *source = malloc(size + 1);
    fread(source, 1, size, fp);
    source[size] = '\0';
    fclose(fp);
    *size_out = size;
    return source;
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("Usage: ./compiler input.c\n");
        return 1;
    }

    long size;
    char *source = read_file(argv[1], &size);

    // ===== PHASE 1: LEXICAL ANALYSIS =====
    printf("===== TOKENS =====\n");
    Lexer temp_lexer = init_lexer(source);
    Token tok;
    do
    {
        tok = get_next_token(&temp_lexer);
        printf("%-20s %s\n", token_to_string(tok.type), tok.value ? tok.value : "");
    } while (tok.type != TOKEN_EOF);

    // ===== PHASE 2 & 3: PARSING + SEMANTIC =====
    printf("\n===== PARSING + SEMANTIC =====\n");
    lexer = init_lexer(source);
    init_symbol();                 
    parse_program();                

    free(source);
    return 0;
}