#include "app.h"

static int cmp_rows(const void *pa, const void *pb) {
    const Row *a = (const Row *)pa;
    const Row *b = (const Row *)pb;
    if (a->spend != b->spend) {
        if (a->spend > b->spend) {
            return -1;
        }
        return 1;
    }
    return strcmp(a->name, b->name);
}

void rank_sort(Row *rows, int n) {
    qsort(rows, (size_t)n, sizeof(Row), cmp_rows);
}

int rank_top(Row *rows, int n, int k) {
    rank_sort(rows, n);
    if (k <= 0) {
        return 0;
    }
    if (k < n) {
        return k;
    }
    return n;
}

int rank_best(Row *rows, int n) {
    if (n <= 0) {
        return -1;
    }
    int best = 0;
    int i = 1;
    while (i < n) {
        if (rows[i].spend > rows[best].spend) {
            best = i;
        } else if (rows[i].spend == rows[best].spend &&
                   strcmp(rows[i].name, rows[best].name) < 0) {
            best = i;
        }
        i++;
    }
    return best;
}
