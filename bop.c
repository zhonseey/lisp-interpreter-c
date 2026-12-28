#include <stdio.h>
#include <string.h>
#include "bop.h"
#include "data.h"
#include "error.h"

static int require_nargs(const char *op, Data *as, int n) {
    int count = 0;
    Data *p = as;

    while (!is_nil(p)) {
        if (!is_duo(p)) {
            err_set("TypeError: %s received an invalid argument list", op);
            return 0;
        }
        count++;
        p = snd(p);
    }

    if (count != n) {
        err_set("ArityError: %s expects %d arg(s), got %d", op, n, count);
        return 0;
    }
    return 1;
}

Data *bop_car(Data *as) {
    if (!require_nargs("car", as, 1)) return NULL;

    Data *arg = fst(as);
    if (arg == NULL || !is_duo(arg)) {
        err_set("TypeError: car expects (Pair), got %s", type_name(arg));
        return NULL;
    }
    return fst(arg);
}

Data *bop_cdr(Data *as) {
    if (!require_nargs("cdr", as, 1)) return NULL;

    Data *arg = fst(as);
    if (arg == NULL || !is_duo(arg)) {
        err_set("TypeError: cdr expects (Pair), got %s", type_name(arg));
        return NULL;
    }
    return snd(arg);
}

Data *bop_cons(Data *as) {
    if (!require_nargs("cons", as, 2)) return NULL;

    Data *a = fst(as);
    Data *b = fst(snd(as));
    return mkduo(a, b);
}

static int require_nat2(const char *op, Data *a, Data *b) {
    if (a == NULL || b == NULL) {
        err_set("TypeError: %s received NULL argument", op);
        return 0;
    }
    if (a->tag != TNAT || b->tag != TNAT) {
        err_set("TypeError: %s expects (Nat Nat), got (%s %s)",
                op, type_name(a), type_name(b));
        return 0;
    }
    return 1;
}

Data *bop_add(Data *as) {
    if (!require_nargs("+", as, 2)) return NULL;

    Data *a = fst(as);
    Data *b = fst(snd(as));
    if (!require_nat2("+", a, b)) return NULL;

    return mknat(a->nv + b->nv);
}

Data *bop_sub(Data *as) {
    if (!require_nargs("-", as, 2)) return NULL;

    Data *a = fst(as);
    Data *b = fst(snd(as));
    if (!require_nat2("-", a, b)) return NULL;

    return mknat(a->nv - b->nv);
}

Data *bop_mul(Data *as) {
    if (!require_nargs("*", as, 2)) return NULL;

    Data *a = fst(as);
    Data *b = fst(snd(as));
    if (!require_nat2("*", a, b)) return NULL;

    return mknat(a->nv * b->nv);
}

Data *bop_div(Data *as) {
    if (!require_nargs("/", as, 2)) return NULL;

    Data *a = fst(as);
    Data *b = fst(snd(as));
    if (!require_nat2("/", a, b)) return NULL;

    if (b->nv == 0) {
        err_set("RuntimeError: division by zero");
        return NULL;
    }
    return mknat(a->nv / b->nv);
}

Data *bop_lt(Data *as) {
    if (!require_nargs("<", as, 2)) return NULL;
    Data *a = fst(as);
    Data *b = fst(snd(as));
    if (!require_nat2("<", a, b)) return NULL;
    return mkbool(a->nv < b->nv);
}

Data *bop_gt(Data *as) {
    if (!require_nargs(">", as, 2)) return NULL;
    Data *a = fst(as);
    Data *b = fst(snd(as));
    if (!require_nat2(">", a, b)) return NULL;
    return mkbool(a->nv > b->nv);
}

Data *bop_eq(Data *as) {
    if (!require_nargs("==", as, 2)) return NULL;
    Data *a = fst(as);
    Data *b = fst(snd(as));

    if (!require_nat2("==", a, b)) return NULL;
    return mkbool(a->nv == b->nv);
}
