#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "mpc.h"

#ifdef _WIN32
#include <string.h>
static char buffer[2048];

char* readline(char* prompt) {
    fputs(prompt, stdout);
    fgets(buffer, 2048, stdin);
    char* cpy = malloc(strlen(buffer)+1);
    strcpy(cpy, buffer);
    cpy[strlen(cpy)-1] = '\0';
    return cpy;
}

void add_history(char* unused) {}

#else
#include <editline/readline.h>
#endif

#define PROJECT_NAME "wisp"
#define MAX(x, y) (((x) >= (y)) ? (x) : (y))
#define MIN(x, y) (((x) > (y)) ? (y) : (x))

typedef struct {
    int type;
    long num;
    int err;
} lval;

enum { LVAL_NUM, LVAL_ERR };
enum { LERR_DIV_ZERO, LERR_BAD_OP, LERR_BAD_NUM };

lval lval_num(long x) {
    lval v;
    v.type = LVAL_NUM;
    v.num = x;
    return v;
}

lval lval_err(int x) {
    lval v;
    v.type = LVAL_ERR;
    v.err = x;
    return v;
}

void lval_print(lval v) {
    switch (v.type) {
        case LVAL_NUM: printf("%li", v.num); break;
        case LVAL_ERR:
        if (v.err == LERR_DIV_ZERO) {
            printf("Error: Division By Zero!");
        }
        if (v.err == LERR_BAD_OP)   {
            printf("Error: Invalid Operator!");
        }
        if (v.err == LERR_BAD_NUM)  {
            printf("Error: Invalid Number!");
        }
        break;
    }
}

void lval_println(lval v) { lval_print(v); putchar('\n'); }

lval eval_op(char* op, lval x, lval y) {

    if (x.type == LVAL_ERR) { return x; }
    if (y.type == LVAL_ERR) { return y; }

    if (strcmp(op, "+") == 0) { return lval_num(x.num + y.num); }
    if (strcmp(op, "-") == 0) { return lval_num(x.num - y.num); }
    if (strcmp(op, "*") == 0) { return lval_num(x.num * y.num); }
    if (strcmp(op, "/") == 0) {
        return y.num == 0
        ? lval_err(LERR_DIV_ZERO)
        : lval_num(x.num / y.num);
    }
    if (strcmp(op, "min") == 0) { return lval_num(MIN(x.num, y.num)); }
    if (strcmp(op, "max") == 0) { return lval_num(MAX(x.num, y.num)); }
    if (strcmp(op, "^") == 0) { return lval_num(powl(x.num, y.num)); }
    if (strcmp(op, "%") == 0) {
        return y.num == 0
        ? lval_err(LERR_DIV_ZERO)
        : lval_num(x.num % y.num);
    }

    return lval_err(LERR_BAD_OP);
}

lval eval(mpc_ast_t* ast) {
    if (strstr(ast->tag, "number")) {
        errno = 0;
        long x = strtol(ast->contents, NULL, 10);
        return errno != ERANGE ? lval_num(x) : lval_err(LERR_BAD_NUM);
    }

    char* op;
    lval result;
    lval trailing;

    op = ast->children[1]->contents;
    result = eval(ast->children[2]);

    int i = 3;

    while(strstr(ast->children[i]->tag, "expr")) {
        trailing = eval(ast->children[i]);
        result = eval_op(op, result, trailing);
        i++;
    }

    if(i==3 && strcmp(op, "-") == 0) {
        result.num = -1 * result.num;
    }

    return result;
}

int main(int argc, char **argv) {
    if (argc != 1) {
        printf("%s takes no arguments.\n", argv[0]);
        return 1;
    }

    mpc_parser_t* Number   = mpc_new("number");
    mpc_parser_t* Operator = mpc_new("operator");
    mpc_parser_t* Expr     = mpc_new("expr");
    mpc_parser_t* Wisp    = mpc_new("wisp");

    mpca_lang(MPCA_LANG_DEFAULT,
        "                                                     \
        number   : /-?[0-9]+/ ;                             \
        operator : '+' | '-' | '*' | '/' | \"max\" | \"min\" | '^' | '%' ; \
        expr     : <number> | '(' <operator> <expr>+ ')' ;  \
        wisp    : /^/ <operator> <expr>+ /$/ ;             \
        ",
        Number, Operator, Expr, Wisp);

    printf("This is project %s.\n", PROJECT_NAME);

    puts("Press Ctrl+c to Exit\n");

    while (1) {
        char* input = readline("wisp> ");
        /* Add input to history */
        add_history(input);

        mpc_result_t r;
        if (mpc_parse("<stdin>", input, Wisp, &r)) {

            mpc_ast_t* ast = r.output;
            lval result = eval(ast);
            lval_println(result);
            mpc_ast_delete(ast);
        } else {
            mpc_err_print(r.error);
            mpc_err_delete(r.error);
        }

        free(input);
    }

    mpc_cleanup(4, Number, Operator, Expr, Wisp);

    return 0;
}
