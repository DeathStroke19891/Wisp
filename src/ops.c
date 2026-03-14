#include "ops.h"
#include "types.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

lval num_binop(lval x, lval y, long (*iop)(long,long), double (*fop)(double,double)) {
    if (x.value.num.type == LVAL_NUM_DEC || y.value.num.type == LVAL_NUM_DEC)
        return lval_dec(fop(lval_as_double(x), lval_as_double(y)));
    else
        return lval_int(iop(lval_as_long(x), lval_as_long(y)));
}

long add_i(long a,long b){ return a+b; }
double add_f(double a,double b){ return a+b; }

long sub_i(long a,long b){ return a-b; }
double sub_f(double a,double b){ return a-b; }

long mul_i(long a,long b){ return a*b; }
double mul_f(double a,double b){ return a*b; }

long min_i(long a,long b){ return a<b?a:b; }
double min_f(double a,double b){ return a<b?a:b; }

long max_i(long a,long b){ return a>b?a:b; }
double max_f(double a,double b){ return a>b?a:b; }

long pow_i(long a,long b){ return (long)powl(a,b); }
double pow_f(double a,double b){ return powl(a,b); }

long div_i(long a,long b){ return a/b; }
double div_f(double a,double b){ return a/b; }

lval op_add(lval x,lval y){ return num_binop(x,y,add_i,add_f); }
lval op_sub(lval x,lval y){ return num_binop(x,y,sub_i,sub_f); }
lval op_mul(lval x,lval y){ return num_binop(x,y,mul_i,mul_f); }
lval op_min(lval x,lval y){ return num_binop(x,y,min_i,min_f); }
lval op_max(lval x,lval y){ return num_binop(x,y,max_i,max_f); }
lval op_pow(lval x,lval y){ return num_binop(x,y,pow_i,pow_f); }

lval op_div(lval x,lval y) {
    if ((lval_is_dec(y) && lval_as_double(y)==0.0) ||
        (!lval_is_dec(y) && lval_as_long(y)==0)) {
            return lval_err(LERR_DIV_ZERO);
        }
    return num_binop(x,y,div_i,div_f);
}

lval op_mod(lval x,lval y) {
    if (lval_is_dec(x) || lval_is_dec(y)) return lval_err(LERR_BAD_OP);
    long b = lval_as_long(y);
    if (b==0) return lval_err(LERR_DIV_ZERO);
    return lval_int(lval_as_long(x) % b);
}

typedef struct { const char* op; op_func func; } op_entry;

static op_entry ops[] = {
    {"+", op_add}, {"-", op_sub}, {"*", op_mul},
    {"/", op_div}, {"min", op_min}, {"max", op_max},
    {"^", op_pow}, {"%", op_mod}
};

op_func get_op(const char* op) {
    for(size_t i=0;i<sizeof(ops)/sizeof(ops[0]);i++) {
        if(strcmp(op, ops[i].op)==0) return ops[i].func;
    }
    return NULL;
}
