#include "app.hpp"

using namespace std;

bool compare_rows(const Record &left, const Record &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.id < right.id;
}

vector<Record> eligible_rows(const Store &store) {
    vector<Record> rows;
    vector<Record> all = store.all();
    for (size_t i = 0; i < all.size(); i += 1) {
        if (all[i].score >= 0) {
            rows.push_back(all[i]);
        }
    }
    return rows;
}

vector<Record> order_rows(const vector<Record> &rows) {
    vector<Record> ordered = rows;
    sort(ordered.begin(), ordered.end(), compare_rows);
    return ordered;
}

vector<Record> rank_rows(const Store &store, int limit) {
    vector<Record> ordered = order_rows(eligible_rows(store));
    if (limit >= static_cast<int>(ordered.size())) {
        return ordered;
    }
    vector<Record> result;
    int index = 0;
    while (index < limit) {
        result.push_back(ordered[static_cast<size_t>(index)]);
        index += 1;
    }
    return result;
}

bool parse_limit(const string &text, int &out) {
    long long value = 0;
    if (!parse_integer(text, value) || value < 0 || value > MAX_LIMIT) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}
