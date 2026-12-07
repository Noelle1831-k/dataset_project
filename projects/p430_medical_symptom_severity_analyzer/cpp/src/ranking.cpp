#include "app.hpp"

using namespace std;

static bool rank_less(const Record &left, const Record &right) {
    if (left.severity != right.severity) {
        return left.severity > right.severity;
    }
    if (left.duration != right.duration) {
        return left.duration > right.duration;
    }
    if (left.day != right.day) {
        return left.day < right.day;
    }
    return left.id < right.id;
}

vector<Record> rank_all(Store &store, const string &sym) {
    vector<Record> rows = store.matching(sym);
    sort(rows.begin(), rows.end(), rank_less);
    return rows;
}

vector<Record> top_k(const vector<Record> &rows, int limit) {
    int target = limit < static_cast<int>(rows.size())
                     ? limit
                     : static_cast<int>(rows.size());
    vector<Record> selected;
    int index = 0;
    while (index < target) {
        selected.push_back(rows[static_cast<size_t>(index)]);
        index += 1;
    }
    return selected;
}

vector<Record> rank_records(Store &store, int limit, const string &sym) {
    return top_k(rank_all(store, sym), limit);
}
