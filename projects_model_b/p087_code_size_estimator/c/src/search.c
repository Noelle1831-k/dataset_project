#include "common.h"

#include <stdlib.h>
#include <string.h>

static SortKey sort_context = SORT_LOC;
static bool desc_context = true;

bool srch_parse_sort(const char *raw, SortKey *key) {
    if (strcmp(raw, "loc") == 0) {
        *key = SORT_LOC;
    } else if (strcmp(raw, "total") == 0) {
        *key = SORT_TOTAL;
    } else if (strcmp(raw, "density") == 0) {
        *key = SORT_DENSITY;
    } else if (strcmp(raw, "deps") == 0) {
        *key = SORT_DEPS;
    } else if (strcmp(raw, "id") == 0) {
        *key = SORT_ID;
    } else {
        return false;
    }
    return true;
}

bool srch_parse_desc(const char *raw, bool *descending) {
    if (strcmp(raw, "asc") == 0) {
        *descending = false;
    } else if (strcmp(raw, "desc") == 0) {
        *descending = true;
    } else {
        return false;
    }
    return true;
}

static int64_t sort_metric(const Module *module, SortKey key) {
    if (key == SORT_TOTAL) {
        return dom_total(module);
    }
    if (key == SORT_DENSITY) {
        return dom_density(module);
    }
    if (key == SORT_DEPS) {
        return module->deps;
    }
    return module->loc;
}

static int compare_modules(const void *left_raw, const void *right_raw) {
    const Module *left = (const Module *)left_raw;
    const Module *right = (const Module *)right_raw;
    if (sort_context == SORT_ID) {
        const int order = strcmp(left->id, right->id);
        return desc_context ? -order : order;
    }
    const int64_t a = sort_metric(left, sort_context);
    const int64_t b = sort_metric(right, sort_context);
    if (a != b) {
        const int order = a < b ? -1 : 1;
        return desc_context ? -order : order;
    }
    return strcmp(left->id, right->id);
}

static bool matches(const Module *module, const Query *query) {
    if (strcmp(query->lang, "ANY") != 0 &&
        strcmp(module->lang, query->lang) != 0) {
        return false;
    }
    return query->min_loc <= module->loc && module->loc <= query->max_loc;
}

size_t srch_select(const Registry *reg, const Query *query,
                   Module *shown, size_t capacity, size_t *shown_count) {
    Module found[MODULE_CAPACITY];
    size_t matched = 0;
    for (size_t index = 0; index < reg_count(reg); index += 1) {
        const Module *module = reg_at(reg, index);
        if (module != NULL && matches(module, query)) {
            found[matched] = *module;
            matched += 1;
        }
    }
    sort_context = query->sort;
    desc_context = query->descending;
    qsort(found, matched, sizeof(found[0]), compare_modules);
    size_t keep = matched;
    if ((size_t)query->limit < keep) {
        keep = (size_t)query->limit;
    }
    if (keep > capacity) {
        keep = capacity;
    }
    for (size_t index = 0; index < keep; index += 1) {
        shown[index] = found[index];
    }
    *shown_count = keep;
    return matched;
}
