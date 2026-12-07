#include "app.hpp"

#include <string>

using namespace std;

ll elapsed_of(const Item &item) {
    Metrics metric = metrics_for(item);
    return metric.elapsed;
}

bool within_limit(const Item &item, ll max_total) {
    ll elapsed = elapsed_of(item);
    if (elapsed < 0) {
        return false;
    }
    return elapsed <= max_total;
}

int count_visible(const Store &store, ll max_total) {
    int count = 0;
    for (size_t i = 0; i < store.items.size(); ++i) {
        if (within_limit(store.items[i], max_total)) {
            count += 1;
        }
    }
    return count;
}

int filter_by_limit(const Store &store, ll max_total, RankRow *rows, int cap) {
    int count = 0;
    for (size_t i = 0; i < store.items.size(); ++i) {
        if (!within_limit(store.items[i], max_total) || count >= cap) {
            continue;
        }
        rows[count].id = store.items[i].id;
        rows[count].elapsed = elapsed_of(store.items[i]);
        count += 1;
    }
    return count;
}
