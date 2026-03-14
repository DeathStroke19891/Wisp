#include <stdio.h>
#include "types.h"

lval lval_int(long x) {
    lval v;
    v.type = LVAL_NUM;
    v.value.num.type = LVAL_NUM_INT;
    v.value.num.value.integer = x;
    return v;
}

lval lval_dec(double x) {
    lval v;
    v.type = LVAL_NUM;
    v.value.num.type = LVAL_NUM_DEC;
    v.value.num.value.decimal = x;
    return v;
}

lval lval_err(int x) {
    lval v;
    v.type = LVAL_ERR;
    v.value.err = x;
    return v;
}

void lval_print(lval v) {
    switch (v.type) {
        case LVAL_NUM:
            if (v.value.num.type == LVAL_NUM_INT)
                printf("%li", v.value.num.value.integer);
            else
                printf("%lf", v.value.num.value.decimal);
            break;
        case LVAL_ERR:
            if (v.value.err == LERR_DIV_ZERO) printf("Error: Division By Zero!");
            if (v.value.err == LERR_BAD_OP)   printf("Error: Invalid Operator!");
            if (v.value.err == LERR_BAD_NUM)  printf("Error: Invalid Number!");
            break;
    }
}

void lval_println(lval v) {
    lval_print(v);
    putchar('\n');
}
