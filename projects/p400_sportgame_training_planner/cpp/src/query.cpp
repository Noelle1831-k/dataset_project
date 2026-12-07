#include "app.hpp"

vector<Item> collect_matches(const Store &store, int min_cost) {
    vector<Item> picked;
    for (size_t index = 0; index < store.items.size(); index += 1) {
        const Item &item = store.items[index];
        if (item.cost() < min_cost) {
            continue;
        }
        picked.push_back(item);
    }
    return picked;
}

vector<string> render_list(const Store &store, int min_cost) {
    vector<Item> picked = collect_matches(store, min_cost);
    if (picked.empty()) {
        return vector<string>{string("EMPTY")};
    }
    vector<string> lines;
    size_t index = 0;
    while (index < picked.size()) {
        lines.push_back(picked[index].render());
        index += 1;
    }
    return lines;
}
