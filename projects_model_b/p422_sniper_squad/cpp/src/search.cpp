#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
int fieldValue(const Sniper &sniper, const string &field) {
    if (field == "skill") return sniper.skill;
    if (field == "stealth") return sniper.stealth;
    if (field == "cleared") return sniper.cleared;
    fail("range");
}
} // namespace

Selection engine::selectSnipers(const vector<Sniper> &snipers, const string &field,
                                int low, int high, bool descending, size_t limit) {
    vector<Sniper> matches;
    for (const Sniper &sniper : snipers) {
        int value = fieldValue(sniper, field);
        if (value >= low && value <= high) matches.push_back(sniper);
    }
    sort(matches.begin(), matches.end(), [&](const Sniper &left, const Sniper &right) {
        int a = fieldValue(left, field);
        int b = fieldValue(right, field);
        if (a != b) return descending ? a > b : a < b;
        return left.id < right.id;
    });
    Selection result;
    result.total = matches.size();
    size_t take = min(limit, matches.size());
    result.page.assign(matches.begin(), matches.begin() + take);
    return result;
}

Selection engine::leaderboardSnipers(const vector<Sniper> &snipers, const string &field,
                                     size_t limit) {
    vector<Sniper> ordered = snipers;
    sort(ordered.begin(), ordered.end(), [&](const Sniper &left, const Sniper &right) {
        int a = fieldValue(left, field);
        int b = fieldValue(right, field);
        if (a != b) return a > b;
        return left.id < right.id;
    });
    Selection result;
    result.total = ordered.size();
    size_t take = min(limit, ordered.size());
    result.page.assign(ordered.begin(), ordered.begin() + take);
    return result;
}
