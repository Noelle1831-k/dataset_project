#include "app.hpp"
#include <algorithm>
#include <set>
using namespace std;

long long rating(const ClassRec &rec) {
    return rec.power * 100 + rec.synergy * 10 - rec.cost;
}

long long roleBonus(int distinct) {
    if (distinct >= 4) { return 150; }
    if (distinct == 3) { return 80; }
    if (distinct == 2) { return 30; }
    return 0;
}

string topRecords(const Store &store, const vector<string> &tokens) {
    if (tokens.size() != 2) { return "ERR SYNTAX"; }
    long long limit = 0;
    if (!parseInteger(tokens[1], 1, 15, limit)) { return "ERR RANGE"; }
    vector<ClassRec> ranked = store.ordered();
    sort(ranked.begin(), ranked.end(), [](const ClassRec &a, const ClassRec &b) {
        long long left = rating(a);
        long long right = rating(b);
        if (left != right) { return left > right; }
        return a.id < b.id;
    });
    if (static_cast<int>(ranked.size()) > limit) { ranked.resize(static_cast<size_t>(limit)); }
    if (ranked.empty()) { return "TOP NONE"; }
    string result = "TOP " + to_string(ranked.size());
    for (const ClassRec &rec : ranked) {
        result += " " + rec.id + ":" + to_string(rating(rec));
    }
    return result;
}

string bestParty(const Store &store, const vector<string> &tokens) {
    if (tokens.size() != 3) { return "ERR SYNTAX"; }
    long long budget = 0;
    long long size = 0;
    if (!parseInteger(tokens[1], 0, 1000000000, budget) ||
        !parseInteger(tokens[2], 1, 15, size)) { return "ERR RANGE"; }
    vector<ClassRec> items = store.ordered();
    int n = static_cast<int>(items.size());
    if (size > n) { return "PARTY NONE"; }
    bool found = false;
    long long bestScore = 0;
    long long bestCost = 0;
    string bestIds;
    unsigned long long totalMasks = 1ULL << n;
    for (unsigned long long mask = 0; mask < totalMasks; mask += 1) {
        unsigned long long bits = mask;
        int count = 0;
        while (bits != 0) {
            count += static_cast<int>(bits & 1ULL);
            bits >>= 1;
        }
        if (count != static_cast<int>(size)) { continue; }
        long long power = 0;
        long long cost = 0;
        long long synergy = 0;
        set<string> roles;
        string ids;
        for (int index = 0; index < n; index += 1) {
            if ((mask & (1ULL << index)) == 0) { continue; }
            const ClassRec &rec = items[static_cast<size_t>(index)];
            power += rec.power;
            cost += rec.cost;
            synergy += rec.synergy;
            roles.insert(rec.role);
            if (!ids.empty()) { ids += ","; }
            ids += rec.id;
        }
        if (cost > budget) { continue; }
        long long score = power + synergy + roleBonus(static_cast<int>(roles.size()));
        bool better = !found || score > bestScore ||
            (score == bestScore && cost < bestCost) ||
            (score == bestScore && cost == bestCost && ids < bestIds);
        if (better) {
            found = true;
            bestScore = score;
            bestCost = cost;
            bestIds = ids;
        }
    }
    if (!found) { return "PARTY NONE"; }
    return "PARTY " + to_string(bestScore) + " " + to_string(bestCost) + " " + bestIds;
}
