#include "app.hpp"

using namespace std;

Store emptyStore() {
    Store store;
    store.ready = false;
    store.cash = 0;
    store.fees = 0;
    store.capacity = 0;
    store.fee = 0;
    return store;
}

Store createStore(long long cash, int capacity, long long fee) {
    Store store = emptyStore();
    store.ready = true;
    store.cash = cash;
    store.fees = 0;
    store.capacity = capacity;
    store.fee = fee;
    return store;
}

long long effectivePrice(const Product &product) {
    long long value = product.price * (10000 - product.promo) / 10000;
    return value > 1 ? value : 1;
}

long long productProfit(const Product &product) {
    return product.revenue - product.cost * product.sold;
}

int findProduct(const Store &store, const string &productId) {
    size_t index = 0;
    while (index < store.products.size()) {
        if (store.products[index].id == productId) {
            return static_cast<int>(index);
        }
        index += 1;
    }
    return -1;
}

Snapshot makeSnapshot(const Store &store) {
    Snapshot snap;
    snap.cash = store.cash;
    snap.fees = store.fees;
    snap.capacity = store.capacity;
    snap.fee = store.fee;
    snap.products = store.products;
    return snap;
}

void restoreSnapshot(Store &store, const Snapshot &snap) {
    store.cash = snap.cash;
    store.fees = snap.fees;
    store.capacity = snap.capacity;
    store.fee = snap.fee;
    store.products = snap.products;
}
