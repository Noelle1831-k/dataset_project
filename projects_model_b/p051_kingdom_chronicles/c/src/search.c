#include "common.h"

static int srch_field = 0;

static int srch_compare(const void *left, const void *right) {
    const Kingdom *a = *(const Kingdom *const *)left;
    const Kingdom *b = *(const Kingdom *const *)right;
    int64_t left_key = srch_key_value(a, srch_field);
    int64_t right_key = srch_key_value(b, srch_field);
    if (left_key != right_key) {
        return left_key > right_key ? -1 : 1;
    }
    return strcmp(a->kid, b->kid);
}

int64_t srch_key_value(const Kingdom *kingdom, int field) {
    if (field == 0) {
        return dom_score(kingdom);
    }
    if (field == 1) {
        return kingdom->troops;
    }
    if (field == 2) {
        return kingdom->gold;
    }
    return 0;
}

StatusCode srch_leaderboard(Registry *registry, int field, int64_t k, int64_t low, int64_t high) {
    if (registry->size == 0) {
        return ST_EMPTY;
    }
    Kingdom **pool = (Kingdom **)malloc(registry->size * sizeof(Kingdom *));
    if (pool == NULL) {
        return ST_LIMIT;
    }
    size_t count = 0;
    for (size_t index = 0; index < registry->size; index += 1) {
        Kingdom *kingdom = &registry->items[index];
        int64_t value = srch_key_value(kingdom, field);
        if (value >= low && value <= high) {
            pool[count] = kingdom;
            count += 1;
        }
    }
    if (count == 0) {
        free(pool);
        return ST_EMPTY;
    }
    srch_field = field;
    qsort(pool, count, sizeof(Kingdom *), srch_compare);
    size_t take = (size_t)k;
    if (take > count) {
        take = count;
    }
    for (size_t pos = 0; pos < take; pos += 1) {
        Kingdom *kingdom = pool[pos];
        printf("RANK %zu %s %s %" PRId64 "\n", pos + 1, kingdom->kid, kingdom->house,
               srch_key_value(kingdom, field));
    }
    printf("END RANK count=%zu\n", take);
    free(pool);
    return ST_OK;
}
