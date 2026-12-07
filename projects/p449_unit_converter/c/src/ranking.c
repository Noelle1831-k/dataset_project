#include "app.h"

int dim_rank(const char *dim) {
    int i = 0;
    while (i < 5) {
        if (strcmp(dim, DIM_TABLE[i]) == 0) {
            return i;
        }
        i += 1;
    }
    return 99;
}

int unit_compare(const Unit *left, const Unit *right) {
    int ra = dim_rank(left->dim);
    int rb = dim_rank(right->dim);
    if (ra != rb) {
        return ra < rb ? -1 : 1;
    }
    if (left->factor != right->factor) {
        return left->factor < right->factor ? -1 : 1;
    }
    int cmp = strcmp(left->name, right->name);
    if (cmp == 0) {
        return 0;
    }
    return cmp < 0 ? -1 : 1;
}

void sort_units(Unit *arr, int n) {
    int i = 1;
    while (i < n) {
        Unit cur = arr[i];
        int j = i - 1;
        while (j >= 0 && unit_compare(&arr[j], &cur) > 0) {
            arr[j + 1] = arr[j];
            j -= 1;
        }
        arr[j + 1] = cur;
        i += 1;
    }
}

long long scaled_div(long long num, long long den, bool *ok) {
    if (den <= 0) {
        *ok = false;
        return 0;
    }
    *ok = true;
    if (num >= 0) {
        return num / den;
    }
    return -((-num) / den);
}

void unit_extremes(const Unit *arr, int n, long long *low, long long *high) {
    if (n <= 0) {
        *low = 0;
        *high = 0;
        return;
    }
    long long lo = arr[0].factor;
    long long hi = arr[0].factor;
    int i = 1;
    while (i < n) {
        if (arr[i].factor < lo) {
            lo = arr[i].factor;
        } else if (arr[i].factor > hi) {
            hi = arr[i].factor;
        }
        i += 1;
    }
    *low = lo;
    *high = hi;
}
