#include "lexer.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// 1. Initialize Lexer
Lexer init_lexer(char *text)
{
    Lexer lex;
    lex.text = text;
    lex.pos = 0;
    lex.current_char = text[0];
    return lex;
}

// 2. Advance the pointer
void advance(Lexer *lexer)
{
    lexer->pos++;
    if (lexer->text[lexer->pos] != '\0')
    {
        lexer->current_char = lexer->text[lexer->pos];
    }
    else
    {
        lexer->current_char = '\0';
    }
}

// 3. Skip Whitespace
void skip_whitespace(Lexer *lexer)
{
    while (isspace(lexer->current_char))
    {
        advance(lexer);
    }
}

// 4. Read Identifiers (Variables/Keywords)
char *read_identifier(Lexer *lexer)
{
    char *identifier = malloc(sizeof(char) * 100);
    int i = 0;
    while (isalnum(lexer->current_char) || lexer->current_char == '_')
    {
        identifier[i++] = lexer->current_char;
        advance(lexer);
    }
    identifier[i] = '\0';
    return identifier;
}

// 5. Read Numbers
char *read_number(Lexer *lexer)
{
    char *number = malloc(sizeof(char) * 100);
    int i = 0;
    while (isdigit(lexer->current_char))
    {
        number[i++] = lexer->current_char;
        advance(lexer);
    }
    number[i] = '\0';
    return number;
}
// 6. Helper function for case condtion
Token handle_equal(Lexer *lexer)
{
    Token tok;
    advance(lexer);
    if (lexer->current_char == '=')
    {
        advance(lexer);
        tok.type = TOKEN_EQ;
        tok.value = "==";
        return tok;
    }
    tok.type = TOKEN_ASSIGN;
    tok.value = "=";
    return tok;
}
Token handle_not_equal(Lexer *lexer)
{
    Token tok;
    advance(lexer);
    if (lexer->current_char == '=')
    {
        advance(lexer);
        tok.type = TOKEN_NEQ;
        tok.value = "!=";
        return tok;
    }
    printf("ERROR: '=' NOT DECLARED AFTER !");
    exit(1);
}
Token greater_than_equal(Lexer *lexer)
{
    Token tok;
    advance(lexer);
    if (lexer->current_char == '=')
    {
        advance(lexer);
        tok.type = TOKEN_GTE;
        tok.value = ">=";
        return tok;
    }
    tok.type = TOKEN_GT;
    tok.value = ">";
    return tok;
}
Token smaller_than_equal(Lexer *lexer)
{
    Token tok;
    advance(lexer);
    if (lexer->current_char == '=')
    {
        advance(lexer);
        tok.type = TOKEN_LTE;
        tok.value = "<=";
        return tok;
    }
    tok.type = TOKEN_LT;
    tok.value = "<";
    return tok;
}
// 7. Main Tokenizer Logic
Token get_next_token(Lexer *lexer)
{
    Token tok;
    while (lexer->current_char != '\0')
    {
        if (isspace(lexer->current_char))
        {
            skip_whitespace(lexer);
            continue;
        }

        // Skip Preprocessor (#)
        if (lexer->current_char == '#')
        {
            while (lexer->current_char != '\n' && lexer->current_char != '\0')
                advance(lexer);
            continue;
        }

        // Skip Comments (//)
        if (lexer->current_char == '/' && lexer->text[lexer->pos + 1] == '/')
        {
            while (lexer->current_char != '\n' && lexer->current_char != '\0')
                advance(lexer);
            continue;
        }

        // Handle Identifiers and Keywords
        if (isalpha(lexer->current_char) || lexer->current_char == '_')
        {
            tok.value = read_identifier(lexer);
            if (strcmp(tok.value, "int") == 0)
                tok.type = TOKEN_INT;
            else if (strcmp(tok.value, "return") == 0)
                tok.type = TOKEN_RETURN;
            else if (strcmp(tok.value, "if") == 0)
                tok.type = TOKEN_IF;
            else if (strcmp(tok.value, "float") == 0)
                tok.type = TOKEN_FLOAT;
            else if (strcmp(tok.value, "char") == 0)
                tok.type = TOKEN_CHAR;
            else if (strcmp(tok.value, "while") == 0)
                tok.type = TOKEN_WHILE;
            else if (strcmp(tok.value, "for") == 0)
                tok.type = TOKEN_FOR;
            else if (strcmp(tok.value, "else") == 0)
                tok.type = TOKEN_ELSE;
            else if(strcmp(tok.value,"void")==0)
                tok.type=TOKEN_VOID;
            else
                tok.type = TOKEN_IDENTIFIER;
            return tok;
        }

        // Handle Numbers
        if (isdigit(lexer->current_char))
        {
            tok.value = read_number(lexer);
            tok.type = TOKEN_NUMBER;
            return tok;
        }

        // Handle Strings
        if (lexer->current_char == '"')
        {
            advance(lexer);
            int start = lexer->pos;
            while (lexer->current_char != '"' && lexer->current_char != '\0')
                advance(lexer);
            int len = lexer->pos - start;
            tok.value = malloc(len + 1);
            strncpy(tok.value, &lexer->text[start], len);
            tok.value[len] = '\0';
            tok.type = TOKEN_STRING;
            advance(lexer);
            return tok;
        }

        // Handle Symbols
        switch (lexer->current_char)
        {
        case '+':
            advance(lexer);
            tok.type = TOKEN_PLUS;
            tok.value = "+";
            return tok;
        case '-':
            advance(lexer);
            tok.type = TOKEN_MINUS;
            tok.value = "-";
            return tok;
        case '=':
            
           return handle_equal(lexer);
        case '!':
            
            return handle_not_equal(lexer);
        case '>':
            
          return  greater_than_equal(lexer);
        case '<':
            
           return smaller_than_equal(lexer);
        case ';':
            advance(lexer);
            tok.type = TOKEN_SEMICOLON;
            tok.value = ";";
            return tok;
        case '(':
            advance(lexer);
            tok.type = TOKEN_LPAREN;
            tok.value = "(";
            return tok;
        case ')':
            advance(lexer);
            tok.type = TOKEN_RPAREN;
            tok.value = ")";
            return tok;
        case '{':
            advance(lexer);
            tok.type = TOKEN_LBRACE;
            tok.value = "{";
            return tok;
        case '}':
            advance(lexer);
            tok.type = TOKEN_RBRACE;
            tok.value = "}";
            return tok;
        case ',':
            advance(lexer);
            tok.type = TOKEN_COMMA;
            tok.value = ",";
            return tok;
        default:
            printf("Unexpected character: %c\n", lexer->current_char);
            exit(1);
        }
    }

    tok.type = TOKEN_EOF;
    tok.value = NULL;
    return tok;
}