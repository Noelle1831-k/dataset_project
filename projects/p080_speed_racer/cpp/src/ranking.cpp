#include "app.hpp"

struct RankRow {
    long long score;
    std::string cid;
};

static bool rank_order(const RankRow &left, const RankRow &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.cid < right.cid;
}

std::vector<std::string> cmd_rank(const State &state, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return {"ERR ARGS"};
    }
    std::vector<RankRow> rows;
    for (size_t i = 0; i < state.cars.size(); i += 1) {
        const Race *race = best_race(state, state.cars[i].cid);
        if (race == NULL) {
            continue;
        }
        RankRow row;
        row.score = race_score(race->total, state.cars[i].mass);
        row.cid = state.cars[i].cid;
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), rank_order);
    std::ostringstream head;
    head << "RANK " << rows.size();
    std::vector<std::string> lines;
    lines.push_back(head.str());
    int pos = 1;
    while (pos <= (int)rows.size()) {
        std::ostringstream out;
        out << "RANK " << pos << " " << rows[pos - 1].cid << " " << rows[pos - 1].score;
        lines.push_back(out.str());
        pos += 1;
    }
    return lines;
}
