#include "algo.hpp"

#include <algorithm>
#include <cctype>
#include <limits>

using namespace std;

bool parse_pos_ll(const string& tok, ll& out) {
    if (tok.empty()) {
        return false;
    }
    size_t i = 0;
    if (tok[0] == '+') {
        i = 1;
        if (i == tok.size()) {
            return false;
        }
    }
    ll acc = 0;
    const ll maxv = numeric_limits<ll>::max();
    for (; i < tok.size(); i++) {
        if (!isdigit((unsigned char)tok[i])) {
            return false;
        }
        int d = tok[i] - '0';
        if (acc > (maxv - d) / 10) {
            return false;
        }
        acc = acc * 10 + d;
    }
    if (acc <= 0) {
        return false;
    }
    out = acc;
    return true;
}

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

RangeResult compute_range_stats(const vector<Expense>& expenses, ll lo, ll hi) {
    RangeResult res = {0, 0, 0, 0};
    for (const auto& exp : expenses) {
        if (!exp.active) {
            continue;
        }
        if (exp.cents >= lo && exp.cents <= hi) {
            if (res.count == 0) {
                res.lo_seen = exp.cents;
                res.hi_seen = exp.cents;
            } else {
                if (exp.cents < res.lo_seen) {
                    res.lo_seen = exp.cents;
                }
                if (exp.cents > res.hi_seen) {
                    res.hi_seen = exp.cents;
                }
            }
            res.count += 1;
            res.total += exp.cents;
        }
    }
    return res;
}

StatsResult compute_summary_stats(const vector<Expense>& expenses) {
    vector<ll> vals;
    for (const auto& exp : expenses) {
        if (exp.active) {
            vals.push_back(exp.cents);
        }
    }
    int n = (int)vals.size();
    if (n == 0) {
        return StatsResult{false, 0, 0, 0, 0, 0};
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
    return StatsResult{true, (ll)n, total, mean, median, outliers};
}

vector<pair<string, ll>> rank_top_categories(const map<string, ll>& cat_totals, ll k) {
    vector<pair<ll, string>> active;
    for (const auto& kv : cat_totals) {
        if (kv.second > 0) {
            active.push_back({kv.second, kv.first});
        }
    }
    if (active.empty()) {
        return {};
    }
    sort(active.begin(), active.end(), [](const pair<ll, string>& a, const pair<ll, string>& b) {
        if (a.first != b.first) {
            return a.first > b.first;
        }
        return a.second < b.second;
    });
    size_t limit = ((size_t)k < active.size()) ? (size_t)k : active.size();
    vector<pair<string, ll>> out;
    for (size_t i = 0; i < limit; i++) {
        out.push_back({active[i].second, active[i].first});
    }
    return out;
}
