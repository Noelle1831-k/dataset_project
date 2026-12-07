#include "app.h"

static int compare_sku(const void *left, const void *right) {
    const Product *a = *(const Product *const *)left;
    const Product *b = *(const Product *const *)right;
    return a->sku - b->sku;
}

int list_products(const Store *store, const Product **out, int max) {
    int count = 0;
    int index = 0;
    for (index = 0; index < store->product_count; index += 1) {
        if (count >= max) {
            break;
        }
        out[count] = &store->products[index];
        count += 1;
    }
    qsort((void *)out, (size_t)count, sizeof(const Product *), compare_sku);
    return count;
}

int list_category(const Store *store, const char *category, const Product **out,
                  int max) {
    int count = 0;
    int index = 0;
    for (index = 0; index < store->product_count; index += 1) {
        if (strcmp(store->products[index].category, category) != 0) {
            continue;
        }
        if (count >= max) {
            break;
        }
        out[count] = &store->products[index];
        count += 1;
    }
    qsort((void *)out, (size_t)count, sizeof(const Product *), compare_sku);
    return count;
}

long long total_units(const Product **products, int count) {
    long long total = 0;
    int index = 0;
    for (index = 0; index < count; index += 1) {
        total += products[index]->stock;
    }
    return total;
}

int count_in_stock(const Product **products, int count) {
    int result = 0;
    int index = 0;
    for (index = 0; index < count; index += 1) {
        if (products[index]->stock > 0) {
            result += 1;
        }
    }
    return result;
}

long long inventory_value(const Product **products, int count) {
    long long value = 0;
    int index = 0;
    for (index = 0; index < count; index += 1) {
        value += products[index]->cost * (long long)products[index]->stock;
    }
    return value;
}

long long cogs_for(const Product **products, int count) {
    long long value = 0;
    int index = 0;
    for (index = 0; index < count; index += 1) {
        value += products[index]->cost * (long long)products[index]->sold;
    }
    return value;
}

long long average_price(const Product **products, int count) {
    long long total = 0;
    int index = 0;
    if (count <= 0) {
        return 0;
    }
    for (index = 0; index < count; index += 1) {
        total += products[index]->price;
    }
    return total / (long long)count;
}

int best_sku(const Product **products, int count) {
    const Product *best = NULL;
    int index = 0;
    if (count <= 0) {
        return -1;
    }
    best = products[0];
    for (index = 1; index < count; index += 1) {
        const Product *product = products[index];
        if (product->revenue > best->revenue) {
            best = product;
        } else if (product->revenue == best->revenue && product->sku < best->sku) {
            best = product;
        }
    }
    return best->sku;
}
