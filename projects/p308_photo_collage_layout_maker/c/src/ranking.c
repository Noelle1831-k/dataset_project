#include "app.h"

int area_of(const Item *item) {
    return item->w * item->h;
}

static int compare_rank(const void *a, const void *b) {
    const Item *left = *(const Item *const *)a;
    const Item *right = *(const Item *const *)b;
    int area_left = left->w * left->h;
    int area_right = right->w * right->h;
    if (area_left != area_right) {
        return area_left > area_right ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

static int compare_area(const void *a, const void *b) {
    int left = *(const int *)a;
    int right = *(const int *)b;
    if (left == right) {
        return 0;
    }
    return left < right ? -1 : 1;
}

int median_area(int *areas, int n) {
    if (n == 0) {
        return 0;
    }
    qsort(areas, (size_t)n, sizeof(int), compare_area);
    int mid = n / 2;
    if (n % 2 == 1) {
        return areas[mid];
    }
    return (areas[mid - 1] + areas[mid]) / 2;
}

int max_area(const State *st) {
    int best = 0;
    int i = 0;
    while (i < st->count) {
        int val = area_of(&st->items[i]);
        if (val > best) {
            best = val;
        }
        i += 1;
    }
    return best;
}

void ranking_handle(State *st, const Tokens *ts) {
    if (ts->n != 2) {
        printf("ERR E_SYNTAX\n");
        return;
    }
    if (!st->ready) {
        printf("ERR E_STATE\n");
        return;
    }
    int k = 0;
    if (!to_int(ts->tok[1], &k)) {
        printf("ERR E_ARG\n");
        return;
    }
    if (!in_range(k, 1, 64)) {
        printf("ERR E_ARG\n");
        return;
    }
    const Item *ranked[MAX_PHOTOS];
    int i = 0;
    while (i < st->count) {
        ranked[i] = &st->items[i];
        i += 1;
    }
    if (st->count > 1) {
        qsort(ranked, (size_t)st->count, sizeof(const Item *), compare_rank);
    }
    int top = st->count < k ? st->count : k;
    printf("TOP %d\n", top);
    i = 0;
    while (i < top) {
        printf("%s %d\n", ranked[i]->id, area_of(ranked[i]));
        i += 1;
    }
}
