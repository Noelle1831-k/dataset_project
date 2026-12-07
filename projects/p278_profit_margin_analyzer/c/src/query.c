#include "app.h"

static int compare_pid(const void *left_value, const void *right_value) {
    const Product *left = (const Product *)left_value;
    const Product *right = (const Product *)right_value;
    return strcmp(left->pid, right->pid);
}

Product *collect_products(const Store *store, const char *category, size_t *out_count) {
    size_t selected = 0;
    for (size_t index = 0; index < store->count; index += 1) {
        if (category[0] == '\0' || strcmp(store->items[index].category, category) == 0) {
            selected += 1;
        }
    }
    *out_count = selected;
    if (selected == 0) {
        return NULL;
    }
    Product *items = (Product *)malloc(selected * sizeof(Product));
    if (items == NULL) {
        *out_count = 0;
        return NULL;
    }
    size_t write_index = 0;
    for (size_t index = 0; index < store->count; index += 1) {
        if (category[0] == '\0' || strcmp(store->items[index].category, category) == 0) {
            items[write_index] = store->items[index];
            write_index += 1;
        }
    }
    qsort(items, selected, sizeof(Product), compare_pid);
    return items;
}

void list_products(const Store *store, const char *category, FILE *out) {
    size_t count = 0;
    Product *items = collect_products(store, category, &count);
    fprintf(out, "OK LIST %zu\n", count);
    for (size_t index = 0; index < count; index += 1) {
        const Product *item = &items[index];
        fprintf(out, "ITEM %s %s %lld %lld %lld %lld %s\n", item->pid, item->name,
                item->revenue, item->cost, item->revenue - item->cost,
                margin_bp(item->revenue, item->cost), item->category);
    }
    free(items);
}
