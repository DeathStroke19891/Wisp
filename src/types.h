#ifndef TYPES_H
#define TYPES_H

#define MAX(x, y) (((x) >= (y)) ? (x) : (y))
#define MIN(x, y) (((x) > (y)) ? (y) : (x))

enum { LVAL_NUM, LVAL_ERR };
enum { LVAL_NUM_INT, LVAL_NUM_DEC };
enum { LERR_DIV_ZERO, LERR_BAD_OP, LERR_BAD_NUM };

typedef struct {
    int type;
    union {
        long integer;
        double decimal;
    } value;
} Number;

typedef struct {
    int type;
    union {
        Number num;
        int err;
    } value;
} lval;

static inline int lval_is_dec(lval v) {
    return v.type == LVAL_NUM && v.value.num.type == LVAL_NUM_DEC;
}

static inline double lval_as_double(lval v) {
    if (v.value.num.type == LVAL_NUM_DEC)
        return v.value.num.value.decimal;
    else
        return (double)v.value.num.value.integer;
}

static inline long lval_as_long(lval v) {
    if (v.value.num.type == LVAL_NUM_INT)
        return v.value.num.value.integer;
    else
        return (long)v.value.num.value.decimal;
}

lval lval_int(long x);
lval lval_dec(double x);
lval lval_err(int x);

#define lval_num(x) _Generic((x), \
    int: lval_int, \
    long: lval_int, \
    double: lval_dec \
)(x)

void lval_print(lval v);
void lval_println(lval v);

#endif
