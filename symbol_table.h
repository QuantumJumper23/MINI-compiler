typedef struct {
char Name[50];
char Type[20];
char Value[50];
int scope;
}Symbol;

void init_symbol();//to initiaize the symbol table
void insert(char *Name,char *Type,char *value);//to insert into table
int lookup(char *Name);//to look into table
void update(char *Name,char *value);//to do update in the table
void print_table();