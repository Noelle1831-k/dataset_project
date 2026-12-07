#include "app.hpp"

namespace tg {

std::vector<RankRow> rankingRows(const Store &store) {
    std::vector<RankRow> rows;
    std::vector<std::string> ids = store.ids();
    for (std::size_t i = 0; i < ids.size(); ++i) {
        const Layer &layer = store.layers.at(ids[i]);
        Totals summary = totals(layer);
        RankRow row;
        row.total = summary.total;
        row.high = summary.high;
        row.low = summary.low;
        row.distinct = distinctCount(layer);
        row.id = ids[i];
        rows.push_back(row);
    }
    return rows;
}

bool rankBefore(const RankRow &left, const RankRow &right) {
    if (left.total != right.total) {
        return left.total > right.total;
    }
    if (left.high != right.high) {
        return left.high > right.high;
    }
    return left.id < right.id;
}

std::string rankLine(const Store &store, int limit) {
    std::vector<RankRow> rows = rankingRows(store);
    std::sort(rows.begin(), rows.end(), rankBefore);
    int take = limit;
    if (take > static_cast<int>(rows.size())) {
        take = static_cast<int>(rows.size());
    }
    std::vector<std::string> parts;
    parts.push_back(std::to_string(take));
    for (int i = 0; i < take; ++i) {
        parts.push_back(rows[static_cast<std::size_t>(i)].id);
        parts.push_back(std::to_string(rows[static_cast<std::size_t>(i)].total));
        parts.push_back(std::to_string(rows[static_cast<std::size_t>(i)].high));
        parts.push_back(std::to_string(rows[static_cast<std::size_t>(i)].distinct));
    }
    return okLine("RANK", parts);
}

}
