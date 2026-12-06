#include "app.hpp"

std::vector<RepRow> aggregate_reps(Store &store, bool has_region, const std::string &region) {
    std::map<std::string, RepRow> totals;
    std::vector<int> ids = sorted_ids(store);
    for (std::size_t i = 0; i < ids.size(); i += 1) {
        Record rec = require_record(store, ids[i]);
        if (has_region && rec.region != region) {
            continue;
        }
        std::map<std::string, RepRow>::iterator it = totals.find(rec.rep);
        if (it == totals.end()) {
            RepRow row = RepRow{rec.rep, static_cast<long long>(rec.amount),
                                static_cast<long long>(rec.units), 1};
            totals[rec.rep] = row;
        } else {
            it->second.total += static_cast<long long>(rec.amount);
            it->second.units += static_cast<long long>(rec.units);
            it->second.count += 1;
        }
    }
    std::vector<RepRow> rows;
    for (std::map<std::string, RepRow>::iterator it = totals.begin(); it != totals.end(); ++it) {
        rows.push_back(it->second);
    }
    return rows;
}

void rank_rows(std::vector<RepRow> &rows) {
    std::sort(rows.begin(), rows.end(), [](const RepRow &left, const RepRow &right) {
        if (left.total != right.total) {
            return left.total > right.total;
        }
        if (left.units != right.units) {
            return left.units > right.units;
        }
        return left.rep < right.rep;
    });
}

std::vector<RepRow> top_k(std::vector<RepRow> &rows, int k) {
    rank_rows(rows);
    if (k >= static_cast<int>(rows.size())) {
        return rows;
    }
    return std::vector<RepRow>(rows.begin(), rows.begin() + k);
}

void apply_rank(Store &store, const std::vector<std::string> &tokens, std::vector<std::string> &out) {
    std::size_t n = expect_range(tokens, 2, 3);
    int k = parse_limit(tokens[1]);
    bool has_region = false;
    std::string region;
    if (n == 3) {
        region = parse_region(tokens[2]);
        has_region = true;
    }
    std::vector<RepRow> rows = aggregate_reps(store, has_region, region);
    std::vector<RepRow> chosen = top_k(rows, k);
    out.push_back("RANK " + std::to_string(chosen.size()));
    int pos = 1;
    for (std::size_t i = 0; i < chosen.size(); i += 1) {
        const RepRow &row = chosen[i];
        std::string line = "POS " + std::to_string(pos) + " " + row.rep + " " +
                           std::to_string(row.total) + " " + std::to_string(row.units);
        out.push_back(line);
        pos += 1;
    }
}
