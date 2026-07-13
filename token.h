#ifndef TOKEN_H
#define TOKEN_H
typedef enum{
    TOKEN_INT,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_PLUS,
    TOKEN_STRING,
    TOKEN_RETURN,
    TOKEN_COMMA,
    TOKEN_MINUS,
    TOKEN_MUL,
    TOKEN_DIV,
    TOKEN_ASSIGN,
    TOKEN_SEMICOLON,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
    TOKEN_LBRACE,
    TOKEN_RBRACE,
    TOKEN_EOF,
    TOKEN_IF,
    TOKEN_FLOAT,
    TOKEN_CHAR,
    TOKEN_WHILE,
    TOKEN_FOR,
    TOKEN_ELSE,
    TOKEN_EQ,
    TOKEN_VOID,
    TOKEN_NEQ,
    TOKEN_GT,//>
    TOKEN_LT,//<
    TOKEN_GTE,//>=
    TOKEN_LTE//<=
    


}Token_Type;
typedef struct{
    Token_Type type;
    char *value;
}Token;
#endif