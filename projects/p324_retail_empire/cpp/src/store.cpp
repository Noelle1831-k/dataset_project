#include "app.hpp"

int categoryFactor(const std::string &category) {
    if (category == "grocery") {
        return 12;
    }
    if (category == "electronics") {
        return 8;
    }
    return 10;
}

bool isKnownCategory(const std::string &category) {
    if (category == "grocery") {
        return true;
    }
    if (category == "electronics") {
        return true;
    }
    if (category == "apparel") {
        return true;
    }
    if (category == "other") {
        return true;
    }
    return false;
}

Store makeStore(long long cash, int capacity) {
    Store store;
    store.cash = cash;
    store.capacity = capacity;
    store.turn = 0;
    store.awareness = 0;
    store.overheadPaid = 0;
    store.marketingSpent = 0;
    return store;
}

Product makeProduct(int sku, const std::string &name, long long price,
                    long long cost, int stock, const std::string &category) {
    Product product;
    product.sku = sku;
    product.name = name;
    product.price = price;
    product.cost = cost;
    product.stock = stock;
    product.sold = 0;
    product.revenue = 0;
    product.category = isKnownCategory(category) ? category : "other";
    return product;
}

int totalStock(const Store &store) {
    int total = 0;
    for (std::map<int, Product>::const_iterator it = store.products.begin();
         it != store.products.end(); ++it) {
        total += it->second.stock;
    }
    return total;
}

int freeCapacity(const Store &store) {
    return store.capacity - totalStock(store);
}

Product *findProduct(Store &store, int sku) {
    std::map<int, Product>::iterator it = store.products.find(sku);
    if (it == store.products.end()) {
        return NULL;
    }
    return &it->second;
}

const Product *findProduct(const Store &store, int sku) {
    std::map<int, Product>::const_iterator it = store.products.find(sku);
    if (it == store.products.end()) {
        return NULL;
    }
    return &it->second;
}
