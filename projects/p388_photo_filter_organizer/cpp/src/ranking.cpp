#include "app.hpp"

#include <algorithm>

using namespace std;

int strength_component(const Filter &item) {
    return item.strength * 2;
}

int tag_component(const Filter &item) {
    return static_cast<int>(item.tags.size()) * 7;
}

int preference_component(const Filter &item) {
    return item.favorite * 25;
}

int filter_score(const Filter &item) {
    return strength_component(item) + tag_component(item) +
           preference_component(item) + static_cast<int>(item.name.size());
}

vector<string> rank_filters(Store &store, int limit, const string &category) {
    vector<const Filter *> chosen;
    for (const Filter &item : store.items) {
        if (category == "*" || item.category == category) {
            chosen.push_back(&item);
        }
    }
    sort(chosen.begin(), chosen.end(), [](const Filter *left, const Filter *right) {
        int left_score = filter_score(*left);
        int right_score = filter_score(*right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        return left->id < right->id;
    });
    int count = min(limit, static_cast<int>(chosen.size()));
    vector<string> lines;
    lines.push_back("RANKED " + to_string(count));
    for (int idx = 0; idx < count; idx += 1) {
        const Filter *item = chosen[static_cast<size_t>(idx)];
        lines.push_back(to_string(item->id) + " " + to_string(filter_score(*item)));
    }
    return lines;
}
