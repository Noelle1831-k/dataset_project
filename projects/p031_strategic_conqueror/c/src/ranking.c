#include "app.h"

int compare_power(const Territory *left, const Territory *right) {
    if (left->power > right->power) {
        return 1;
    }
    if (left->power < right->power) {
        return -1;
    }
    return 0;
}

static int cmp_rank(const void *a, const void *b) {
    Territory *const *pa = (Territory *const *)a;
    Territory *const *pb = (Territory *const *)b;
    int c = compare_power(*pa, *pb);
    if (c != 0) {
        return -c;
    }
    return strcmp((*pa)->id, (*pb)->id);
}

int top_territories(World *w, Territory **out, int limit) {
    Territory *all[MAX_TERRITORIES];
    int n = w_sorted(w, all);
    int i = 0;
    while (i < n) {
        out[i] = all[i];
        i += 1;
    }
    qsort(out, (size_t)n, sizeof(Territory *), cmp_rank);
    if (n > limit) {
        return limit;
    }
    return n;
}

int strongest_owner(World *w, char *owner) {
    char names[MAX_TERRITORIES][NAME_LEN];
    int n = w_owners(w, names);
    char best[NAME_LEN];
    best[0] = '\0';
    int best_total = 0;
    int k = 0;
    while (k < n) {
        int total = 0;
        int i = 0;
        while (i < w->count) {
            if (strcmp(w->items[i].owner, names[k]) == 0) {
                total += w->items[i].power;
            }
            i += 1;
        }
        if (best[0] == '\0' || total > best_total) {
            strncpy(best, names[k], NAME_LEN - 1);
            best[NAME_LEN - 1] = '\0';
            best_total = total;
        }
        k += 1;
    }
    strncpy(owner, best, NAME_LEN - 1);
    owner[NAME_LEN - 1] = '\0';
    return best_total;
}
