#ifndef EVAL_H
#define EVAL_H

#include "data.h"
#include "env.h"

Data *eval(Data *exp, Data *env);
Data *eval_kw(Data *keyword, Data *args, Data *env);

#endif
