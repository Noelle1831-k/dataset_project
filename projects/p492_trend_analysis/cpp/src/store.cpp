#include "app.hpp"

Store new_store() {
    Store store;
    store.seq = 0;
    return store;
}

Item make_item(const std::string &aid, const std::string &topic, const std::string &cat,
               long long score, long long sent, long long views) {
    Item item;
    item.id = aid;
    item.topic = topic;
    item.cat = cat;
    item.score = score;
    item.sent = sent;
    item.views = views;
    item.seq = 0;
    return item;
}

Item *store_get(Store &store, const std::string &aid) {
    auto it = store.items.find(aid);
    if (it == store.items.end()) {
        return nullptr;
    }
    return &it->second;
}

bool store_has(Store &store, const std::string &aid) {
    return store.items.find(aid) != store.items.end();
}

Item *store_put(Store &store, Item item) {
    store.seq = store.seq + 1;
    item.seq = store.seq;
    store.items[item.id] = item;
    return &store.items[item.id];
}

Item *store_remove(Store &store, const std::string &aid) {
    auto it = store.items.find(aid);
    if (it == store.items.end()) {
        return nullptr;
    }
    store.items.erase(it);
    return nullptr;
}

Item *store_restore(Store &store, const Item &item) {
    store.items[item.id] = item;
    return &store.items[item.id];
}

std::vector<Item *> all_items(Store &store) {
    std::vector<Item *> rows;
    for (auto it = store.items.begin(); it != store.items.end(); ++it) {
        rows.push_back(&it->second);
    }
    return rows;
}

long long store_size(Store &store) {
    return static_cast<long long>(store.items.size());
}

long long total_views(Store &store) {
    long long acc = 0;
    for (auto it = store.items.begin(); it != store.items.end(); ++it) {
        acc = acc + it->second.views;
    }
    return acc;
}
