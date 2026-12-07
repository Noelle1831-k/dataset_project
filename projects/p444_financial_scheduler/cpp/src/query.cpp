#include "app.hpp"

#include <algorithm>

using namespace std;

bool in_window(const Entry &entry, int low, int high) {
    return entry.day >= low && entry.day <= high;
}

bool matches_kind(const Entry &entry, const string &kind) {
    return kind.empty() || entry.kind == kind;
}

vector<Entry> scan(const Store &store, int low, int high, const string &kind) {
    vector<Entry> found;
    size_t index = 0;
    while (index < store.rows.size()) {
        const Entry &entry = store.rows[index];
        index += 1;
        if (!in_window(entry, low, high)) {
            continue;
        }
        if (!matches_kind(entry, kind)) {
            continue;
        }
        found.push_back(entry);
    }
    return found;
}

vector<Entry> list_schedule(const Store &store, int low, int high, const string &kind) {
    vector<Entry> found = scan(store, low, high, kind);
    sort(found.begin(), found.end(), [](const Entry &left, const Entry &right) {
        if (left.day != right.day) {
            return left.day < right.day;
        }
        return left.id < right.id;
    });
    return found;
}

vector<Entry> collect_category(const Store &store, int low, int high, const string &category) {
    vector<Entry> found;
    for (const Entry &entry : store.rows) {
        if (entry.day < low || entry.day > high) {
            continue;
        }
        if (entry.category == category) {
            found.push_back(entry);
        }
    }
    return found;
}
