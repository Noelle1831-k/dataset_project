#include "common.h"

static int g_filter_sort = 0;

static int compare_i64(int64_t left, int64_t right) {
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static int filter_compare(const void *left_ptr, const void *right_ptr) {
    const DomItem *left = (const DomItem *)left_ptr;
    const DomItem *right = (const DomItem *)right_ptr;
    if (g_filter_sort == 1 && left->stock != right->stock) {
        return left->stock > right->stock ? -1 : 1;
    }
    if (g_filter_sort == 2) {
        int64_t left_value = dom_value(left);
        int64_t right_value = dom_value(right);
        if (left_value != right_value) {
            return left_value > right_value ? -1 : 1;
        }
    }
    return strcmp(left->sku, right->sku);
}

StatusCode srch_filter(const Registry *registry, int64_t min_stock,
                       int64_t max_stock, const char *sort_key, size_t top,
                       ItemList *list) {
    size_t index;
    size_t selected = 0;
    list->items = NULL;
    list->count = 0;
    if (registry->count == 0) {
        return ST_OK;
    }
    list->items = (DomItem *)malloc(registry->count * sizeof(DomItem));
    if (list->items == NULL) {
        return ST_STATE;
    }
    for (index = 0; index < registry->count; ++index) {
        const DomItem *item = &registry->items[index];
        if (item->stock >= min_stock && item->stock <= max_stock) {
            list->items[selected++] = *item;
        }
    }
    list->count = selected;
    if (selected == 0) {
        free(list->items);
        list->items = NULL;
        return ST_OK;
    }
    if (strcmp(sort_key, "stock") == 0) {
        g_filter_sort = 1;
    } else if (strcmp(sort_key, "value") == 0) {
        g_filter_sort = 2;
    } else {
        g_filter_sort = 0;
    }
    qsort(list->items, list->count, sizeof(DomItem), filter_compare);
    g_filter_sort = 0;
    if (list->count > top) {
        list->count = top;
    }
    return ST_OK;
}

static int rank_compare(const void *left_ptr, const void *right_ptr) {
    const RankRow *left = (const RankRow *)left_ptr;
    const RankRow *right = (const RankRow *)right_ptr;
    int by_score = compare_i64(right->score, left->score);
    int by_sold;
    if (by_score != 0) {
        return by_score;
    }
    by_sold = compare_i64(right->item->sold, left->item->sold);
    if (by_sold != 0) {
        return by_sold;
    }
    return strcmp(left->item->sku, right->item->sku);
}

StatusCode srch_leaderboard(const Registry *registry, size_t top, RankList *list) {
    size_t index;
    list->rows = NULL;
    list->count = 0;
    if (registry->count == 0) {
        return ST_OK;
    }
    list->rows = (RankRow *)malloc(registry->count * sizeof(RankRow));
    if (list->rows == NULL) {
        return ST_STATE;
    }
    for (index = 0; index < registry->count; ++index) {
        const DomItem *item = &registry->items[index];
        list->rows[index].score = met_service_score(item);
        list->rows[index].item = item;
    }
    list->count = registry->count;
    qsort(list->rows, list->count, sizeof(RankRow), rank_compare);
    if (list->count > top) {
        list->count = top;
    }
    return ST_OK;
}

void srch_free_items(ItemList *list) {
    free(list->items);
    list->items = NULL;
    list->count = 0;
}

void srch_free_ranks(RankList *list) {
    free(list->rows);
    list->rows = NULL;
    list->count = 0;
}
