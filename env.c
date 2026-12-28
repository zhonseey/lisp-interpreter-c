#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "env.h"
#include "data.h"

Data *mkenv(Data *up){
    return mkduo(up, mknil());
}

Data *envget(Data *env, Data *name){
    if(is_nil(env)) return NULL;

    Data *up = fst(env);
    Data *bindings = snd(env);

    Data *p = bindings;
    while (!is_nil(p)) {
	Data *pair = fst(p);
	if(pair == NULL || !is_duo(pair)) { p = snd(p); continue; }
	Data *key = fst(pair);
	if(key != NULL && is_symbol(key) && is_symbol(name)){
	        if(strcmp(key->sv, name->sv) == 0) {
			return snd(pair);
		}
	}
	p = snd(p);
}
    if(up == NULL || is_nil(up))
	return NULL;
    return envget(up, name);
}

Data *envset(Data *env, Data *name, Data *value) {
    if (env == NULL || name == NULL) return env;

    Data *bindings = snd(env);

    Data *p = bindings;
    while (!is_nil(p)) {
        Data *pair = fst(p);
        if (pair != NULL && is_duo(pair)) {
            Data *k = fst(pair);
            if (k != NULL && is_symbol(k) && is_symbol(name)) {
                if (strcmp(k->sv, name->sv) == 0) {
                    pair->pv->d[1] = value;
                    return env;
                }
            }
        }
        p = snd(p);
    }

    Data *newpair = mkduo(name, value);
    Data *new_bindings = mkduo(newpair, bindings);

    env->pv->d[1] = new_bindings;

    return env;
}
