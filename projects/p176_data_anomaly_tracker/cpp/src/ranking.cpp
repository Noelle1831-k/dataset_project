#include "app.hpp"
#include <algorithm>

struct RankRow {
    std::string id;
    long long unacked;
    long long total;
    long long score;
};

bool by_rank(const RankRow &left, const RankRow &right) {
    if (left.unacked != right.unacked) {
        return left.unacked > right.unacked;
    }
    if (left.total != right.total) {
        return left.total > right.total;
    }
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.id < right.id;
}

std::string rank_series(State &state, const std::vector<std::string> &parts) {
    if (parts.size() != 2) {
        return "ERR SYNTAX";
    }
    bool ok = false;
    long long limit = parse_int(parts[1], &ok);
    if (!ok) {
        return "ERR ARG";
    }
    if (limit < 1 || limit > 100) {
        return "ERR RANGE";
    }
    if (state.series.empty()) {
        return "OK RANK none";
    }
    std::vector<RankRow> rows;
    for (auto it = state.series.begin(); it != state.series.end(); ++it) {
        RankRow row;
        row.id = it->first;
        row.unacked = 0;
        row.total = 0;
        row.score = 0;
        for (std::size_t i = 0; i < state.anomalies.size(); i += 1) {
            const Anomaly &anomaly = state.anomalies[i];
            if (anomaly.sid != row.id) {
                continue;
            }
            row.total += 1;
            row.score += anomaly.score;
            if (!anomaly.acked) {
                row.unacked += 1;
            }
        }
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), by_rank);
    std::string out;
    std::size_t count = static_cast<std::size_t>(limit);
    if (count > rows.size()) {
        count = rows.size();
    }
    for (std::size_t i = 0; i < count; i += 1) {
        if (i > 0) {
            out += "\n";
        }
        out += "RANK " + rows[i].id + " " + std::to_string(rows[i].unacked);
        out += " " + std::to_string(rows[i].total);
        out += " " + std::to_string(rows[i].score);
    }
    return out;
}
