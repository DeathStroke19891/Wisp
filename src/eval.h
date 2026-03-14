#ifndef EVAL_H
#define EVAL_H

#include "types.h"
#include "mpc.h"

lval eval(mpc_ast_t* ast);
lval eval_op(char* op, lval x, lval y);

#endif
