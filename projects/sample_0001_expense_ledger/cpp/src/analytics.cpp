#include "app.hpp"

#include <algorithm>

using namespace std;

static ll count_strict_outliers(const ll *vals, int n, ll threshold) {
    ll outliers = 0;
    int idx = 0;
    while (idx < n) {
        if (vals[idx] > threshold) {
            outliers += 1;
        }
        idx += 1;
    }
    return outliers;
}

void cmd_summary(const LedgerStore& store, vector<string>& out) {
    out.push_back("TOTAL " + to_string(store.total_cents) + " COUNT " + to_string(store.active_count));
    vector<string> names = sorted_category_names(store);
    for (const auto& cat : names) {
        ll spent = store.cat_totals.at(cat);
        auto bit = store.budgets.find(cat);
        string bstr = (bit != store.budgets.end()) ? to_string(bit->second) : "NONE";
        out.push_back("CAT " + cat + " " + to_string(spent) + " " + bstr);
    }
}

void cmd_stats(const LedgerStore& store, vector<string>& out) {
    vector<ll> vals;
    for (const auto& exp : store.expenses) {
        if (exp.active) {
            vals.push_back(exp.cents);
        }
    }
    int n = (int)vals.size();
    if (n == 0) {
        out.push_back("EMPTY");
        return;
    }
    sort(vals.begin(), vals.end());
    ll total = 0;
    for (int i = 0; i < n; i++) {
        total += vals[i];
    }
    ll mean = total / n;
    int mid = n / 2;
    ll median = (n % 2 == 1) ? vals[mid] : ((vals[mid - 1] + vals[mid]) / 2);
    ll threshold = mean * 2;
    ll outliers = count_strict_outliers(vals.data(), n, threshold);
    out.push_back(
        "STATS " + to_string(n) + " " + to_string(total) + " " +
        to_string(mean) + " " + to_string(median) + " " + to_string(outliers)
    );
}
