#ifndef _BOP_H_
#define _BOP_H_

#include "data.h"

Data *bop_car(Data *as);
Data *bop_cdr(Data *as);
Data *bop_cons(Data *as);
Data *bop_add(Data *as);
Data *bop_mul(Data *as);
Data *bop_sub(Data *as);
Data *bop_div(Data *as);
Data *bop_lt(Data *as);
Data *bop_gt(Data *as);
Data *bop_eq(Data *as);

#endif
