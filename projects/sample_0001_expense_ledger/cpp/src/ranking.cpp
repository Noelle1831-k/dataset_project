#include "app.hpp"

#include <algorithm>

using namespace std;

vector<string> sorted_category_names(const LedgerStore& store) {
    vector<string> names;
    for (const auto& kv : store.cat_totals) {
        if (kv.second > 0) {
            names.push_back(kv.first);
        }
    }
    sort(names.begin(), names.end());
    return names;
}

void cmd_top_categories(const LedgerStore& store, ll k, vector<string>& out) {
    vector<pair<ll, string>> active;
    for (const auto& kv : store.cat_totals) {
        if (kv.second > 0) {
            active.push_back({kv.second, kv.first});
        }
    }
    if (active.empty()) {
        out.push_back("EMPTY");
        return;
    }
    sort(active.begin(), active.end(), [](const pair<ll, string>& a, const pair<ll, string>& b) {
        if (a.first != b.first) {
            return a.first > b.first;
        }
        return a.second < b.second;
    });
    size_t limit = ((size_t)k < active.size()) ? (size_t)k : active.size();
    for (size_t i = 0; i < limit; i++) {
        out.push_back("TOP " + to_string(i + 1) + " " + active[i].second + " " + to_string(active[i].first));
    }
}
