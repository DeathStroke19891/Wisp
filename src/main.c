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

long eval_op(char* op, long first, long second) {
    long result = 0;

    if(strcmp(op, "+") == 0) {
        result = first + second;
    } else if (strcmp(op, "-") == 0) {
        result = first - second;
    } else if (strcmp(op, "*") == 0) {
        result = first * second;
    } else if (strcmp(op, "/") == 0) {
        result = first / second;
    } else if (strcmp(op, "max") == 0) {
    result = MAX(first, second);
    } else if (strcmp(op, "min") == 0) {
        result = MIN(first, second);
    } else if (strcmp(op, "^") == 0) {
        result = powl(first, second);
    } else if (strcmp(op, "%") == 0) {
        result = first % second;
    }
    return result;
}

long eval(mpc_ast_t* ast) {
    if(strcmp(ast->tag, "expr|number|regex") == 0){
        return strtol(ast->contents, NULL, 10);
    }
    char* op;
    long result;
    long trailing;

    op = ast->children[1]->contents;
    result = eval(ast->children[2]);

    int i = 3;

    while(strstr(ast->children[i]->tag, "expr")) {
        trailing = eval(ast->children[i]);
        result = eval_op(op, result, trailing);
        i++;
    }

    if(i==3 && strcmp(op, "-") == 0) {
        return -1 * result;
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
            long result = eval(ast);
            printf("%ld\n", result);
            mpc_ast_delete(r.output);
        } else {
            mpc_err_print(r.error);
            mpc_err_delete(r.error);
        }

        free(input);
    }

    mpc_cleanup(4, Number, Operator, Expr, Wisp);

    return 0;
}
