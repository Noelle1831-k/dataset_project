#include "app.h"

int rank_compare(const Lesion *a, const Lesion *b) {
    if (a->sev_bp != b->sev_bp) {
        return a->sev_bp > b->sev_bp ? -1 : 1;
    }
    if (a->area != b->area) {
        return a->area > b->area ? -1 : 1;
    }
    return strcmp(a->lid, b->lid);
}

void rank_sort(Lesion **items, int n) {
    int i = 0;
    while (i < n) {
        int j = i + 1;
        while (j < n) {
            if (rank_compare(items[j], items[i]) < 0) {
                Lesion *tmp = items[j];
                items[j] = items[i];
                items[i] = tmp;
            }
            j += 1;
        }
        i += 1;
    }
}

int cmd_rank(Store *store, char toks[][TOKEN_MAX], int nargs) {
    Lesion *refs[MAX_LESIONS];
    int k = 0;
    int total = 0;
    int limit = 0;
    int i = 0;
    if (!parse_rank_args(toks, nargs, &k)) {
        printf("ERR ARG\n");
        return 1;
    }
    total = all_lesions(store, refs, MAX_LESIONS);
    if (total == 0) {
        printf("RANK EMPTY\n");
        return 0;
    }
    rank_sort(refs, total);
    limit = k < total ? k : total;
    i = 0;
    while (i < limit) {
        printf("RANK %d %s %s %d\n", i + 1, refs[i]->lid, refs[i]->sid, refs[i]->sev_bp);
        i += 1;
    }
    return 0;
}

const char *worst_tier(Lesion **items, int n) {
    Lesion *copy[MAX_LESIONS];
    int i = 0;
    if (n <= 0) {
        return "MINIMAL";
    }
    while (i < n) {
        copy[i] = items[i];
        i += 1;
    }
    rank_sort(copy, n);
    return tier_of(copy[0]->sev_bp);
}

int average_area(Lesion **items, int n) {
    long long total = 0;
    int i = 0;
    if (n <= 0) {
        return 0;
    }
    while (i < n) {
        total += items[i]->area;
        i += 1;
    }
    return (int)(total / (long long)n);
}
