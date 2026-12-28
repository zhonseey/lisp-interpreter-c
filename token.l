%{
#include <stdlib.h>
#include <string.h>
#include "y.tab.h"
%}

%option noinput
%option nounput

digit [0-9]
alpha [a-zA-Z]
alnum [a-zA-Z0-9]
symbol [-+*/%=<>]
id {alpha}({alnum}|-)*
%%
{digit}+        { yylval.ival = atoi(yytext); return NUM;}

\"([^\"\\]|\\.)*\"   {
                        int len = (int)strlen(yytext);
                        char *buf = (char*)malloc((size_t)len);
                        if (!buf) { fprintf(stderr, "out of memory\n"); exit(1); }

                        memcpy(buf, yytext + 1, (size_t)(len - 2));
                        buf[len - 2] = '\0';

                        yylval.sval = buf;
                        return STR;
                }

"=="            { yylval.sval = "=="; return SYM; }
"#t"            { yylval.ival = 1; return BOOL; }
"#f"            { yylval.ival = 0; return BOOL; }

{id}        { yylval.sval = yytext; return VAR; }
{symbol}        { yylval.sval = yytext; return SYM; }
"("             { return '('; }
")"             { return ')'; }
[ \t]           {}
\n              { return '\n'; }
.               { fprintf(stderr, "'%c' illegal\n", yytext[0]); exit(-1); }
%%
int yywrap() { return 1; }
