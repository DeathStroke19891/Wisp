#include "eval.h"
#include "ops.h"
#include <string.h>
#include <errno.h>

lval eval_op(char* op, lval x, lval y) {
    if(x.type==LVAL_ERR) return x;
    if(y.type==LVAL_ERR) return y;

    op_func f = get_op(op);
    if(!f) return lval_err(LERR_BAD_OP);

    return f(x,y);
}

lval eval(mpc_ast_t* ast) {
    if(strstr(ast->tag,"integer")) {
        errno=0;
        long x = strtol(ast->contents,NULL,10);
        return errno!=ERANGE ? lval_int(x) : lval_err(LERR_BAD_NUM);
    }
    if(strstr(ast->tag,"double")) {
        errno=0;
        double x = strtod(ast->contents,NULL);
        return errno!=ERANGE ? lval_dec(x) : lval_err(LERR_BAD_NUM);
    }

    char* op = ast->children[1]->contents;
    lval result = eval(ast->children[2]);

    for(int i=3; strstr(ast->children[i]->tag,"expr"); i++) {
        lval trailing = eval(ast->children[i]);
        result = eval_op(op,result,trailing);
    }

    if(strcmp(op,"-")==0 && ast->children_num==3) {
        result = eval_op("*", result, lval_int(-1));
    }

    return result;
}
