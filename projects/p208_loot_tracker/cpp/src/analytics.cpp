#include "app.hpp"

using namespace std;

long long meanValue(long long value_sum, int count) {
    if (count <= 0) {
        return 0;
    }
    return value_sum / (long long)count;
}

long long medianValue(vector<long long> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    int mid = (int)values.size() / 2;
    if ((int)values.size() % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

vector<string> runStats(Store &store) {
    vector<string> out;
    int count = store.size();
    long long qty_sum = store.totalQty();
    long long value_sum = store.totalValue();
    int expired = store.countExpired();
    int active = count - expired;
    char head[160];
    snprintf(head, sizeof(head), "STATS %d %lld %lld %d %d", count, qty_sum, value_sum,
             active, expired);
    out.push_back(string(head));
    out.push_back("MEAN " + to_string(meanValue(value_sum, count)));
    vector<long long> values;
    for (int i = 0; i < (int)store.items.size(); i++) {
        values.push_back(store.items[i].total());
    }
    out.push_back("MEDIAN " + to_string(medianValue(values)));
    int top = bestIndex(store.items);
    if (top < 0) {
        out.push_back("TOP 0 0");
    } else {
        out.push_back("TOP " + to_string(store.items[top].id) + " " +
                      to_string(store.items[top].total()));
    }
    map<string, pair<int, long long> > buckets;
    for (int i = 0; i < (int)store.items.size(); i++) {
        const Item &item = store.items[i];
        map<string, pair<int, long long> >::iterator it = buckets.find(item.cat);
        if (it == buckets.end()) {
            buckets[item.cat] = make_pair(1, item.total());
        } else {
            it->second.first += 1;
            it->second.second += item.total();
        }
    }
    vector<pair<string, pair<int, long long> > > entries;
    for (map<string, pair<int, long long> >::iterator it = buckets.begin();
         it != buckets.end(); ++it) {
        entries.push_back(*it);
    }
    sort(entries.begin(), entries.end(),
         [](const pair<string, pair<int, long long> > &a,
            const pair<string, pair<int, long long> > &b) {
             if (a.second.second != b.second.second) {
                 return a.second.second > b.second.second;
             }
             return a.first < b.first;
         });
    out.push_back("CATS " + to_string((long long)entries.size()));
    for (int i = 0; i < (int)entries.size(); i++) {
        out.push_back("CAT " + entries[i].first + " " + to_string(entries[i].second.first) +
                      " " + to_string(entries[i].second.second));
    }
    return out;
}
