#include "common.h"

static const char *rank_field = "score";

static int64_t rank_value(const Hero *hero, const char *field) {
    if (strcmp(field, "gold") == 0) {
        return hero->gold;
    }
    if (strcmp(field, "hp") == 0) {
        return hero->hp;
    }
    return hero->score;
}

static int id_cmp(const void *left, const void *right) {
    const Hero *a = (const Hero *)left;
    const Hero *b = (const Hero *)right;
    return strcmp(a->id, b->id);
}

static int rank_cmp(const void *left, const void *right) {
    const Hero *a = (const Hero *)left;
    const Hero *b = (const Hero *)right;
    int64_t av = rank_value(a, rank_field);
    int64_t bv = rank_value(b, rank_field);
    if (av != bv) {
        return av > bv ? -1 : 1;
    }
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

size_t srch_matching(const Hero *heroes, size_t n, const char *cls,
                     int use_status, LifeStatus status, int use_min,
                     int64_t min_score, int use_max, int64_t max_hp,
                     Hero *out) {
    size_t count = 0;
    for (size_t i = 0; i < n; i += 1) {
        const Hero *hero = &heroes[i];
        if (cls != NULL && strcmp(hero->cls, cls) != 0) {
            continue;
        }
        if (use_status && hero->status != status) {
            continue;
        }
        if (use_min && hero->score < min_score) {
            continue;
        }
        if (use_max && hero->hp > max_hp) {
            continue;
        }
        out[count] = *hero;
        count += 1;
    }
    qsort(out, count, sizeof(Hero), id_cmp);
    return count;
}

size_t srch_leaderboard(const Hero *heroes, size_t n, int64_t top,
                        const char *field, Hero *out) {
    Hero copy[MAX_HEROES];
    memcpy(copy, heroes, n * sizeof(Hero));
    rank_field = field;
    qsort(copy, n, sizeof(Hero), rank_cmp);
    size_t take = n;
    if (top < (int64_t)take) {
        take = (size_t)top;
    }
    memcpy(out, copy, take * sizeof(Hero));
    return take;
}
