#include "common.hpp"
using namespace std;
namespace engine {
vector<Strategy> ranked(const vector<Strategy>& items) {
    vector<Strategy> rows = items;
    sort(rows.begin(), rows.end(), [](const Strategy& a, const Strategy& b) {
        if (a.rate != b.rate) return a.rate > b.rate;
        if (a.games != b.games) return a.games > b.games;
        return a.id < b.id;
    });
    return rows;
}
vector<Strategy> filterItems(const vector<Strategy>& items, const string& archetype) {
    vector<Strategy> chosen;
    for (const Strategy& item : items) {
        if (archetype == "ALL" || item.archetype == archetype) chosen.push_back(item);
    }
    return ranked(chosen);
}
size_t countItems(const vector<Strategy>& items) {
    size_t total = 0;
    for (const Strategy& item : items) {
        (void)item;
        total += 1;
    }
    return total;
}
vector<Strategy> topK(const vector<Strategy>& items, i64 k) {
    vector<Strategy> rows = ranked(items);
    if (k <= 0) return {};
    size_t limit = min(static_cast<size_t>(k), rows.size());
    rows.resize(limit);
    return rows;
}
string rowText(const Strategy& item) {
    ostringstream out;
    out << item.id << " rate=" << item.rate << " games=" << item.games << " wins=" << item.wins;
    return out.str();
}
}
