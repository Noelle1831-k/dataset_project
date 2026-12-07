#include "common.hpp"
using namespace std;
using namespace engine;

static bool path_before(const Entry &left, const Entry &right) {
    return left.path < right.path;
}

vector<Entry> engine::srch_filter(const Registry &registry, const string &kind, i64 minimum) {
    vector<Entry> selected;
    for (const auto &item : registry.items) {
        const Entry &entry = item.second;
        if (entry.kind == kind && entry.size >= minimum) {
            selected.push_back(entry);
        }
    }
    sort(selected.begin(), selected.end(), path_before);
    return selected;
}

vector<Entry> engine::srch_top(const Registry &registry, i64 limit) {
    vector<Entry> ranked;
    for (const auto &item : registry.items) {
        ranked.push_back(item.second);
    }
    sort(ranked.begin(), ranked.end(), [](const Entry &left, const Entry &right) {
        if (left.size != right.size) {
            return left.size > right.size;
        }
        return left.path < right.path;
    });
    if (limit < static_cast<i64>(ranked.size())) {
        ranked.resize(static_cast<size_t>(limit));
    }
    return ranked;
}
