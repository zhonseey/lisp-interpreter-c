#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "data.h"
#include "env.h"
#include "eval.h"
#include "bop.h"
#include "error.h"

extern Data *Env;

Data *eval_list(Data *list, Data *env);
Data *eval(Data *exp, Data *env);

Data *eval(Data *exp, Data *env) {
    if (exp == NULL) return NULL;
    if (is_nil(exp)) return exp;

    if (is_atom(exp)) {
    	if (is_symbol(exp)) {
           Data *v = envget(env, exp);
           if (v == NULL) {
              err_set("NameError: undefined symbol: %s", exp->sv);
              return NULL;
           }
           return v;
         }
         return exp;
    }


    if (is_duo(exp))
        return eval_list(exp, env);

    return NULL;
}

Data *eval_list(Data *list, Data *env) {
    if (list == NULL) return NULL;
    if (is_nil(list)) return list;

    Data *first = fst(list);
    Data *args  = snd(list);

    if (is_symbol(first) && is_keyword(first))
        return eval_kw(first, args, env);

    Data *fn = NULL;

    if (is_symbol(first)) {
        fn = envget(env, first);
        if (fn == NULL) {
            err_set("NameError: undefined symbol: %s", first->sv);
            return NULL;
        }
    } else {
        fn = eval(first, env);
        if (fn == NULL) return NULL;
    }
    
    if(fn->tag == TBOP) {
	Data *evaluated = mknil();
	Data **tail = &evaluated;

	Data *a = args;
	while(!is_nil(a)){
	   if(!is_duo(a)){
		err_set("TypeError: function call expects a proper argument's list");
		return NULL;	
	    }
	   Data *arg = fst(a);
           Data *val = eval(arg, env);
	   if(val == NULL) return NULL;
	   *tail = mkduo(val, mknil());
	   tail = psnd(*tail);
	   a = snd(a);
	}
	return fn->fv(evaluated);
     }
     err_set("TypeError: first element is not a function (got %s)", type_name(fn));
     return NULL;

}

Data *eval_kw(Data *keyword, Data *args, Data *env) {
    if (strcmp(keyword->sv, "quote") == 0) {
        if (args == NULL || is_nil(args)){
             err_set("ArityError: quote expects 1 argument");
             return NULL;
        }
        return fst(args);
    }

    if (strcmp(keyword->sv, "=") == 0) {
        if (args == NULL || is_nil(args)){
	    err_set("ArityError: = expects 2 arguments");
	    return NULL; 
	}

        Data *name = fst(args);
        Data *rest = snd(args);

        if (name == NULL || !is_symbol(name)){
	    err_set("TypeError: = expects a symbol as first argument");
	    return NULL;
	}
        if (rest == NULL || is_nil(rest)) return NULL;

        Data *value_exp = fst(rest);
        if (value_exp == NULL) return NULL;

        Data *value = eval(value_exp, env);
        if (value == NULL) return NULL;

        Env = envset(env, name, value);
        return value;
    }


    if (strcmp(keyword->sv, "begin") == 0) {
        if (args == NULL || is_nil(args)) {
            return mknil();
        }

        Data *p = args;
        Data *last = mknil();

        while (!is_nil(p)) {
            if (!is_duo(p)) {
                err_set("TypeError: begin expects a proper list of expressions");
                return NULL;
            }

            Data *exp = fst(p);
            last = eval(exp, env);
            if (last == NULL) return NULL;

            p = snd(p);
        }
        return last;
    }

    if (strcmp(keyword->sv, "if") == 0) {
        if (args == NULL || is_nil(args)) {
            err_set("ArityError: if expects 3 arguments");
            return NULL;
        }

        Data *cond_exp = fst(args);
        Data *rest1 = snd(args);
        if (rest1 == NULL || is_nil(rest1)) {
            err_set("ArityError: if expects 3 arguments");
            return NULL;
        }

        Data *then_exp = fst(rest1);
        Data *rest2 = snd(rest1);
        if (rest2 == NULL || is_nil(rest2)) {
            err_set("ArityError: if expects 3 arguments");
            return NULL;
        }

        Data *else_exp = fst(rest2);
        Data *after_else = snd(rest2);
	if(after_else != NULL && !is_nil(after_else)){
	    err_set("ArityError: if expects 3 arguments");
	    return NULL;
	}
	
        Data *cond_val = eval(cond_exp, env);
        if (cond_val == NULL) return NULL;

        if (!is_bool(cond_val)) {
            err_set("TypeError: if condition must be Bool, got %s", type_name(cond_val));
            return NULL;
        }

        if (bool_value(cond_val)) {
            return eval(then_exp, env);
        } else {
            return eval(else_exp, env);
        }
    }

    if (strcmp(keyword->sv, "type-of") == 0) {
        if (args == NULL || is_nil(args)) {
            err_set("ArityError: type-of expects 1 argument");
            return NULL;
        }

        Data *exp = fst(args);
        Data *rest = snd(args);
        if (rest != NULL && !is_nil(rest)) {
            err_set("ArityError: type-of expects 1 argument");
            return NULL;
        }

        Data *val = eval(exp, env);
        if (val == NULL) return NULL;

        return mkstr((char *)type_name(val));
    }

    return NULL;
}
