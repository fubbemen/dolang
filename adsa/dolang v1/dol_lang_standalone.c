/*
DolLang Standalone Interpreter Prototype (C)

This is a very minimal version of a Dolang interpreter that can:
- Handle variable declaration (Do <name> as <type>)
- Handle assignment (@var = value)
- Handle print statements (print ...)
- Evaluate simple integer expressions

This is the first step toward a full Dolang interpreter/compiler.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_VARS 100
#define MAX_LINE 256

typedef struct {
    char name[64];
    int type; // 0=int, 1=text
    int int_value;
    char text_value[128];
} Variable;

Variable vars[MAX_VARS];
int var_count = 0;

int find_var(const char* name) {
    for(int i=0;i<var_count;i++) {
        if(strcmp(vars[i].name,name)==0) return i;
    }
    return -1;
}

void do_declare(char* line) {
    // Format: Do name as integer.
    char name[64];
    char type[32];
    if(sscanf(line, "Do %s as %s.", name, type)!=2) {
        printf("Syntax error in declaration\n");
        return;
    }
    if(var_count>=MAX_VARS){ printf("Too many variables\n"); return; }
    strcpy(vars[var_count].name,name);
    if(strcmp(type,"integer")==0) vars[var_count].type=0, vars[var_count].int_value=0;
    else if(strcmp(type,"text")==0) vars[var_count].type=1, vars[var_count].text_value[0]='\0';
    else { printf("Unknown type\n"); return; }
    var_count++;
}

void do_assign(char* line) {
    // Format: @name = value
    char name[64];
    char value[128];
    if (sscanf(line, "@%127[^ =] = %127[^\n]", name, value) != 2) {

        printf("Syntax error in assignment\n");
        return;
    }
    int idx = find_var(name);
    if(idx<0){ printf("Variable %s not found\n", name); return; }
    if(vars[idx].type==0){ vars[idx].int_value = atoi(value); }
    else strcpy(vars[idx].text_value,value);
}

void do_print(char* line){
    // Format: print @name
    char name[64];
    if(sscanf(line,"print @%s",name)!=1){ printf("Syntax error in print\n"); return; }
    int idx = find_var(name);
    if(idx<0){ printf("Variable %s not found\n", name); return; }
    if(vars[idx].type==0) printf("%d\n", vars[idx].int_value);
    else printf("%s\n", vars[idx].text_value);
}

int main(int argc, char* argv[]){
    if(argc<2){ printf("Usage: %s program.dol\n", argv[0]); return 0; }
    FILE* f = fopen(argv[1],"r");
    if(!f){ printf("Cannot open file\n"); return 1; }
    char line[MAX_LINE];
    while(fgets(line,MAX_LINE,f)){
        if(strncmp(line,"Do",2)==0) do_declare(line);
        else if(strncmp(line,"@",1)==0) do_assign(line);
        else if(strncmp(line,"print",5)==0) do_print(line);
    }
    fclose(f);
    return 0;
}
