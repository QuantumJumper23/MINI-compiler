#include "symbol_table.h"
#include<string.h>
#include<stdio.h>
Symbol table[100];
int table_size=0;
void init_symbol()
{
    table_size=0;
}
void insert(char *Name,char *Type,char *value)
{
    strcpy(table[table_size].Name,Name);
    strcpy(table[table_size].Type,Type);
    strcpy(table[table_size].Value,value);
   table_size++;


}
int lookup(char *Name)
{
    for(int i=0;i<table_size;i++)
    {
        if(strcmp(table[i].Name,Name)==0)
        {
            return i;
        }
    }
    return -1;
    
}
void update(char *Name,char *value)
{
    for(int i=0;i<table_size;i++)
    {
        if(strcmp(table[i].Name,Name)==0)
        {
            strcpy(table[i].Value,value);
        }
    }

}
void print_table()
{   printf("NAME , TYPE, VALUE\n");
    for(int i=0;i<table_size;i++)
    {

        printf("%s %s %s\n",table[i].Name,table[i].Type,table[i].Value);
    }
}