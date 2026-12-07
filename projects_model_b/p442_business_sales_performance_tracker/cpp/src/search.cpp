#include "common.hpp"
using namespace std;
using namespace engine;

vector<Sale> engine::srch_filter(const Registry& registry, const string& region,
                                 const string& status, i64 low, i64 high) {
    vector<Sale> chosen;
    for (const auto& entry : registry.records) {
        const Sale& sale = entry.second;
        if (region != "ANY" && sale.region != region) continue;
        if (status != "ANY" && (sale.closed ? "CLOSED" : "OPEN") != status) continue;
        if (sale.amount < low || sale.amount > high) continue;
        chosen.push_back(sale);
    }
    return chosen;
}

vector<BoardRow> engine::srch_leaderboard(const Registry& registry, size_t limit) {
    map<string, BoardRow> totals;
    for (const auto& entry : registry.records) {
        const Sale& sale = entry.second;
        if (!sale.closed) continue;
        BoardRow& row = totals[sale.rep];
        row.rep = sale.rep;
        row.revenue += sale.amount;
        row.deals += 1;
    }
    vector<BoardRow> rows;
    for (const auto& entry : totals) rows.push_back(entry.second);
    sort(rows.begin(), rows.end(), [](const BoardRow& left, const BoardRow& right) {
        if (left.revenue != right.revenue) return left.revenue > right.revenue;
        return left.rep < right.rep;
    });
    if (rows.size() > limit) rows.resize(limit);
    return rows;
}
