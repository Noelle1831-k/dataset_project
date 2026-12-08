#include "common.h"

static int compare_filter_id(const void *left_ptr, const void *right_ptr) {
    const CoverageUnit *left = (const CoverageUnit *)left_ptr;
    const CoverageUnit *right = (const CoverageUnit *)right_ptr;
    return strcmp(left->id, right->id);
}

static int compare_rank(const void *left_ptr, const void *right_ptr) {
    const CoverageUnit *left = (const CoverageUnit *)left_ptr;
    const CoverageUnit *right = (const CoverageUnit *)right_ptr;
    if (left->bps != right->bps) {
        return left->bps > right->bps ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

bool srch_filter(const UnitVec *units, const FilterSpec *spec, UnitVec *out,
                 ErrorCode *err) {
    size_t index;
    Band filter_band = BAND_GAP;
    reg_vec_init(out);
    if (units->len == 0) {
        return true;
    }
    out->items = (CoverageUnit *)malloc(units->len * sizeof(CoverageUnit));
    if (out->items == NULL) {
        return err_fail(err, "INTERNAL");
    }
    out->cap = units->len;
    if (spec->has_band && !dom_parse_band(spec->band, &filter_band)) {
        return err_fail(err, "BAD_STATUS");
    }
    for (index = 0; index < units->len; ++index) {
        const CoverageUnit *unit = &units->items[index];
        if (unit->bps < spec->low || unit->bps > spec->high) {
            continue;
        }
        if (spec->has_band && unit->band != filter_band) {
            continue;
        }
        out->items[out->len] = *unit;
        out->len += 1;
    }
    if (out->len > 1) {
        qsort(out->items, out->len, sizeof(CoverageUnit), compare_filter_id);
    }
    return true;
}

bool srch_top_k(const UnitVec *units, int64_t count, UnitVec *out, ErrorCode *err) {
    size_t take;
    reg_vec_init(out);
    if (units->len == 0) {
        return true;
    }
    if (!reg_vec_copy(out, units, err)) {
        return false;
    }
    qsort(out->items, out->len, sizeof(CoverageUnit), compare_rank);
    take = (size_t)count;
    if (take < out->len) {
        out->len = take;
    }
    return true;
}
