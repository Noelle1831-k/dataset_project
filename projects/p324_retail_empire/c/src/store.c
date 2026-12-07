#include "app.h"

int category_factor(const char *category) {
    if (strcmp(category, "grocery") == 0) {
        return 12;
    }
    if (strcmp(category, "electronics") == 0) {
        return 8;
    }
    return 10;
}

int is_known_category(const char *category) {
    if (strcmp(category, "grocery") == 0) {
        return 1;
    }
    if (strcmp(category, "electronics") == 0) {
        return 1;
    }
    if (strcmp(category, "apparel") == 0) {
        return 1;
    }
    if (strcmp(category, "other") == 0) {
        return 1;
    }
    return 0;
}

static void copy_text(char *target, size_t size, const char *source) {
    size_t length = strlen(source);
    if (length >= size) {
        length = size - 1;
    }
    memcpy(target, source, length);
    target[length] = '\0';
}

void store_init(Store *store, long long cash, int capacity) {
    memset(store, 0, sizeof(Store));
    store->cash = cash;
    store->capacity = capacity;
    store->turn = 0;
    store->awareness = 0;
    store->product_count = 0;
    store->overhead_paid = 0;
    store->marketing_spent = 0;
}

void product_init(Product *product, int sku, const char *name, long long price,
                  long long cost, int stock, const char *category) {
    memset(product, 0, sizeof(Product));
    product->sku = sku;
    copy_text(product->name, sizeof(product->name), name);
    product->price = price;
    product->cost = cost;
    product->stock = stock;
    product->sold = 0;
    product->revenue = 0;
    if (is_known_category(category)) {
        copy_text(product->category, sizeof(product->category), category);
    } else {
        copy_text(product->category, sizeof(product->category), "other");
    }
}

int total_stock(const Store *store) {
    int total = 0;
    int index = 0;
    for (index = 0; index < store->product_count; index += 1) {
        total += store->products[index].stock;
    }
    return total;
}

int free_capacity(const Store *store) {
    return store->capacity - total_stock(store);
}

Product *find_product(Store *store, int sku) {
    int index = 0;
    for (index = 0; index < store->product_count; index += 1) {
        if (store->products[index].sku == sku) {
            return &store->products[index];
        }
    }
    return NULL;
}

const Product *find_product_const(const Store *store, int sku) {
    int index = 0;
    for (index = 0; index < store->product_count; index += 1) {
        if (store->products[index].sku == sku) {
            return &store->products[index];
        }
    }
    return NULL;
}
