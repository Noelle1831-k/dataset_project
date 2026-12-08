#include "common.h"

static int compare_sku_ptrs(const void *left_ptr, const void *right_ptr) {
    Sku *const *left = (Sku *const *)left_ptr;
    Sku *const *right = (Sku *const *)right_ptr;
    return strcmp((*left)->name, (*right)->name);
}

static int compare_rank_ptrs(const void *left_ptr, const void *right_ptr) {
    Store *const *left = (Store *const *)left_ptr;
    Store *const *right = (Store *const *)right_ptr;
    int64_t left_net = dom_net_profit(*left);
    int64_t right_net = dom_net_profit(*right);
    if (left_net != right_net) return left_net > right_net ? -1 : 1;
    if ((*left)->revenue != (*right)->revenue) {
        return (*left)->revenue > (*right)->revenue ? -1 : 1;
    }
    return strcmp((*left)->sid, (*right)->sid);
}

int srch_inventory_lines(const Store *store, Lines *out) {
    Sku *order[MAX_SKUS];
    out->count = 0;
    for (int i = 0; i < store->item_count; ++i) order[i] = (Sku *)&store->items[i];
    qsort(order, (size_t)store->item_count, sizeof(Sku *), compare_sku_ptrs);
    for (int i = 0; i < store->item_count; ++i) {
        char text[LINE_CAP];
        Sku *item = order[i];
        snprintf(text, sizeof(text),
                 "ITEM %s SKU=%s QTY=%" PRId64 " COST=%" PRId64 " PRICE=%" PRId64,
                 store->sid, item->name, item->qty, item->avg_cost, item->price);
        lines_add(out, text);
    }
    return out->count;
}

int srch_region_report(Registry *reg, const char *region, Lines *out) {
    Store *ordered[MAX_STORES];
    int count = reg_ordered(reg, ordered, MAX_STORES);
    int matched = 0;
    char text[LINE_CAP];
    out->count = 0;
    for (int i = 0; i < count; ++i) {
        if (strcmp(ordered[i]->region, region) == 0) matched += 1;
    }
    snprintf(text, sizeof(text), "FILTER REGION=%s COUNT=%d", region, matched);
    lines_add(out, text);
    for (int i = 0; i < count; ++i) {
        if (strcmp(ordered[i]->region, region) == 0) {
            met_store_line(ordered[i], text, sizeof(text));
            lines_add(out, text);
        }
    }
    met_total_line(reg, text, sizeof(text));
    lines_add(out, text);
    return out->count;
}

int srch_rank_report(Registry *reg, int limit, Lines *out) {
    Store *ordered[MAX_STORES];
    int count = reg_ordered(reg, ordered, MAX_STORES);
    int picked = count < limit ? count : limit;
    char text[LINE_CAP];
    out->count = 0;
    qsort(ordered, (size_t)count, sizeof(Store *), compare_rank_ptrs);
    snprintf(text, sizeof(text), "LEADERBOARD COUNT=%d", picked);
    lines_add(out, text);
    for (int i = 0; i < picked; ++i) {
        snprintf(text, sizeof(text),
                 "RANK %d ID=%s NET=%" PRId64 " REVENUE=%" PRId64,
                 i + 1, ordered[i]->sid, dom_net_profit(ordered[i]),
                 ordered[i]->revenue);
        lines_add(out, text);
    }
    return out->count;
}

int srch_all_report(Registry *reg, Lines *out) {
    Store *ordered[MAX_STORES];
    int count = reg_ordered(reg, ordered, MAX_STORES);
    char text[LINE_CAP];
    out->count = 0;
    for (int i = 0; i < count; ++i) {
        met_store_line(ordered[i], text, sizeof(text));
        lines_add(out, text);
    }
    met_total_line(reg, text, sizeof(text));
    lines_add(out, text);
    return out->count;
}
