%{
#include <stdio.h>
char stack[100];
int top = 0;
int bad = 0;
%}

%option noyywrap

%%

"("|"{"|"["   { stack[top++] = yytext[0]; }

")"           { if (top > 0 && stack[top-1] == '(') top--; else bad = 1; }
"}"           { if (top > 0 && stack[top-1] == '{') top--; else bad = 1; }
"]"           { if (top > 0 && stack[top-1] == '[') top--; else bad = 1; }

\n            { if (bad == 0 && top == 0)
                    printf("Valid\n");
                else
                    printf("Invalid\n");
                top = 0;
                bad = 0; }

.             { }

%%

int main()
{
    printf("Enter expressions (Ctrl+D to stop):\n");
    yylex();
    return 0;
}