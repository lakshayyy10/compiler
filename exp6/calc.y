%{
#include<stdio.h>
#include<stdlib.h>
int yylex();
void yyerror(char *s);
%}

%token NUMBER
%left '+' '-'
%left '*' '/'

%%

line: expr '\n' { printf("Result=%d\n",$1); }
    ;

expr:
      expr '+' expr { $$=$1+$3; }
    | expr '-' expr { $$=$1-$3; }
    | expr '*' expr { $$=$1*$3; }
    | expr '/' expr { $$=$1/$3; }
    | NUMBER        { $$=$1; }
    ;

%%

int main(){
    printf("Enter expression:\n");
    yyparse();
}

void yyerror(char *s){
    printf("Error\n");
}
