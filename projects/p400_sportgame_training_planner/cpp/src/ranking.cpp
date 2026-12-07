#include "app.hpp"

bool rank_less(const Item &a, const Item &b) {
    if (a.tonnage() != b.tonnage()) {
        return a.tonnage() > b.tonnage();
    }
    if (a.cost() != b.cost()) {
        return a.cost() > b.cost();
    }
    return a.item_id < b.item_id;
}

vector<Item> ordered_items(const Store &store) {
    vector<Item> ordered;
    for (size_t index = 0; index < store.items.size(); index += 1) {
        ordered.push_back(store.items[index]);
    }
    sort(ordered.begin(), ordered.end(), rank_less);
    return ordered;
}

vector<string> render_top(const Store &store, int limit) {
    vector<Item> ordered = ordered_items(store);
    int bound = limit;
    if (bound > (int)ordered.size()) {
        bound = (int)ordered.size();
    }
    vector<string> lines;
    char buffer[160];
    int pos = 1;
    while (pos <= bound) {
        const Item &item = ordered[pos - 1];
        snprintf(buffer, sizeof(buffer), "RANK %d %d %s %d",
                 pos, item.item_id, item.name.c_str(), item.tonnage());
        lines.push_back(string(buffer));
        pos += 1;
    }
    if (lines.empty()) {
        lines.push_back("EMPTY");
    }
    return lines;
}
