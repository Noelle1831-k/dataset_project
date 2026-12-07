#include "app.hpp"

static bool rank_order(const Alert &left, const Alert &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.aid < right.aid;
}

std::vector<std::string> apply_top(Store &store,
                                   const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() != 1) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int limit = 0;
    if (!parse_int(args[0], limit)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (limit < 1 || limit > 1000) {
        out.push_back("ERR RANGE");
        return out;
    }
    std::vector<Alert> pool = store_active(store);
    std::sort(pool.begin(), pool.end(), rank_order);
    if (limit > static_cast<int>(pool.size())) {
        limit = static_cast<int>(pool.size());
    }
    out.push_back("TOP " + std::to_string(limit));
    int rank = 0;
    while (rank < limit) {
        const Alert &alert = pool[rank];
        rank += 1;
        out.push_back("RANK " + std::to_string(rank) + " " + alert.aid + " " +
                      std::to_string(alert.score));
    }
    return out;
}
