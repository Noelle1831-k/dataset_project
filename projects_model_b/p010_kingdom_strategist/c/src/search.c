#include "common.h"

bool srch_parse_sort(const char *text, SrchSort *sort_out) {
    if (strcmp(text, "score") == 0) {
        *sort_out = SRCH_SORT_SCORE;
        return true;
    }
    if (strcmp(text, "troops") == 0) {
        *sort_out = SRCH_SORT_TROOPS;
        return true;
    }
    if (strcmp(text, "id") == 0) {
        *sort_out = SRCH_SORT_ID;
        return true;
    }
    return false;
}

size_t srch_active_count(const RegContext *reg) {
    size_t active = 0;
    for (size_t index = 0; index < reg->count; ++index) {
        if (reg->items[index].status == DOM_STATUS_ACTIVE) {
            active += 1;
        }
    }
    return active;
}

DomKingdom **srch_collect_active(const RegContext *reg, size_t *count_out) {
    DomKingdom **rows =
        (DomKingdom **)lex_malloc(reg->count * sizeof(DomKingdom *));
    size_t count = 0;
    for (size_t index = 0; index < reg->count; ++index) {
        if (reg->items[index].status == DOM_STATUS_ACTIVE) {
            rows[count] = (DomKingdom *)&reg->items[index];
            count += 1;
        }
    }
    *count_out = count;
    return rows;
}

static int srch_compare_score(const void *left, const void *right) {
    const DomKingdom *a = *(const DomKingdom *const *)left;
    const DomKingdom *b = *(const DomKingdom *const *)right;
    const int64_t score_a = dom_score(a);
    const int64_t score_b = dom_score(b);
    if (score_a != score_b) {
        return score_a > score_b ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int srch_compare_troops(const void *left, const void *right) {
    const DomKingdom *a = *(const DomKingdom *const *)left;
    const DomKingdom *b = *(const DomKingdom *const *)right;
    if (a->troops != b->troops) {
        return a->troops > b->troops ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int srch_compare_id(const void *left, const void *right) {
    const DomKingdom *a = *(const DomKingdom *const *)left;
    const DomKingdom *b = *(const DomKingdom *const *)right;
    return strcmp(a->id, b->id);
}

void srch_sort_rows(DomKingdom **rows, size_t count, SrchSort sort) {
    int (*compare)(const void *, const void *) = srch_compare_score;
    if (sort == SRCH_SORT_TROOPS) {
        compare = srch_compare_troops;
    } else if (sort == SRCH_SORT_ID) {
        compare = srch_compare_id;
    }
    qsort(rows, count, sizeof(DomKingdom *), compare);
}

size_t srch_leaderboard(const RegContext *reg, SrchSort sort, int64_t limit,
                        DomKingdom ***rows_out) {
    size_t total = 0;
    DomKingdom **rows = srch_collect_active(reg, &total);
    if (rows == NULL) {
        *rows_out = NULL;
        return 0;
    }
    srch_sort_rows(rows, total, sort);
    size_t keep = total;
    if (limit >= 0 && (size_t)limit < keep) {
        keep = (size_t)limit;
    }
    if (keep == 0) {
        free(rows);
        *rows_out = NULL;
        return total;
    }
    DomKingdom **kept = (DomKingdom **)lex_malloc(keep * sizeof(DomKingdom *));
    for (size_t index = 0; index < keep; ++index) {
        kept[index] = rows[index];
    }
    free(rows);
    *rows_out = kept;
    return total;
}
