#include "app.hpp"

using namespace std;

string addProduct(Store &store, const string &productId, const string &name,
                  const string &category, long long cost, long long price,
                  long long stock) {
    if (!isWord(productId) || !isWord(name) || !isWord(category)) {
        return "ERR_WORD";
    }
    if (findProduct(store, productId) >= 0) {
        return "ERR_DUPLICATE";
    }
    if (static_cast<int>(store.products.size()) >= store.capacity) {
        return "ERR_CAPACITY";
    }
    long long purchase = cost * stock;
    if (purchase > store.cash) {
        return "ERR_FUNDS";
    }
    recordSnapshot(store);
    store.cash -= purchase;
    Product product;
    product.id = productId;
    product.name = name;
    product.category = category;
    product.cost = cost;
    product.price = price;
    product.stock = stock;
    product.promo = 0;
    product.sold = 0;
    product.revenue = 0;
    store.products.push_back(product);
    return "";
}

string updateProduct(Store &store, const string &productId, long long price,
                     long long stock, long long promo) {
    int index = findProduct(store, productId);
    if (index < 0) {
        return "ERR_NOT_FOUND";
    }
    Product &product = store.products[static_cast<size_t>(index)];
    long long extra = stock - product.stock;
    long long purchase = 0;
    if (extra > 0) {
        purchase = extra * product.cost;
        if (purchase > store.cash) {
            return "ERR_FUNDS";
        }
    }
    recordSnapshot(store);
    store.cash -= purchase;
    product.price = price;
    product.stock = stock;
    product.promo = promo;
    return "";
}

string deleteProduct(Store &store, const string &productId) {
    int index = findProduct(store, productId);
    if (index < 0) {
        return "ERR_NOT_FOUND";
    }
    recordSnapshot(store);
    store.products.erase(store.products.begin() + index);
    return "";
}

AdvanceSummary advanceDays(Store &store, int days) {
    recordSnapshot(store);
    long long soldTotal = 0;
    long long revenueTotal = 0;
    long long feesTotal = 0;
    int day = 1;
    while (day <= days) {
        size_t index = 0;
        for (Product &product : store.products) {
            if (product.stock <= 0) {
                index += 1;
                continue;
            }
            long long eff = effectivePrice(product);
            long long demand = 2 + (product.cost * 10) / eff;
            demand += product.promo / 1000;
            demand += (static_cast<long long>(day) + static_cast<long long>(index)) % 3;
            long long sold = demand < product.stock ? demand : product.stock;
            long long revenue = eff * sold;
            product.stock -= sold;
            product.sold += sold;
            product.revenue += revenue;
            store.cash += revenue;
            soldTotal += sold;
            revenueTotal += revenue;
            index += 1;
        }
        store.cash -= store.fee;
        store.fees += store.fee;
        feesTotal += store.fee;
        day += 1;
    }
    AdvanceSummary summary;
    summary.sold = soldTotal;
    summary.revenue = revenueTotal;
    summary.fees = feesTotal;
    return summary;
}
