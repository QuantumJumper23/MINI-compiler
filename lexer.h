#ifndef LEXER_H
#define LEXER_H
#include "token.h"
typedef struct{
    char *text;
    int pos;
    char current_char;
}Lexer;
Lexer init_lexer(char *text);//function prototype for initialising lexer
void advance(Lexer *lexer);//function prototype to advance the pointer
void skip_whitespace(Lexer *lexer);//function to skio whitespace
char* read_identifier(Lexer *lexer);//function to read identifers->int,char etc
char* read_number(Lexer *lexer);//function to get the number
Token get_next_token(Lexer *lexer);
#endif