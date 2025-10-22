#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

// ----------------------------------
// Basic constants and limits
// ----------------------------------
#define MAX_VARS 500
#define MAX_LINE 1024
#define MAX_FUNCTIONS 100
#define MAX_CLASSES 50

// ----------------------------------
// Data Types
// ----------------------------------
typedef enum { TYPE_INT, TYPE_FLOAT, TYPE_STRING, TYPE_BOOL, TYPE_ARRAY, TYPE_DICT, TYPE_OBJECT } VarType;

typedef struct {
    char name[64];
    VarType type;
    int int_val;
    double float_val;
    char string_val[256];
    int bool_val;
    // Arrays / Objects placeholders
} Variable;

Variable vars[MAX_VARS];
int var_count = 0;

// ----------------------------------
// Utility Functions
// ----------------------------------
int find_var(const char* name){
    for(int i=0;i<var_count;i++){
        if(strcmp(vars[i].name,name)==0) return i;
    }
    return -1;
}

int rand_int(int a,int b){ return a + rand()%(b-a+1); }

// ----------------------------------
// Declarations / Assignments
// ----------------------------------
void declare_var(char* line){
    // Format: Do <name> as <type>
    char name[64], type[32];
    if(sscanf(line,"Do %63s as %31s",name,type)!=2){ printf("Syntax error in declaration\n"); return; }
    if(var_count>=MAX_VARS){ printf("Too many variables\n"); return; }
    strcpy(vars[var_count].name,name);
    if(strcasecmp(type,"int")==0) vars[var_count].type=TYPE_INT, vars[var_count].int_val=0;
    else if(strcasecmp(type,"float")==0) vars[var_count].type=TYPE_FLOAT, vars[var_count].float_val=0;
    else if(strcasecmp(type,"string")==0) vars[var_count].type=TYPE_STRING, vars[var_count].string_val[0]='\0';
    else if(strcasecmp(type,"bool")==0) vars[var_count].type=TYPE_BOOL, vars[var_count].bool_val=0;
    else { printf("Unknown type\n"); return; }
    var_count++;
}

void assign_var(char* line){
    char name[64], value[256];
    if(sscanf(line,"@%63[^ =] = %255[^\n]",name,value)!=2){ printf("Syntax error in assignment\n"); return; }
    int idx = find_var(name);
    if(idx<0){ printf("Variable %s not found\n", name); return; }
    if(vars[idx].type==TYPE_INT) vars[idx].int_val = atoi(value);
    else if(vars[idx].type==TYPE_FLOAT) vars[idx].float_val = atof(value);
    else if(vars[idx].type==TYPE_STRING) strcpy(vars[idx].string_val,value);
    else if(vars[idx].type==TYPE_BOOL) vars[idx].bool_val = (strcasecmp(value,"true")==0?1:0);
}

// ----------------------------------
// Input / Output
// ----------------------------------
void do_print(char* line){
    char name[256];
    if(sscanf(line,"print @%255s",name)==1){
        int idx = find_var(name);
        if(idx<0){ printf("Variable %s not found\n",name); return; }
        if(vars[idx].type==TYPE_INT) printf("%d\n", vars[idx].int_val);
        else if(vars[idx].type==TYPE_FLOAT) printf("%lf\n", vars[idx].float_val);
        else if(vars[idx].type==TYPE_STRING) printf("%s\n", vars[idx].string_val);
        else if(vars[idx].type==TYPE_BOOL) printf("%s\n", vars[idx].bool_val?"true":"false");
    } else {
        char text[256];
        if(sscanf(line,"print \"%255[^\"]\"",text)==1) printf("%s\n",text);
        else printf("Syntax error in print\n");
    }
}

void do_ask(char* line){
    char name[64], prompt[256];
    if(sscanf(line,"@%63[^ =] = ask \"%255[^\"]\"",name,prompt)!=2){ printf("Syntax error in ask\n"); return; }
    int idx = find_var(name); if(idx<0){ printf("Variable %s not found\n",name); return; }
    char input[256]; printf("%s",prompt); scanf("%255s",input);
    if(vars[idx].type==TYPE_INT) vars[idx].int_val = atoi(input);
    else if(vars[idx].type==TYPE_FLOAT) vars[idx].float_val = atof(input);
    else if(vars[idx].type==TYPE_STRING) strcpy(vars[idx].string_val,input);
    else if(vars[idx].type==TYPE_BOOL) vars[idx].bool_val = (strcasecmp(input,"true")==0?1:0);
}

// ----------------------------------
// If / Else Statements
// ----------------------------------
void do_if(char* line){
    char varname[64], value[256], cmd1[256], cmd2[256];
    if(sscanf(line,"if @%63s = %255s then %255[^e] else %255[^\n]",varname,value,cmd1,cmd2)==4){
        int idx = find_var(varname); if(idx<0){ printf("Variable %s not found\n",varname); return; }
        int cond=0;
        if(vars[idx].type==TYPE_INT) cond = (vars[idx].int_val==atoi(value));
        else if(vars[idx].type==TYPE_FLOAT) cond = (vars[idx].float_val==atof(value));
        else if(vars[idx].type==TYPE_STRING) cond = (strcmp(vars[idx].string_val,value)==0);
        else if(vars[idx].type==TYPE_BOOL) cond = ((strcasecmp(value,"true")==0 && vars[idx].bool_val) || (strcasecmp(value,"false")==0 && !vars[idx].bool_val));
        if(cond){ if(strncmp(cmd1,"print",5)==0) do_print(cmd1);}
        else{ if(strncmp(cmd2,"print",5)==0) do_print(cmd2);}
    } else if(sscanf(line,"if @%63s = %255s then %255[^\n]",varname,value,cmd1)==3){
        int idx = find_var(varname); if(idx<0){ printf("Variable %s not found\n",varname); return; }
        int cond=0;
        if(vars[idx].type==TYPE_INT) cond = (vars[idx].int_val==atoi(value));
        else if(vars[idx].type==TYPE_FLOAT) cond = (vars[idx].float_val==atof(value));
        else if(vars[idx].type==TYPE_STRING) cond = (strcmp(vars[idx].string_val,value)==0);
        else if(vars[idx].type==TYPE_BOOL) cond = ((strcasecmp(value,"true")==0 && vars[idx].bool_val) || (strcasecmp(value,"false")==0 && !vars[idx].bool_val));
        if(cond){ if(strncmp(cmd1,"print",5)==0) do_print(cmd1);}
    } else { printf("Syntax error in if\n"); }
}

// ----------------------------------
// Main interpreter loop
// ----------------------------------
int main(int argc, char* argv[]){
    srand(time(NULL));
    if(argc<2){ printf("Usage: %s program.dol\n",argv[0]); return 0; }
    FILE* f = fopen(argv[1],"r"); if(!f){ printf("Cannot open file\n"); return 1; }
    char line[MAX_LINE];
    while(fgets(line,MAX_LINE,f)){
        line[strcspn(line,"\n")]=0; // remove newline
        if(line[0]=='#') continue; // comment
        if(strncmp(line,"Do",2)==0) declare_var(line);
        else if(strncmp(line,"@",1)==0){
            if(strstr(line,"ask")!=NULL) do_ask(line);
            else assign_var(line);
        } else if(strncmp(line,"print",5)==0) do_print(line);
        else if(strncmp(line,"if",2)==0) do_if(line);
        // TODO: loops, switch, functions, classes, files, etc.
    }
    fclose(f);
    return 0;
}
