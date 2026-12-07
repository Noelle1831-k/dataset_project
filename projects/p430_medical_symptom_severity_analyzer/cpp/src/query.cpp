#include "app.hpp"

using namespace std;

int lower_bound_day(const vector<Record> &records, int target) {
    int low = 0;
    int high = static_cast<int>(records.size());
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (records[static_cast<size_t>(mid)].day < target) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    return low;
}

vector<Record> filter_range(Store &store, const string &sym, int start_day,
                            int end_day) {
    vector<Record> rows;
    vector<Record> ordered = store.sorted_records();
    int index = lower_bound_day(ordered, start_day);
    while (index < static_cast<int>(ordered.size())) {
        const Record &rec = ordered[static_cast<size_t>(index)];
        if (rec.day > end_day) {
            break;
        }
        if (sym == "*" || rec.sym == sym) {
            rows.push_back(rec);
        }
        index += 1;
    }
    return rows;
}
