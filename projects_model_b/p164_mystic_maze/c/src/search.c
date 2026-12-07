#include "common.h"

static int hero_compare(const void *lhs, const void *rhs) {
    const Hero *left = (const Hero *)lhs;
    const Hero *right = (const Hero *)rhs;
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    if (left->kills != right->kills) {
        return left->kills > right->kills ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

bool srch_matches(const Hero *hero, const char *kind, int64_t min_score) {
    if (hero->score < min_score) {
        return false;
    }
    if (strcmp(kind, "active") == 0) {
        return hero->fallen == 0;
    }
    if (strcmp(kind, "fallen") == 0) {
        return hero->fallen != 0;
    }
    return true;
}

int srch_order(const Hero *src, int n, Hero *out) {
    for (int i = 0; i < n; i++) {
        out[i] = src[i];
    }
    qsort(out, (size_t)n, sizeof(Hero), hero_compare);
    return n;
}

int srch_filter(const Hero *src, int n, const char *kind, int64_t min_score, Hero *out) {
    int total = 0;
    for (int i = 0; i < n; i++) {
        if (srch_matches(&src[i], kind, min_score)) {
            out[total] = src[i];
            total++;
        }
    }
    qsort(out, (size_t)total, sizeof(Hero), hero_compare);
    return total;
}

int srch_top_k(const Hero *src, int n, size_t limit, Hero *out) {
    int total = srch_order(src, n, out);
    if ((size_t)total > limit) {
        total = (int)limit;
    }
    return total;
}
