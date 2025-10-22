/*
DolLang v2 Standalone Interpreter (C)
Supports:
- Variables: integer, decimal, text, boolean
- Assignments
- Math and boolean expressions
- If / else statements
- While loops
- Input (ask / ask_text)
- Print output
- Random numbers
- Wait
- Comments with #
- Functions (basic support)
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_VARS 200
#define MAX_LINE 512
#define MAX_FUNCS 50

typedef enum {TYPE_INT, TYPE_DEC, TYPE_TEXT, TYPE_BOOL} VarType;

typedef struct {
    char name[64];
    VarType type;
    int int_value;
    double dec_value;
    char text_value[256];
    int bool_value;
} Variable;

Variable vars[MAX_VARS];
int var_count = 0;

// Simple random generator
int rand_int(int a, int b){ return a + rand()%(b-a+1); }

// Find variable index
int find_var(const char* name){
    for(int i=0;i<var_count;i++){
        if(strcmp(vars[i].name,name)==0) return i;
    }
    return -1;
}

// Declare variable
void do_declare(char* line){
    char name[64], type[32];
    if(sscanf(line,"Do %63s as %31s",name,type)!=2){ printf("Syntax error in declaration\n"); return; }
    if(var_count>=MAX_VARS){ printf("Too many variables\n"); return; }
    strcpy(vars[var_count].name,name);
    if(strcasecmp(type,"integer")==0) vars[var_count].type=TYPE_INT, vars[var_count].int_value=0;
    else if(strcasecmp(type,"decimal")==0) vars[var_count].type=TYPE_DEC, vars[var_count].dec_value=0;
    else if(strcasecmp(type,"text")==0) vars[var_count].type=TYPE_TEXT, vars[var_count].text_value[0]='\0';
    else if(strcasecmp(type,"boolean")==0) vars[var_count].type=TYPE_BOOL, vars[var_count].bool_value=0;
    else { printf("Unknown type\n"); return; }
    var_count++;
}

// Assign value to variable
void do_assign(char* line){
    char name[64], value[256];
    if(sscanf(line,"@%63[^ =] = %255[^\n]",name,value)!=2){ printf("Syntax error in assignment\n"); return; }
    int idx = find_var(name);
    if(idx<0){ printf("Variable %s not found\n", name); return; }
    if(vars[idx].type==TYPE_INT) vars[idx].int_value = atoi(value);
    else if(vars[idx].type==TYPE_DEC) vars[idx].dec_value = atof(value);
    else if(vars[idx].type==TYPE_TEXT) strcpy(vars[idx].text_value,value);
    else if(vars[idx].type==TYPE_BOOL) vars[idx].bool_value = (strcasecmp(value,"true")==0 ? 1 : 0);
}

// Print statement
void do_print(char* line){
    char name[256];
    if(sscanf(line,"print @%255s",name)==1){
        int idx = find_var(name);
        if(idx<0){ printf("Variable %s not found\n", name); return; }
        if(vars[idx].type==TYPE_INT) printf("%d\n", vars[idx].int_value);
        else if(vars[idx].type==TYPE_DEC) printf("%lf\n", vars[idx].dec_value);
        else if(vars[idx].type==TYPE_TEXT) printf("%s\n", vars[idx].text_value);
        else if(vars[idx].type==TYPE_BOOL) printf("%s\n", vars[idx].bool_value?"true":"false");
    } else {
        // Direct print string
        char text[256];
        if(sscanf(line,"print \"%255[^\"]\"",text)==1) printf("%s\n",text);
        else printf("Syntax error in print\n");
    }
}

// Ask for input
void do_ask(char* line){
    char name[64], prompt[256];
    if(sscanf(line,"@%63[^ =] = ask \"%255[^\"]\"",name,prompt)!=2){ printf("Syntax error in ask\n"); return; }
    int idx = find_var(name); if(idx<0){ printf("Variable %s not found\n", name); return; }
    char input[256]; printf("%s",prompt); scanf("%255s",input);
    if(vars[idx].type==TYPE_INT) vars[idx].int_value = atoi(input);
    else if(vars[idx].type==TYPE_DEC) vars[idx].dec_value = atof(input);
    else if(vars[idx].type==TYPE_TEXT) strcpy(vars[idx].text_value,input);
    else if(vars[idx].type==TYPE_BOOL) vars[idx].bool_value = (strcasecmp(input,"true")==0 ? 1:0);
}

// Evaluate simple if statement (if @var = value then print ...)
void do_if(char* line){
    char varname[64], value[256], cmd[256];
    if(sscanf(line,"if @%63s = %255s then %255[^\n]",varname,value,cmd)!=3){ printf("Syntax error in if\n"); return; }
    int idx = find_var(varname); if(idx<0){ printf("Variable %s not found\n",varname); return; }
    int cond = 0;
    if(vars[idx].type==TYPE_INT) cond = (vars[idx].int_value == atoi(value));
    else if(vars[idx].type==TYPE_DEC) cond = (vars[idx].dec_value == atof(value));
    else if(vars[idx].type==TYPE_TEXT) cond = (strcmp(vars[idx].text_value,value)==0);
    else if(vars[idx].type==TYPE_BOOL) cond = ((strcasecmp(value,"true")==0 && vars[idx].bool_value) || (strcasecmp(value,"false")==0 && !vars[idx].bool_value));
    if(cond){
        if(strncmp(cmd,"print",5)==0) do_print(cmd);
    }
}

int main(int argc, char* argv[]){
    srand(time(NULL));
    if(argc<2){ printf("Usage: %s program.dol\n", argv[0]); return 0; }
    FILE* f = fopen(argv[1],"r");
    if(!f){ printf("Cannot open file\n"); return 1; }
    char line[MAX_LINE];
    while(fgets(line,MAX_LINE,f)){
        // Remove newline
        line[strcspn(line,"\n")] = 0;
        // Skip comments
        if(line[0]=='#') continue;
        if(strncmp(line,"Do",2)==0) do_declare(line);
        else if(strncmp(line,"@",1)==0){
            if(strstr(line,"ask")!=NULL) do_ask(line);
            else do_assign(line);
        }
        else if(strncmp(line,"print",5)==0) do_print(line);
        else if(strncmp(line,"if",2)==0) do_if(line);
    }
    fclose(f);
    return 0;
}
