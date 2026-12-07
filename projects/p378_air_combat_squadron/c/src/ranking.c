#include "app.h"

#define DEFAULT_K 3
#define MAX_K 50

static int rank_compare(const void *left, const void *right) {
    const Plane *a = *(Plane *const *)left;
    const Plane *b = *(Plane *const *)right;
    int pa = plane_power(a);
    int pb = plane_power(b);
    if (pa != pb) {
        return pa > pb ? -1 : 1;
    }
    if (a->speed != b->speed) {
        return a->speed > b->speed ? -1 : 1;
    }
    return strcmp(a->pid, b->pid);
}

int cmd_rank(Squadron *sq, char tokens[MAX_TOKENS][TOKEN_LEN], int n) {
    if (!sq->active) {
        printf("ERR NO_INIT\n");
        return 0;
    }
    int k = DEFAULT_K;
    if (n == 2) {
        if (!parse_int(tokens[1], 1, MAX_K, &k)) {
            printf("ERR ARG\n");
            return 0;
        }
    } else if (n != 1) {
        printf("ERR ARG\n");
        return 0;
    }
    Plane *list[MAX_PLANES];
    int count = squadron_collect(sq, list);
    qsort(list, (size_t)count, sizeof(Plane *), rank_compare);
    int chosen = count;
    if (k < chosen) {
        chosen = k;
    }
    printf("OK RANK %d\n", chosen);
    for (int i = 0; i < chosen; i++) {
        printf("%s %d\n", list[i]->pid, plane_power(list[i]));
    }
    return 0;
}
