#include "app.hpp"

/* Ledger containers: expense map, budget map and category index. */

bool store_has(const Store &store, int eid) {
    return store.items.find(eid) != store.items.end();
}

Expense *store_get(Store &store, int eid) {
    std::map<int, Expense>::iterator it = store.items.find(eid);
    if (it == store.items.end()) {
        return nullptr;
    }
    return &it->second;
}

void store_put(Store &store, const Expense &exp) {
    store.items[exp.eid] = exp;
    store.categories.insert(exp.cat);
}

void store_refresh_category(Store &store, const std::string &cat) {
    for (std::map<int, Expense>::const_iterator it = store.items.begin();
         it != store.items.end(); ++it) {
        if (it->second.cat == cat) {
            return;
        }
    }
    store.categories.erase(cat);
}

bool store_drop(Store &store, int eid, Expense &dropped) {
    std::map<int, Expense>::iterator it = store.items.find(eid);
    if (it == store.items.end()) {
        return false;
    }
    dropped = it->second;
    store.items.erase(it);
    store_refresh_category(store, dropped.cat);
    return true;
}

ll store_category_total(const Store &store, const std::string &cat, ll &seen) {
    ll total = 0;
    seen = 0;
    for (std::map<int, Expense>::const_iterator it = store.items.begin();
         it != store.items.end(); ++it) {
        if (it->second.cat != cat) {
            continue;
        }
        total += it->second.amount;
        seen += 1;
    }
    return total;
}

std::vector<Expense> store_all(const Store &store) {
    std::vector<Expense> rows;
    for (std::map<int, Expense>::const_iterator it = store.items.begin();
         it != store.items.end(); ++it) {
        rows.push_back(it->second);
    }
    return rows;
}

std::vector<std::string> store_known_categories(const Store &store) {
    std::vector<std::string> keys;
    for (std::set<std::string>::const_iterator it = store.categories.begin();
         it != store.categories.end(); ++it) {
        keys.push_back(*it);
    }
    for (std::map<std::string, ll>::const_iterator it = store.budgets.begin();
         it != store.budgets.end(); ++it) {
        if (store.categories.find(it->first) == store.categories.end()) {
            keys.push_back(it->first);
        }
    }
    std::sort(keys.begin(), keys.end());
    return keys;
}
