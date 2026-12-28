%code requires {
	#include "data.h"
}
%{
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "eval.h"
#include "env.h"
#include "error.h"
#include "tab.h"
#include "codegen.h"

int yylex(void);
void yyerror(char *s);

extern Data *Tab;
extern Data *Env;

void eval_print(Data *exp);
%}

%union {
    int ival;
    char *sval;
    Data *pval;
}

%token <ival> NUM
%token <sval> VAR SYM STR
%token <ival> BOOL
%type <pval> Line Expr Atom List Exprs

%%

Prog:
    Lines
    ;

Lines:
    | Line { eval_print($1); } Lines
    ;

Line:
    Expr '\n' { $$ = $1; }
    ;

Expr:
      Atom         { $$ = $1; }
    | List         { $$ = $1; }
    ;

Atom:
      NUM          { $$ = mknat($1); }
    | VAR          { $$ = mksym($1); }
    | SYM          { $$ = mksym($1); }
    | STR	   { $$ = mkstr($1); }	
    | BOOL	   { $$ = mkbool($1); }
    ;

List:
    '(' Exprs ')'  { $$ = $2; }
    ;

Exprs:
      { $$ = mknil(); }
    | Expr Exprs   { $$ = mkduo($1, $2); }
    ;

%%

void eval_print(Data *exp)
{
    err_clear();
    Data *v = eval(exp, Env);

    if (v == NULL) {
        const char *msg = err_last();
        if (msg) puts(msg);
        else puts("RuntimeError: evaluation failed");
        return;
    }

    pr_data(v);
    puts("");
}


void yyerror(char *s) {
    fprintf(stderr,"Parse error: %s\n", s);
}
