#include "app.hpp"

using namespace std;

static map<string, long long> collectSpend(const Store &s) {
    map<string, long long> spend;
    map<string, Entity>::const_iterator it = s.items.begin();
    for (; it != s.items.end(); ++it) {
        if (it->second.kind != "exp") {
            continue;
        }
        spend[it->second.cat] += it->second.amount;
    }
    return spend;
}

long long usageBps(long long spent, long long limit) {
    if (limit <= 0) {
        return 0;
    }
    return (spent * 10000LL) / limit;
}

static bool bySpend(const pair<string, long long> &a, const pair<string, long long> &b) {
    if (a.second != b.second) {
        return a.second > b.second;
    }
    return a.first < b.first;
}

RankResult runRank(Store &s, const vector<string> &toks) {
    RankResult res;
    res.err = NULL;
    if (toks.size() != 2) {
        res.err = "E_ARG";
        return res;
    }
    long long k = 0;
    if (!parseInt(toks[1], k) || k < 1 || k > 100) {
        res.err = "E_ARG";
        return res;
    }
    map<string, long long> spend = collectSpend(s);
    vector<pair<string, long long> > pairs;
    long long total = 0;
    map<string, long long>::iterator it = spend.begin();
    for (; it != spend.end(); ++it) {
        pairs.push_back(*it);
        total += it->second;
    }
    sort(pairs.begin(), pairs.end(), bySpend);
    size_t limit = (size_t)k;
    if (limit > pairs.size()) {
        limit = pairs.size();
    }
    for (size_t i = 0; i < limit; i += 1) {
        const string &cat = pairs[i].first;
        long long amount = pairs[i].second;
        long long cap = limitOf(s, cat);
        string line = to_string(i + 1) + " " + cat + " " + to_string(amount) + " " +
                      to_string(cap) + " " + to_string(usageBps(amount, cap));
        res.lines.push_back(line);
    }
    res.lines.push_back("SUM " + to_string(total));
    return res;
}
