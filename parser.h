#include"token.h"
#include"lexer.h"
void match(Token_Type want);//This if for token matching
void parse_expression();//for parsing expressionr x+5*y ->x then + then 5 etc
void parse_factor();
void parse_term();
void parse_expression();
void parse_assignment();
void parse_if();
void parse_statement();
void parse_program();
void parse_statement();
void parse_function_def();
void parse_argument_of_func_def();
void parse_func_call();
void parse_argument();
void parse_return();
void parse_while();
void parse_forLoop();
Token peek(Lexer *lex);
Token peek2(Lexer *lex);