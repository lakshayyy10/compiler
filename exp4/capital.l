%{
#include<stdio.h>
int count=0;
%}

%%

[A-Z] { printf("%s capital letter\n",yytext); count++; }

. { printf("%s not capital\n",yytext); }

\n return 0;

%%

int yywrap(){ return 1; }

int main(){
    yylex();
    printf("Total capitals: %d\n",count);
    return 0;
}
