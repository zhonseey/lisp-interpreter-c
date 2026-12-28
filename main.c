#include <stdio.h>
#include <stdlib.h>
#include "data.h"
#include "tab.h"
#include "env.h"
#include "bop.h"

int yyparse(void);

Data *Tab;
Data *Env;

static void install_builtin(const char *name, Bop fn) {
    Env = envset(Env, mksym((char*)name), mkbop(fn));
}

int main(void) {
    Tab = mknil();
    Env = mkenv(mknil());

    install_builtin("+", bop_add);
    install_builtin("-", bop_sub);
    install_builtin("*", bop_mul);
    install_builtin("/", bop_div);

    install_builtin("car", bop_car);
    install_builtin("cdr", bop_cdr);
    install_builtin("cons", bop_cons);
    install_builtin("<", bop_lt);
    install_builtin(">", bop_gt);
    install_builtin("==", bop_eq);

    yyparse();
    return 0;
}

