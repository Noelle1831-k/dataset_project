#include "app.hpp"

bool rank_compare(const RankRow &a, const RankRow &b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    return a.eid < b.eid;
}

std::vector<RankRow> rank_rows(Store &store, int min_sev) {
    std::vector<Event *> filtered = query_by_severity(store, min_sev);
    std::map<std::string, int> counts = src_counts(query_collect(store));
    std::vector<RankRow> rows;
    for (size_t i = 0; i < filtered.size(); i += 1) {
        RankRow row;
        row.score = risk_hundredths(*filtered[i], counts);
        row.eid = filtered[i]->eid;
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), rank_compare);
    return rows;
}

std::vector<RankRow> top_k(std::vector<RankRow> rows, int limit) {
    if (limit <= 0 || limit >= static_cast<int>(rows.size())) {
        return rows;
    }
    rows.resize(static_cast<size_t>(limit));
    return rows;
}
