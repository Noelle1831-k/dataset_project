#include "app.hpp"

#include <algorithm>

using namespace std;

bool rank_less(const Entry &left, const Entry &right) {
    if (left.amount != right.amount) {
        return left.amount > right.amount;
    }
    if (left.day != right.day) {
        return left.day < right.day;
    }
    return left.id < right.id;
}

vector<Entry> ordered_entries(const Store &store, int low, int high, const string &kind) {
    vector<Entry> found = scan(store, low, high, kind);
    sort(found.begin(), found.end(), rank_less);
    return found;
}

vector<Entry> trim_top(const vector<Entry> &found, int limit) {
    if (limit <= 0) {
        return vector<Entry>();
    }
    if (static_cast<size_t>(limit) >= found.size()) {
        return found;
    }
    return vector<Entry>(found.begin(), found.begin() + limit);
}

void rank_schedule(const Store &store, int low, int high, int limit, const string &kind, vector<Entry> &shown, int &total) {
    vector<Entry> found = ordered_entries(store, low, high, kind);
    total = static_cast<int>(found.size());
    if (total == 0) {
        shown.clear();
        return;
    }
    shown = trim_top(found, limit);
}
