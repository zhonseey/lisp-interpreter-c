#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data.h"

static Data *new_data(Tag t) {
    Data *d = (Data *)malloc(sizeof(Data));
    d->tag = t;
    return d;
}

static Data *NIL_SINGLETON = NULL;

Data *mknat(Nat n) {
    Data *d = new_data(TNAT);
    d->nv = n;
    return d;
}

Data *mkchr(Chr c) {
    Data *d = new_data(TCHR);
    d->cv = c;
    return d;
}

Data *mkstr(Str s) {
    Data *d = new_data(TSTR);
    d->sv = strdup(s);
    return d;
}

Data *mksym(Str s) {
    Data *d = new_data(TSYM);
    d->sv = strdup(s);
    return d;
}

Data *mknil() {
    if(NIL_SINGLETON == NULL){
        NIL_SINGLETON = new_data(TNIL);
    }
    return NIL_SINGLETON;
}

Data *mkduo(Data *a, Data *b) {
    Data *d = new_data(TDUO);
    d->pv = (Duo)malloc(sizeof(struct _Pair));
    d->pv->d[0] = a;
    d->pv->d[1] = b;
    return d;
}

Data *mkbop(Bop fn){
    Data *d = new_data(TBOP);
    d->fv = fn;
    return d;
}

Data *fst(Data *duo) {
    return duo->pv->d[0];
}

Data *snd(Data *duo) {
    return duo->pv->d[1];
}

Data **pfst(Data *duo) {
    return &duo->pv->d[0];
}

Data **psnd(Data *duo) {
    return &duo->pv->d[1];
}

int is_atom(Data *d) {
    return (d->tag == TNAT ||
	    d->tag == TBOOL ||
            d->tag == TCHR ||
            d->tag == TSTR ||
            d->tag == TSYM ||
            d->tag == TNIL);
}

int is_list(Data *d) {
    return (d->tag == TDUO || d->tag == TNIL);
}

int is_nil(Data *d) {
    return (d->tag == TNIL);
}

int is_duo(Data *d) {
    return (d->tag == TDUO);
}

int is_symbol(Data *d) {
    return (d->tag == TSYM);
}

int is_keyword(Data *d) {
    if (!is_symbol(d)) return 0;
    return (strcmp(d->sv, "quote") == 0 ||
            strcmp(d->sv, "=") == 0 ||
            strcmp(d->sv, "begin") == 0 ||
	    strcmp(d->sv, "if") == 0 ||
	    strcmp(d->sv, "type-of") == 0);
}

int pr_atom(Data *d) {
    switch (d->tag) {
        case TNAT: printf("%u", d->nv); break;
	case TBOOL: printf(d->nv ? "#t" : "#f"); break;
        case TCHR: printf("%c", d->cv); break;
        case TSTR: printf("%s", d->sv); break;
        case TSYM: printf("%s", d->sv); break;
        case TNIL: printf("()"); break;
        default: return -1;
    }
    return 0;
}

int pr_duo(Data *d) {
    printf("(");
    pr_data(fst(d));
    printf(" . ");
    pr_data(snd(d));
    printf(")");
    return 0;
}

int pr_data(Data *d) {
    if (is_atom(d))
        return pr_atom(d);
    if (is_duo(d))
        return pr_duo(d);
    return -1;
}

int pr_ast(Data *root) {
    return pr_data(root);
}

const char *type_name(Data *d) {
    if (d == NULL) return "NULL";
    switch (d->tag) {
        case TNAT: return "Nat";
	case TBOOL: return "Bool";
        case TCHR: return "Chr";
        case TSTR: return "Str";
        case TSYM: return "Sym";
        case TNIL: return "Nil";
        case TDUO: return "Pair";
        case TBOP: return "Bop";
        default:   return "Unknown";
    }
}

Data *mkbool(int b) {
    Data *d = new_data(TBOOL);
    d->nv = (b != 0) ? 1 : 0;
    return d;
}

int is_bool(Data *d) {
    return (d && d->tag == TBOOL);
}

int bool_value(Data *d) {
    if (!is_bool(d)) return 0;
    return d->nv != 0;
}
