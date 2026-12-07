#include "common.h"

static int compare_rows(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    int64_t a_abs = a->coeff < 0 ? -a->coeff : a->coeff;
    int64_t b_abs = b->coeff < 0 ? -b->coeff : b->coeff;
    if (a_abs > b_abs) {
        return -1;
    }
    if (a_abs < b_abs) {
        return 1;
    }
    if (a->coeff > b->coeff) {
        return -1;
    }
    if (a->coeff < b->coeff) {
        return 1;
    }
    return strcmp(a->ident, b->ident);
}

bool srch_rank(const Registry *registry, const Series *anchor,
               const char *method, int64_t limit, const char *group,
               RankRow *rows, int *row_count, Error *error) {
    int index;
    int count = 0;
    for (index = 0; index < registry->count; index += 1) {
        const Series *item = &registry->items[index];
        int64_t coeff;
        if (strcmp(item->ident, anchor->ident) == 0) {
            continue;
        }
        if (group != NULL && item->group != group[0]) {
            continue;
        }
        if (!dom_eligible(anchor, item)) {
            continue;
        }
        if (!met_correlate(anchor, item, method, &coeff, error)) {
            if (strcmp(error->code, "ZERO_VAR") == 0) {
                continue;
            }
            return false;
        }
        snprintf(rows[count].ident, sizeof(rows[count].ident), "%s", item->ident);
        rows[count].coeff = coeff;
        count += 1;
    }
    if (count == 0) {
        err_set(error, "EMPTY");
        return false;
    }
    qsort(rows, (size_t)count, sizeof(RankRow), compare_rows);
    if (limit < count) {
        count = (int)limit;
    }
    *row_count = count;
    return true;
}
