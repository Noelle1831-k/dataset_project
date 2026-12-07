#include "app.hpp"
#include <algorithm>
#include <iostream>

struct RankRow {
    long long score;
    long long income;
    long long fid;
    std::string kind;
};

void cmd_rank(const State &state, const std::vector<std::string> &tokens) {
    if (!arity(tokens, 2)) {
        std::cout << "ERR SYNTAX\n";
        return;
    }
    long long k = 0;
    if (!parse_int(tokens[1], 1, 64, k)) {
        std::cout << "ERR ARG\n";
        return;
    }
    std::vector<RankRow> rows;
    for (const Facility &facility : state.facilities) {
        rows.push_back({fac_score(facility), facility.income, facility.fid, facility.kind});
    }
    std::sort(rows.begin(), rows.end(), [](const RankRow &a, const RankRow &b) {
        if (a.score != b.score) {
            return a.score > b.score;
        }
        if (a.income != b.income) {
            return a.income > b.income;
        }
        return a.fid < b.fid;
    });
    int count = static_cast<int>(std::min<long long>(k, rows.size()));
    std::cout << "RANK " << count << "\n";
    for (int i = 0; i < count; ++i) {
        std::cout << "R " << i + 1 << " " << rows[i].fid << " " << rows[i].kind << " "
                  << rows[i].score << " " << rows[i].income << "\n";
    }
}
