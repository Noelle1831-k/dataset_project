#include "algo.hpp"

#include <algorithm>
#include <cmath>

using namespace std;

static bool valueBefore(const Entry &a, const Entry &b) {
    if (a.cents != b.cents) {
        return a.cents > b.cents;
    }
    if (a.id != b.id) {
        return a.id < b.id;
    }
    return a.cat < b.cat;
}

string fmt2(double value) {
    if (std::abs(value) < 1e-9) {
        value = 0.0;
    }
    if (value < 0) {
        value = -value;
        char buf[64];
        snprintf(buf, sizeof(buf), "-%.2f", value);
        return string(buf);
    }
    char buf[64];
    snprintf(buf, sizeof(buf), "%.2f", value);
    return string(buf);
}


static string fixed2(long long hundredths);

string pct(long long part, long long whole) {
    if (whole == 0) {
        return fmt2(0.0);
    }
    long long scale = whole > 0 ? whole : -whole;
    long long mag = part > 0 ? part : -part;
    long long q = (mag * 10000) / scale;
    long long r = (mag * 10000) % scale;
    long long bump = (2 * r >= scale) ? 1 : 0;
    long long hundredths = q + bump;
    return fixed2(hundredths);
}

static string fixed2(long long hundredths) {
    char buf[64];
    long long mag = hundredths < 0 ? -hundredths : hundredths;
    char sign = hundredths < 0 ? '-' : '\0';
    snprintf(buf, sizeof(buf), (sign == '-') ? "-%lld.%02lld" : "%lld.%02lld", mag / 100, mag % 100);
    return string(buf);
}

vector<Entry> rankExpenses(const vector<Entry> &entries) {
    vector<Entry> pool;
    for (const Entry &e : entries) {
        if (e.kind == "OUT") {
            pool.push_back(e);
        }
    }
    sort(pool.begin(), pool.end(), valueBefore);
    return pool;
}

CutPlan greedyCut(const vector<Entry> &entries, long long target) {
    vector<Entry> pool = rankExpenses(entries);
    CutPlan plan;
    plan.acc = 0;
    plan.possible = false;
    size_t idx = 0;
    while (idx < pool.size()) {
        const Entry cand = pool[idx];
        idx += 1;
        if (cand.cents <= 0) {
            continue;
        }
        plan.chosen.push_back(cand);
        plan.acc += cand.cents;
        if (plan.acc >= target) {
            break;
        }
    }
    if (plan.acc >= target) {
        plan.possible = true;
    } else {
        long long maxCut = 0;
        for (const Entry &e : pool) {
            maxCut += e.cents;
        }
        plan.acc = maxCut;
        plan.chosen.clear();
    }
    return plan;
}

map<string, long long> aggregate(const vector<Entry> &entries, bool byCategory) {
    map<string, long long> totals;
    for (const Entry &e : entries) {
        if (byCategory && e.kind != "OUT") {
            continue;
        }
        string key = byCategory ? e.cat : e.kind;
        totals[key] += e.cents;
    }
    return totals;
}

vector<pair<string, long long>> topCategories(const map<string, long long> &totals, int n) {
    vector<pair<string, long long>> items;
    for (const auto &kv : totals) {
        items.push_back(kv);
    }
    sort(items.begin(), items.end(), [](const pair<string, long long> &a, const pair<string, long long> &b) {
        if (a.second != b.second) {
            return a.second > b.second;
        }
        return a.first < b.first;
    });
    if ((int)items.size() > n) {
        items.resize((size_t)n);
    }
    return items;
}

void balanceStats(const vector<Entry> &entries, long long &mn, long long &mx, double &avg) {
    mn = 0;
    mx = 0;
    avg = 0.0;
    if (entries.empty()) {
        return;
    }
    mn = entries[0].cents;
    mx = entries[0].cents;
    long long total = entries[0].cents;
    for (size_t i = 1; i < entries.size(); i++) {
        long long c = entries[i].cents;
        if (c < mn) {
            mn = c;
        }
        if (c > mx) {
            mx = c;
        }
        total += c;
    }
    avg = (double)total / (double)entries.size();
}

int binaryLookup(const vector<string> &sortedIds, const string &target) {
    int lo = 0;
    int hi = (int)sortedIds.size() - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (sortedIds[(size_t)mid] == target) {
            return mid;
        } else if (sortedIds[(size_t)mid] < target) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return -1;
}
