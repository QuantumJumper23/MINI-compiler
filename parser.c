#include "parser.h"
#include "token.h"
#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"
#include <string.h>
#include "symbol_table.h"
Token curr_token;
Lexer lexer;
Token_Type type;
int is_declaration = 0;
void match(Token_Type want)
{
    if (curr_token.type == want)
    {
        curr_token = get_next_token(&lexer);
    }
    else
    {
        printf("ERROR TOKEN TYPE NOT MATCHED\n");
        exit(1);
    }
}
Token peek(Lexer *lex)
{
    int saved_pos = lex->pos;
    char saved_char = lex->current_char;
    Token next = get_next_token(lex);
    lex->pos = saved_pos;
    lex->current_char = saved_char;
    return next;
}
Token peek2(Lexer *lex)
{
    int saved_pos=lex->pos;
    char saved_char=lex->current_char;
    get_next_token(lex);
    Token next=get_next_token(lex);
    lex->pos=saved_pos;
    lex->current_char=saved_char;
    return next;
}
void parse_factor()//Handle smallest value like number 
{
    if (curr_token.type == TOKEN_NUMBER)
    {
        printf("factor: number=%s\n", curr_token.value);
        match(TOKEN_NUMBER);
    }
    else if (curr_token.type == TOKEN_IDENTIFIER)
    {
        if (lookup(curr_token.value) == -1)
        {
            printf("ERROR: %s undeclared\n", curr_token.value);
            exit(1);
        }
        printf("factor:identifier=%s\n", curr_token.value);
        match(TOKEN_IDENTIFIER);
    }
    else if (curr_token.type == TOKEN_LPAREN)
    {
        match(TOKEN_LPAREN);
        parse_expression();
        match(TOKEN_RPAREN);
    }
    else
    {
        printf("error: unexpected token %s\n", curr_token.value);
        exit(1);
    }
}
void parse_term()//Handle multiplication/division between factors
{
    parse_factor();

    while (curr_token.type == TOKEN_MUL || curr_token.type == TOKEN_DIV)
    {
        if (curr_token.type == TOKEN_MUL)
        {
            printf("operator: *\n");
            match(TOKEN_MUL);
        }
        else
        {
            printf("operator: /\n");
            match(TOKEN_DIV);
        }
        parse_factor();
    }
}
void parse_expression()//Handles addition/subtraction between terms
{
    parse_term();

    while (curr_token.type == TOKEN_PLUS || curr_token.type == TOKEN_MINUS)
    {
        if (curr_token.type == TOKEN_PLUS)
        {
            printf("operator: +\n");
            match(TOKEN_PLUS);
        }
        else
        {
            printf("operator: -\n");
            match(TOKEN_MINUS);
        }
        parse_term();
    }
    switch (curr_token.type)
    {
    case TOKEN_EQ:
    case TOKEN_NEQ:
    case TOKEN_GT:
    case TOKEN_LT:
    case TOKEN_GTE:
    case TOKEN_LTE:
        match(curr_token.type);
        parse_expression();
        break;
    }
}
void parse_assignment()
{
    printf("variable=%s\n", curr_token.value);
    if (is_declaration == 0)
    {
        if (lookup(curr_token.value) == -1)
        {
            printf("ERROR %s undeclared\n", curr_token.value);
            exit(1);
        }
    }
    is_declaration = 0;
    match(TOKEN_IDENTIFIER);
    if(curr_token.type!=TOKEN_SEMICOLON)
    {
    match(TOKEN_ASSIGN);
    parse_expression();
    
    }
    match(TOKEN_SEMICOLON);
}
void parse_if()
{
    printf("if statement\n");
    match(TOKEN_IF);
    match(TOKEN_LPAREN);
    parse_expression();
    match(TOKEN_RPAREN);
    match(TOKEN_LBRACE);
    while (curr_token.type != TOKEN_RBRACE && curr_token.type != TOKEN_EOF)
    {
        parse_statement();
    }
    match(TOKEN_RBRACE);
    if (curr_token.type == TOKEN_ELSE)
    {
        match(TOKEN_ELSE);
        match(TOKEN_LBRACE);
        while (curr_token.type != TOKEN_RBRACE && curr_token.type != TOKEN_EOF)
        {
            parse_statement();
        }
        match(TOKEN_RBRACE);
    }
}
void parse_forLoop()
{
    match(TOKEN_FOR);
    match(TOKEN_LPAREN);
    parse_statement();       
    parse_expression();       
    match(TOKEN_SEMICOLON);   
    
    
    match(TOKEN_IDENTIFIER); 
    match(TOKEN_ASSIGN);    
    parse_expression();       
    
    
    match(TOKEN_RPAREN);      
    match(TOKEN_LBRACE);
    while(curr_token.type != TOKEN_RBRACE)
    {
        if(curr_token.type == TOKEN_EOF)
        {
            printf("ERROR:PUT STATEMENT IN BRACES\n");
            exit(1);
        }
        parse_statement();
    }
    match(TOKEN_RBRACE);
}
void parse_while()
{
    printf("while statement\n");
    match(TOKEN_WHILE);
    match(TOKEN_LPAREN);
    parse_expression();
    match(TOKEN_RPAREN);
    match(TOKEN_LBRACE);
    while (curr_token.type != TOKEN_RBRACE && curr_token.type != TOKEN_EOF)
    {
        parse_statement();
    }
    match(TOKEN_RBRACE);
}
void parse_return()
{
    match(TOKEN_RETURN);
    if (curr_token.type == TOKEN_SEMICOLON)
        match(TOKEN_SEMICOLON);
    else
    {
        parse_expression();
        match(TOKEN_SEMICOLON);
    }
}
void parse_argument()
{
    if (curr_token.type == TOKEN_RPAREN)
        return;
    else
    {
        parse_expression();
        while (curr_token.type == TOKEN_COMMA)
        {
            match(TOKEN_COMMA);
            parse_expression();
        }
    }
}
void parse_func_call()
{
    match(TOKEN_IDENTIFIER);
    match(TOKEN_LPAREN);
    parse_argument();
    match(TOKEN_RPAREN);
    match(TOKEN_SEMICOLON);
}
void parse_argument_of_func_def()
{
    if (curr_token.type == TOKEN_RPAREN)
        return;
    
    char type_name[20];
    switch (curr_token.type)
    {
    case TOKEN_INT:
    case TOKEN_CHAR:
    case TOKEN_FLOAT:
        strcpy(type_name, curr_token.value);   
        match(curr_token.type);
        break;
    default:
        printf("ERROR:invalid parameter type\n");
        exit(1);
    }
    
    char param_name[50];
    strcpy(param_name, curr_token.value);       
    match(TOKEN_IDENTIFIER);
    insert(param_name, type_name, "");          
    
    while (curr_token.type == TOKEN_COMMA)
    {
        match(TOKEN_COMMA);
        switch (curr_token.type)
        {
        case TOKEN_INT:
        case TOKEN_CHAR:
        case TOKEN_FLOAT:
            strcpy(type_name, curr_token.value);
            match(curr_token.type);
            break;
        default:
            printf("ERROR:invalid parameter type\n");
            exit(1);
        }
        strcpy(param_name, curr_token.value);
        match(TOKEN_IDENTIFIER);
        insert(param_name, type_name, "");      
    }
}
void parse_function_def()
{
    switch (curr_token.type)
    {
    case TOKEN_INT:
    case TOKEN_CHAR:
    case TOKEN_FLOAT:
    case TOKEN_VOID:
        match(curr_token.type);
        break;
    default:
        printf("ERROR: INVALID RETURN TYPE\n");
        exit(1);
    }
    match(TOKEN_IDENTIFIER);
    match(TOKEN_LPAREN);
    parse_argument_of_func_def();
    match(TOKEN_RPAREN);
    match(TOKEN_LBRACE);
    while(curr_token.type!=TOKEN_RBRACE)
    {
        if(curr_token.type==TOKEN_EOF)
        {
            printf("ERROR : missing closing }\n");
            exit(1);
        }
         parse_statement();
    }
   
    match(TOKEN_RBRACE);
}
void parse_statement()
{
    if (curr_token.type == TOKEN_IDENTIFIER)
    {
        Token next;
        next = peek(&lexer);
        if (next.type == TOKEN_LPAREN)
        {
            parse_func_call();
        }
        else
        {
            parse_assignment();
        }
    }
    else if (curr_token.type == TOKEN_IF)
    {
        parse_if();
    }
  
    else if (curr_token.type == TOKEN_FOR)
    {
        parse_forLoop();
    }
   
   
    
    else if (curr_token.type == TOKEN_RBRACE || curr_token.type == TOKEN_EOF)
    {
        return;
    }
    else if (curr_token.type == TOKEN_WHILE)
    {
        parse_while();
    }
    else if (curr_token.type == TOKEN_RETURN)
    {
        parse_return();
    }
    else if(curr_token.type==TOKEN_VOID)
    {
        parse_function_def();
    }
    else if(curr_token.type==TOKEN_INT|| curr_token.type==TOKEN_CHAR||curr_token.type==TOKEN_FLOAT)
    {
        Token second=peek2(&lexer);
        if(second.type==TOKEN_LPAREN)
        {
            parse_function_def();
        }
        else
        {
            char type_name[20];
            strcpy(type_name,curr_token.value);
            match(curr_token.type);
            char name[20];
            strcpy(name,curr_token.value);
            is_declaration=1;
            parse_assignment();
            insert(name,type_name,"");
        }
    }
    
    else
    {
        printf("error : %s is not valid\n", curr_token.value);
        exit(1);
    }
}

void parse_program()
{
    printf("this is the start\n");
    curr_token = get_next_token(&lexer);
    while (curr_token.type != TOKEN_EOF)
    {
        parse_statement();
    }
    print_table();
    printf("program done\n");
}