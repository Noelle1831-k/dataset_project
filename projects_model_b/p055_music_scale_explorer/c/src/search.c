#include "common.h"

static const char *const SORT_FIELDS[] = {
    "id", "name", "rating", "span", "degrees", "unique"
};

const char *const *srch_sort_fields(int *count) {
    *count = (int)(sizeof(SORT_FIELDS) / sizeof(SORT_FIELDS[0]));
    return SORT_FIELDS;
}

static int64_t numeric_field(const Scale *scale, const char *field) {
    if (strcmp(field, "rating") == 0) {
        return scale->rating;
    }
    if (strcmp(field, "span") == 0) {
        return dom_span(scale);
    }
    if (strcmp(field, "degrees") == 0) {
        return dom_degrees(scale);
    }
    return dom_unique_count(scale);
}

static int compare_scales(const Scale *left, const Scale *right,
                          const char *field, bool descending) {
    if (strcmp(field, "id") == 0) {
        int order = strcmp(left->id, right->id);
        if (order == 0) {
            return 0;
        }
        order = order < 0 ? -1 : 1;
        return descending ? -order : order;
    }
    if (strcmp(field, "name") == 0) {
        int order = strcmp(left->name, right->name);
        if (order != 0) {
            order = order < 0 ? -1 : 1;
            return descending ? -order : order;
        }
    } else {
        int64_t a = numeric_field(left, field);
        int64_t b = numeric_field(right, field);
        if (a != b) {
            int order = a < b ? -1 : 1;
            return descending ? -order : order;
        }
    }
    int order = strcmp(left->id, right->id);
    if (order == 0) {
        return 0;
    }
    return order < 0 ? -1 : 1;
}

StatusCode srch_filter(const Registry *registry,
                       const SearchCriteria *criteria,
                       const char *sort_field, bool descending, int limit,
                       FilterResult *out) {
    out->matched = 0;
    out->row_count = 0;
    for (int index = 0; index < registry->count; index++) {
        const Scale *scale = &registry->items[index];
        if (criteria->has_root && scale->root != criteria->root) {
            continue;
        }
        if (dom_degrees(scale) < criteria->min_deg) {
            continue;
        }
        if (dom_degrees(scale) > criteria->max_deg) {
            continue;
        }
        if (scale->rating < criteria->min_rating) {
            continue;
        }
        if (scale->rating > criteria->max_rating) {
            continue;
        }
        dom_copy_scale(&out->rows[out->row_count], scale);
        out->row_count++;
    }
    out->matched = out->row_count;
    for (int index = 1; index < out->row_count; index++) {
        Scale key;
        dom_copy_scale(&key, &out->rows[index]);
        int position = index - 1;
        while (position >= 0 &&
               compare_scales(&out->rows[position], &key, sort_field,
                              descending) > 0) {
            dom_copy_scale(&out->rows[position + 1], &out->rows[position]);
            position--;
        }
        dom_copy_scale(&out->rows[position + 1], &key);
    }
    if (limit > 0 && out->row_count > limit) {
        out->row_count = limit;
    }
    return ST_OK;
}

const Scale *srch_top(const Registry *registry) {
    if (registry->count == 0) {
        return NULL;
    }
    const Scale *best = &registry->items[0];
    for (int index = 1; index < registry->count; index++) {
        const Scale *scale = &registry->items[index];
        if (scale->rating > best->rating) {
            best = scale;
        } else if (scale->rating == best->rating &&
                   strcmp(scale->id, best->id) < 0) {
            best = scale;
        }
    }
    return best;
}
