#include "app.hpp"

int demandFor(const Product &product, int awareness) {
    long long fair = product.cost * 2;
    if (fair < 1) {
        fair = 1;
    }
    long long base = 0;
    if (product.price <= fair) {
        base = 8 + ((fair - product.price) * 20) / fair;
    } else {
        base = 8 - ((product.price - fair) * 8) / fair;
        if (base < 0) {
            base = 0;
        }
    }
    long long scored = (base * categoryFactor(product.category)) / 10;
    return static_cast<int>((scored * (100 + awareness)) / 100);
}

bool applyAdd(Store &store, int sku, const std::string &name, long long price,
              long long cost, int stock, const std::string &category,
              std::vector<std::string> &out, std::string &err) {
    if (findProduct(store, sku) != NULL) {
        err = "ERR DUP_SKU";
        return false;
    }
    if (stock > freeCapacity(store)) {
        err = "ERR CAPACITY";
        return false;
    }
    long long purchase = cost * static_cast<long long>(stock);
    if (purchase > store.cash) {
        err = "ERR NO_CASH";
        return false;
    }
    store.cash -= purchase;
    store.products[sku] = makeProduct(sku, name, price, cost, stock, category);
    char buffer[128];
    std::snprintf(buffer, sizeof(buffer), "OK ADD %d %d", sku, freeCapacity(store));
    out.push_back(std::string(buffer));
    return true;
}

bool applyPrice(Store &store, int sku, long long price,
                std::vector<std::string> &out, std::string &err) {
    Product *product = findProduct(store, sku);
    if (product == NULL) {
        err = "ERR NO_SKU";
        return false;
    }
    product->price = price;
    char buffer[128];
    std::snprintf(buffer, sizeof(buffer), "OK PRICE %d %lld", sku, price);
    out.push_back(std::string(buffer));
    return true;
}

bool applyBuy(Store &store, int sku, int qty,
              std::vector<std::string> &out, std::string &err) {
    Product *product = findProduct(store, sku);
    if (product == NULL) {
        err = "ERR NO_SKU";
        return false;
    }
    if (qty > freeCapacity(store)) {
        err = "ERR CAPACITY";
        return false;
    }
    long long purchase = product->cost * static_cast<long long>(qty);
    if (purchase > store.cash) {
        err = "ERR NO_CASH";
        return false;
    }
    store.cash -= purchase;
    product->stock += qty;
    char buffer[128];
    std::snprintf(buffer, sizeof(buffer), "OK BUY %d %d %lld", sku, qty, store.cash);
    out.push_back(std::string(buffer));
    return true;
}

bool applyMarket(Store &store, long long budget,
                 std::vector<std::string> &out, std::string &err) {
    if (budget > store.cash) {
        err = "ERR NO_CASH";
        return false;
    }
    store.cash -= budget;
    store.marketingSpent += budget;
    store.awareness += static_cast<int>(budget / 100);
    if (store.awareness > 200) {
        store.awareness = 200;
    }
    char buffer[128];
    std::snprintf(buffer, sizeof(buffer), "OK MARKET %lld %d", budget, store.awareness);
    out.push_back(std::string(buffer));
    return true;
}

bool applyStep(Store &store, std::vector<std::string> &out, std::string &err) {
    (void)err;
    long long unitsTotal = 0;
    long long revenueTotal = 0;
    for (std::map<int, Product>::iterator it = store.products.begin();
         it != store.products.end(); ++it) {
        Product &product = it->second;
        if (product.stock <= 0) {
            continue;
        }
        int demand = demandFor(product, store.awareness);
        int units = demand < product.stock ? demand : product.stock;
        if (units <= 0) {
            continue;
        }
        product.stock -= units;
        product.sold += units;
        long long revenue = product.price * static_cast<long long>(units);
        product.revenue += revenue;
        unitsTotal += units;
        revenueTotal += revenue;
    }
    store.turn += 1;
    store.cash += revenueTotal;
    long long overhead = 100 + store.capacity / 10 + store.turn * 5;
    store.cash -= overhead;
    store.overheadPaid += overhead;
    store.awareness = store.awareness * 4 / 5;
    char buffer[160];
    std::snprintf(buffer, sizeof(buffer), "OK STEP %d %lld %lld %lld",
                  store.turn, unitsTotal, revenueTotal, store.cash);
    out.push_back(std::string(buffer));
    return true;
}
