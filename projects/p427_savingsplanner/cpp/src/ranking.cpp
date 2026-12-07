#include "app.hpp"

struct RankRow {
    Account *acc;
    long long bps;
    long long balance;
    std::string id;
};

static bool rank_less(const RankRow &a, const RankRow &b) {
    if (a.bps != b.bps) {
        return a.bps > b.bps;
    }
    if (a.balance != b.balance) {
        return a.balance > b.balance;
    }
    return a.id < b.id;
}

std::vector<std::string> render_top(Store &store, long long limit) {
    std::vector<RankRow> rows;
    std::vector<Account *> all = store.snapshot();
    for (std::size_t i = 0; i < all.size(); i += 1) {
        RankRow row;
        row.acc = all[i];
        row.bps = progress_bps(all[i]->balance, all[i]->target);
        row.balance = all[i]->balance;
        row.id = all[i]->id;
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), rank_less);
    long long take = limit;
    if (take > static_cast<long long>(rows.size())) {
        take = static_cast<long long>(rows.size());
    }
    std::vector<std::string> lines;
    lines.push_back("TOPLIST " + std::to_string(take));
    long long pos = 1;
    while (pos <= take) {
        const RankRow &row = rows[static_cast<std::size_t>(pos - 1)];
        lines.push_back("TOP " + std::to_string(pos) + " " + row.id + " "
                        + std::to_string(row.bps) + " " + std::to_string(row.balance));
        pos += 1;
    }
    return lines;
}
