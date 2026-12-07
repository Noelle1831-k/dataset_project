#include "common.h"

typedef enum {
    FIELD_ID = 0,
    FIELD_MINUTES,
    FIELD_CATEGORY
} SortField;

static int number_sign(int64_t left, int64_t right) {
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static int activity_compare(const Activity *left, const Activity *right,
                            SortField field, int direction) {
    if (field == FIELD_MINUTES) {
        int primary = number_sign(left->minutes, right->minutes);
        if (primary != 0) {
            return direction * primary;
        }
        return dom_compare_text(left->ident, right->ident);
    }
    if (field == FIELD_CATEGORY) {
        int primary = dom_compare_text(left->category, right->category);
        if (primary != 0) {
            return direction * primary;
        }
        return dom_compare_text(left->ident, right->ident);
    }
    return direction * dom_compare_text(left->ident, right->ident);
}

static void merge_range(Activity *items, Activity *temp, size_t low,
                        size_t middle, size_t high, SortField field, int direction) {
    size_t left = low;
    size_t right = middle;
    size_t write = low;
    while (left < middle && right < high) {
        if (activity_compare(&items[left], &items[right], field, direction) <= 0) {
            temp[write] = items[left];
            left += 1;
        } else {
            temp[write] = items[right];
            right += 1;
        }
        write += 1;
    }
    while (left < middle) {
        temp[write] = items[left];
        left += 1;
        write += 1;
    }
    while (right < high) {
        temp[write] = items[right];
        right += 1;
        write += 1;
    }
    for (size_t index = low; index < high; ++index) {
        items[index] = temp[index];
    }
}

static void merge_sort(Activity *items, Activity *temp, size_t low, size_t high,
                       SortField field, int direction) {
    if (high - low <= 1) {
        return;
    }
    size_t middle = low + (high - low) / 2;
    merge_sort(items, temp, low, middle, field, direction);
    merge_sort(items, temp, middle, high, field, direction);
    merge_range(items, temp, low, middle, high, field, direction);
}

static StatusCode parse_field(const char *field, SortField *value) {
    if (strcmp(field, "id") == 0) {
        *value = FIELD_ID;
    } else if (strcmp(field, "minutes") == 0) {
        *value = FIELD_MINUTES;
    } else if (strcmp(field, "category") == 0) {
        *value = FIELD_CATEGORY;
    } else {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode srch_query(const Registry *registry, const char *category, int64_t low,
                      int64_t high, const char *field, const char *order,
                      size_t limit, Activity **rows, size_t *matched, size_t *returned) {
    SortField sort_field;
    StatusCode status = parse_field(field, &sort_field);
    if (status != ST_OK) {
        return status;
    }
    if (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) {
        return ST_BAD_ARG;
    }
    Activity *selected = NULL;
    if (registry->count > 0) {
        selected = (Activity *)malloc(registry->count * sizeof(Activity));
        if (selected == NULL) {
            return ST_LIMIT;
        }
    }
    size_t count = 0;
    for (size_t index = 0; index < registry->count; ++index) {
        const Activity *activity = &registry->items[index];
        if (category != NULL && strcmp(activity->category, category) != 0) {
            continue;
        }
        if (activity->minutes < low || activity->minutes > high) {
            continue;
        }
        selected[count] = *activity;
        count += 1;
    }
    if (count > 1) {
        Activity *temp = (Activity *)malloc(count * sizeof(Activity));
        if (temp == NULL) {
            free(selected);
            return ST_LIMIT;
        }
        merge_sort(selected, temp, 0, count, sort_field, dom_direction(order));
        free(temp);
    }
    *rows = selected;
    *matched = count;
    *returned = limit < count ? limit : count;
    return ST_OK;
}

static int category_compare(const void *left_ptr, const void *right_ptr) {
    const CategoryRow *left = (const CategoryRow *)left_ptr;
    const CategoryRow *right = (const CategoryRow *)right_ptr;
    if (left->total != right->total) {
        return left->total > right->total ? -1 : 1;
    }
    return dom_compare_text(left->category, right->category);
}

StatusCode srch_aggregate(const Activity *entries, size_t count, CategoryRow **rows,
                          size_t *row_count) {
    *rows = NULL;
    *row_count = 0;
    if (count == 0) {
        return ST_OK;
    }
    CategoryRow *groups = (CategoryRow *)calloc(count, sizeof(CategoryRow));
    if (groups == NULL) {
        return ST_LIMIT;
    }
    size_t used = 0;
    for (size_t index = 0; index < count; ++index) {
        size_t found = used;
        for (size_t check = 0; check < used; ++check) {
            if (strcmp(groups[check].category, entries[index].category) == 0) {
                found = check;
                break;
            }
        }
        if (found == used) {
            strcpy(groups[used].category, entries[index].category);
            groups[used].total = 0;
            groups[used].count = 0;
            used += 1;
        }
        groups[found].total += entries[index].minutes;
        groups[found].count += 1;
    }
    qsort(groups, used, sizeof(CategoryRow), category_compare);
    *rows = groups;
    *row_count = used;
    return ST_OK;
}

void srch_free(Activity *rows) {
    free(rows);
}
