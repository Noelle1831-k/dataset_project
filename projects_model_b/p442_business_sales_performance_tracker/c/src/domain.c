#include "common.h"

StatusCode dom_build(const char *id, const char *rep, const char *region,
                     int64_t amount, Sale *out) {
    if (amount < 0 || amount > AMOUNT_MAX) return ST_BAD_ARG;
    memset(out, 0, sizeof(*out));
    strcpy(out->id, id);
    strcpy(out->rep, rep);
    strcpy(out->region, region);
    out->amount = amount;
    out->closed = 0;
    return ST_OK;
}

void dom_close(Sale *sale) {
    sale->closed = 1;
}

int dom_goal_ok(int64_t target) {
    return target >= 1 && target <= AMOUNT_MAX;
}

static int compare_amounts(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

int64_t dom_median(int64_t *values, size_t count) {
    if (count == 0) return 0;
    qsort(values, count, sizeof(int64_t), compare_amounts);
    if (count % 2 == 1) return values[count / 2];
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

const char *dom_status(const Sale *sale) {
    return sale->closed ? "CLOSED" : "OPEN";
}
