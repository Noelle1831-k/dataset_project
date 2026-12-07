#include "app.hpp"

// Leaderboard ordering with deterministic secondary keys.

namespace ranking {

static bool rowLess(const RankRow &a, const RankRow &b) {
    if (a.total != b.total) {
        return a.total < b.total;
    }
    return a.id < b.id;
}

std::vector<RankRow> collect(const Garage &garage) {
    std::vector<RankRow> rows;
    for (std::size_t i = 0; i < garage.drivers.size(); i += 1) {
        const Driver &drv = garage.drivers[i];
        if (drv.best_total >= 0) {
            RankRow row;
            row.total = drv.best_total;
            row.id = drv.id;
            row.lap = drv.best_lap;
            rows.push_back(row);
        }
    }
    std::sort(rows.begin(), rows.end(), rowLess);
    return rows;
}

std::string doRank(const Garage &garage, const std::vector<std::string> &tokens) {
    int limit = DEFAULT_RANK_LIMIT;
    if (tokens.size() == 2) {
        if (!parser::parseInt(tokens[1], 1, 64, limit)) {
            return "ERR BAD_LIMIT";
        }
    } else if (tokens.size() != 1) {
        return "ERR SYNTAX";
    }
    std::vector<RankRow> rows = collect(garage);
    std::size_t count = rows.size();
    if (count > static_cast<std::size_t>(limit)) {
        count = static_cast<std::size_t>(limit);
    }
    std::string out = "RANK " + std::to_string(count);
    std::size_t pos = 0;
    while (pos < count) {
        out += "\n#" + std::to_string(pos + 1) + " " + rows[pos].id + " " +
               std::to_string(rows[pos].total) + " " + std::to_string(rows[pos].lap);
        pos += 1;
    }
    return out;
}

}
