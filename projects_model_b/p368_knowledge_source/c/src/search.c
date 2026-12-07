#include "common.h"

static const char *srch_sort_field = "id";
static const char *srch_order = "asc";

static int srch_compare(const void *left_ptr, const void *right_ptr) {
    const DomSource *left = *(DomSource *const *)left_ptr;
    const DomSource *right = *(DomSource *const *)right_ptr;
    int result = 0;
    int numeric = strcmp(srch_sort_field, "pages") == 0 || strcmp(srch_sort_field, "quality") == 0;
    if (numeric) {
        int64_t first = strcmp(srch_sort_field, "pages") == 0 ? left->pages : left->quality;
        int64_t second = strcmp(srch_sort_field, "pages") == 0 ? right->pages : right->quality;
        if (first != second) {
            result = first < second ? -1 : 1;
        }
    } else if (strcmp(srch_sort_field, "title") == 0) {
        result = dom_compare_ci(left->title, right->title);
    } else if (strcmp(srch_sort_field, "category") == 0) {
        result = dom_compare_ci(left->category, right->category);
    } else {
        result = dom_compare_ci(left->id, right->id);
    }
    if (result != 0) {
        return strcmp(srch_order, "asc") == 0 ? result : -result;
    }
    if (strcmp(srch_sort_field, "id") == 0) {
        return 0;
    }
    return dom_compare_ci(left->id, right->id);
}

StatusCode srch_search(const Registry *registry, const SearchFilter *filter, const char *sort_field,
                       const char *order, int64_t limit, DomSource ***out, int *out_count) {
    DomSource **selected = NULL;
    int index = 0;
    int count = 0;
    if (registry->count == 0) {
        *out = NULL;
        *out_count = 0;
        return ST_OK;
    }
    selected = (DomSource **)malloc(sizeof(DomSource *) * (size_t)registry->count);
    if (selected == NULL) {
        return ST_DOMAIN;
    }
    for (index = 0; index < registry->count; index += 1) {
        DomSource *source = &registry->items[index];
        if (filter->has_category && dom_compare_ci(source->category, filter->category) != 0) {
            continue;
        }
        if (filter->has_min_quality && source->quality < filter->min_quality) {
            continue;
        }
        if (filter->has_max_pages && source->pages > filter->max_pages) {
            continue;
        }
        selected[count] = source;
        count += 1;
    }
    srch_sort_field = sort_field;
    srch_order = order;
    qsort(selected, (size_t)count, sizeof(DomSource *), srch_compare);
    srch_sort_field = "id";
    srch_order = "asc";
    if (limit >= 1 && (int64_t)count > limit) {
        count = (int)limit;
    }
    *out = selected;
    *out_count = count;
    return ST_OK;
}
