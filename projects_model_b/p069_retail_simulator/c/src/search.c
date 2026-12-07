#include "common.h"

static int sort_mode = 0;

static int compare_filter_rows(const void *left_ptr, const void *right_ptr) {
    const Product *left = *(Product *const *)left_ptr;
    const Product *right = *(Product *const *)right_ptr;
    if (sort_mode == 1 && left->price != right->price) {
        return left->price < right->price ? -1 : 1;
    }
    if (sort_mode == 2 && left->stock != right->stock) {
        return left->stock > right->stock ? -1 : 1;
    }
    if (sort_mode == 3 && left->sold != right->sold) {
        return left->sold > right->sold ? -1 : 1;
    }
    if (sort_mode == 4 && left->margin != right->margin) {
        return left->margin > right->margin ? -1 : 1;
    }
    return strcmp(left->sku, right->sku);
}

static int compare_top_rows(const void *left_ptr, const void *right_ptr) {
    const Product *left = *(Product *const *)left_ptr;
    const Product *right = *(Product *const *)right_ptr;
    if (left->margin != right->margin) {
        return left->margin > right->margin ? -1 : 1;
    }
    if (left->revenue != right->revenue) {
        return left->revenue > right->revenue ? -1 : 1;
    }
    return strcmp(left->sku, right->sku);
}

static const char *number_field(const Command *command, const char *key,
                                int64_t fallback, int64_t *value) {
    const char *text = lex_get(command, key);
    if (text == NULL) {
        *value = fallback;
        return NULL;
    }
    return lex_nonnegative(text, value);
}

StatusCode srch_parse_filter(const Command *command, FilterCriteria *criteria) {
    const char *keys[] = {"min_price", "max_price", "min_stock",
                          "max_stock", "sort", "limit"};
    const char *error = lex_allow_only(command, keys, 6);
    if (error != NULL) {
        return ST_SYNTAX;
    }
    const char *sort = lex_get(command, "sort");
    memset(criteria, 0, sizeof(*criteria));
    error = number_field(command, "min_price", 0, &criteria->min_price);
    if (error == NULL) {
        error = number_field(command, "max_price", INT64_C(1000000000000000),
                             &criteria->max_price);
    }
    if (error == NULL) {
        error = number_field(command, "min_stock", 0, &criteria->min_stock);
    }
    if (error == NULL) {
        error = number_field(command, "max_stock", INT64_C(1000000000000000),
                             &criteria->max_stock);
    }
    if (error == NULL) {
        error = number_field(command, "limit", 10, &criteria->limit);
    }
    if (error != NULL) {
        return ST_BAD_ARG;
    }
    if (criteria->min_price > criteria->max_price ||
        criteria->min_stock > criteria->max_stock) {
        return ST_RANGE;
    }
    if (sort == NULL) {
        strcpy(criteria->sort, "sku");
    } else {
        size_t length = strlen(sort);
        if (length >= sizeof(criteria->sort)) {
            return ST_BAD_ARG;
        }
        for (size_t index = 0; index < length; ++index) {
            criteria->sort[index] = (char)tolower((unsigned char)sort[index]);
        }
        criteria->sort[length] = '\0';
    }
    if (strcmp(criteria->sort, "sku") == 0) {
        sort_mode = 0;
    } else if (strcmp(criteria->sort, "price") == 0) {
        sort_mode = 1;
    } else if (strcmp(criteria->sort, "stock") == 0) {
        sort_mode = 2;
    } else if (strcmp(criteria->sort, "sold") == 0) {
        sort_mode = 3;
    } else if (strcmp(criteria->sort, "margin") == 0) {
        sort_mode = 4;
    } else {
        return ST_BAD_ARG;
    }
    if (criteria->limit < 1 || criteria->limit > 100) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

int srch_filter(StoreState *state, const FilterCriteria *criteria, Product *rows[],
                int capacity, int *matched) {
    int count = 0;
    for (int index = 0; index < state->count; ++index) {
        Product *item = &state->products[index];
        if (item->price < criteria->min_price ||
            item->price > criteria->max_price) {
            continue;
        }
        if (item->stock < criteria->min_stock ||
            item->stock > criteria->max_stock) {
            continue;
        }
        if (count < capacity) {
            rows[count] = item;
        }
        count += 1;
    }
    int shown = count < capacity ? count : capacity;
    qsort(rows, (size_t)shown, sizeof(Product *), compare_filter_rows);
    if (criteria->limit < shown) {
        shown = (int)criteria->limit;
    }
    *matched = count;
    return shown;
}

int srch_top(StoreState *state, int64_t count, Product *rows[], int capacity) {
    int total = state->count;
    if (total > capacity) {
        total = capacity;
    }
    for (int index = 0; index < total; ++index) {
        rows[index] = &state->products[index];
    }
    qsort(rows, (size_t)total, sizeof(Product *), compare_top_rows);
    int shown = total;
    if (count < shown) {
        shown = (int)count;
    }
    return shown;
}
