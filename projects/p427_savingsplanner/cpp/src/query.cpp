#include "app.hpp"

static bool matches_prefix(const std::string &id, const std::string &prefix) {
    if (prefix == "-") {
        return true;
    }
    if (prefix.size() > id.size()) {
        return false;
    }
    return id.compare(0, prefix.size(), prefix) == 0;
}

std::vector<std::string> query_accounts(Store &store, const std::string &prefix) {
    std::vector<Account *> rows;
    std::vector<Account *> all = store.snapshot();
    for (std::size_t i = 0; i < all.size(); i += 1) {
        if (matches_prefix(all[i]->id, prefix)) {
            rows.push_back(all[i]);
        }
    }
    std::vector<std::string> lines;
    lines.push_back("QLIST " + std::to_string(rows.size()));
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        long long bps = progress_bps(rows[i]->balance, rows[i]->target);
        lines.push_back("Q " + rows[i]->id + " " + std::to_string(rows[i]->balance)
                        + " " + std::to_string(rows[i]->target) + " "
                        + std::to_string(bps));
    }
    return lines;
}
