/* q.l */
%{
#include "y.tab.h"
#include <string.h>
%}
%%
"for"                    return FOR;
[a-zA-Z_][a-zA-Z0-9_]*   { yylval.s = strdup(yytext); return ID; }
[0-9]+                   { yylval.s = strdup(yytext); return NUM; }
"<="                     return LE;
">="                     return GE;
"=="                     return EQ;
"!="                     return NE;
"++"                     return INC;
"--"                     return DEC;
[ \t\n]                  ;
.                        return yytext[0];
%%
int yywrap() { return 1; }


/* q.y */
%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct quad { char label[16], op[16], a1[16], a2[16], res[24]; };
struct quad q[200], r[50];      /* q = main table, r = increment buffer */
int n = 0, rn = 0, t = 0, l = 0, bt = 0, buf = 0;
char pending[16] = "", L1[16], L2[16], L3[16], tmap[50][16];

char *newtemp() {
    char *s = malloc(16);
    if (buf) sprintf(s, "@%d", ++bt);   /* placeholder while inside increment */
    else     sprintf(s, "t%d", ++t);
    return s;
}
char *newlabel() { char *s = malloc(16); sprintf(s, "L%d", ++l); return s; }

void emit(char *op, char *a1, char *a2, char *res) {
    struct quad *p = buf ? &r[rn++] : &q[n++];
    strcpy(p->label, pending); pending[0] = 0;
    strcpy(p->op, op); strcpy(p->a1, a1);
    strcpy(p->a2, a2); strcpy(p->res, res);
}

void fix(char *f) {                      /* @k -> real temp */
    if (f[0] == '@') {
        int k = atoi(f + 1);
        if (!tmap[k][0]) strcpy(tmap[k], newtemp());
        strcpy(f, tmap[k]);
    }
}
void flush() {                           /* copy increment quads after the body */
    if (pending[0] && rn > 0) {          /* body was empty: label goes on 1st increment quad */
        strcpy(r[0].label, pending); pending[0] = 0;
    }
    for (int i = 0; i < rn; i++) {
        fix(r[i].a1); fix(r[i].a2); fix(r[i].res);
        q[n++] = r[i];
    }
}
int yylex(); void yyerror(char *s) { printf("%s\n", s); }
%}

%union { char *s; }
%token <s> ID NUM
%token FOR LE GE EQ NE INC DEC
%type <s> expr

/* all operators on ONE line = same precedence, left associative
   so  4>5+2+4-5  is evaluated strictly left to right:
   ((((4>5)+2)+4)-5)                                            */
%left '<' '>' LE GE EQ NE '+' '-'

%%
forstmt : FOR '(' init ';'
          { strcpy(L1, newlabel()); strcpy(L2, newlabel()); strcpy(L3, newlabel());
            strcpy(pending, L1); }                     /* L1: start of condition */
          expr ';'
          { char g[24];
            sprintf(g, "goto %s", L2); emit("if", $6, "-", g);
            sprintf(g, "goto %s", L3); emit("goto", "-", "-", g);
            pending[0] = 0; buf = 1; }                 /* increment goes to buffer */
          incr ')'
          { buf = 0; strcpy(pending, L2); }            /* L2: start of loop body */
          '{' stmts '}'
          { char g[24]; flush();
            sprintf(g, "goto %s", L1); emit("goto", "-", "-", g);
            strcpy(pending, L3); emit("-", "-", "-", "-"); }   /* L3: loop exit */
        ;

init    : ID '=' expr { emit("=", $3, "-", $1); }
        ;

incr    : ID INC { char *x = newtemp(); emit("+", $1, "1", x); emit("=", x, "-", $1); }
        | ID DEC { char *x = newtemp(); emit("-", $1, "1", x); emit("=", x, "-", $1); }
        | ID '=' expr { emit("=", $3, "-", $1); }
        ;

stmts   : stmts stmt
        |
        ;

stmt    : ID '=' expr ';' { emit("=", $3, "-", $1); }
        ;

expr    : expr '>' expr { $$ = newtemp(); emit(">",  $1, $3, $$); }
        | expr '<' expr { $$ = newtemp(); emit("<",  $1, $3, $$); }
        | expr LE expr  { $$ = newtemp(); emit("<=", $1, $3, $$); }
        | expr GE expr  { $$ = newtemp(); emit(">=", $1, $3, $$); }
        | expr EQ expr  { $$ = newtemp(); emit("==", $1, $3, $$); }
        | expr NE expr  { $$ = newtemp(); emit("!=", $1, $3, $$); }
        | expr '+' expr { $$ = newtemp(); emit("+",  $1, $3, $$); }
        | expr '-' expr { $$ = newtemp(); emit("-",  $1, $3, $$); }
        | '(' expr ')'  { $$ = $2; }
        | ID            { $$ = $1; }
        | NUM           { $$ = $1; }
        ;
%%
int main() {
    yyparse();
    printf("Index   Label     Operator  Operand1  Operand2  Result\n");
    printf("-----------------------------------------------------------\n");
    for (int i = 0; i < n; i++)
        printf("%-8d%-10s%-10s%-10s%-10s%s\n", i,
               q[i].label[0] ? q[i].label : "-",
               q[i].op, q[i].a1, q[i].a2, q[i].res);
    return 0;
}