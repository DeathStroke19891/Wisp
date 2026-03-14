#ifndef OPS_H
#define OPS_H

#include "types.h"

typedef lval (*op_func)(lval,lval);

lval num_binop(lval x, lval y, long (*iop)(long,long), double (*fop)(double,double));

lval op_add(lval x,lval y);
lval op_sub(lval x,lval y);
lval op_mul(lval x,lval y);
lval op_div(lval x,lval y);
lval op_min(lval x,lval y);
lval op_max(lval x,lval y);
lval op_pow(lval x,lval y);
lval op_mod(lval x,lval y);

extern op_func get_op(const char* op);

#endif
