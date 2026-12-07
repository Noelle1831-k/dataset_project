#include "common.h"

bool srch_match(const Record *record, const SearchOptions *options) {
    int64_t score = dom_score(record);
    if (options->has_risk && strcmp(dom_risk(record), options->risk) != 0) {
        return false;
    }
    if (options->has_min && score < options->min_score) return false;
    if (options->has_max && score > options->max_score) return false;
    return true;
}

static int srch_order(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    int64_t left_score = dom_score(a);
    int64_t right_score = dom_score(b);
    if (left_score < right_score) return 1;
    if (left_score > right_score) return -1;
    return strcmp(a->ident, b->ident);
}

Record *srch_select(const Record *records, size_t count,
                    const SearchOptions *options, size_t *out_count) {
    *out_count = 0;
    if (count == 0) return NULL;
    Record *candidates = (Record *)malloc(count * sizeof(Record));
    if (candidates == NULL) return NULL;
    size_t kept = 0;
    for (size_t index = 0; index < count; ++index) {
        if (srch_match(&records[index], options)) {
            candidates[kept] = records[index];
            kept += 1;
        }
    }
    if (kept == 0) {
        free(candidates);
        return NULL;
    }
    qsort(candidates, kept, sizeof(Record), srch_order);
    if (options->top > 0 && (size_t)options->top < kept) {
        kept = (size_t)options->top;
    }
    *out_count = kept;
    return candidates;
}
