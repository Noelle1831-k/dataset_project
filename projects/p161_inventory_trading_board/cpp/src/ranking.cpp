#include "app.hpp"

namespace {

bool rank_compare(const Player *left, const Player *right) {
    if (left->revenue != right->revenue) {
        return left->revenue > right->revenue;
    }
    ll left_avg = left->avg_x100();
    ll right_avg = right->avg_x100();
    if (left_avg != right_avg) {
        return left_avg > right_avg;
    }
    if (left->trades != right->trades) {
        return left->trades > right->trades;
    }
    return compare_ids(left->pid, right->pid) < 0;
}

}

std::string rank_sellers(Board &board,
                         const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    ll limit = 0;
    if (!bounded_int(args[0], 0, 1000000000, limit)) {
        return "ERR ARG";
    }
    std::vector<const Player *> sellers;
    for (auto it = board.players.begin(); it != board.players.end(); ++it) {
        if (it->second.revenue > 0) {
            sellers.push_back(&it->second);
        }
    }
    std::sort(sellers.begin(), sellers.end(), rank_compare);
    ll shown = limit;
    if (shown > static_cast<ll>(sellers.size())) {
        shown = static_cast<ll>(sellers.size());
    }
    std::string output = "RANK " + std::to_string(shown);
    ll pos = 0;
    while (pos < shown) {
        const Player *player = sellers[static_cast<std::size_t>(pos)];
        output += "\n" + std::to_string(pos + 1) + " " + player->pid +
                  " " + std::to_string(player->revenue) + " " +
                  std::to_string(player->trades) + " " +
                  std::to_string(player->avg_x100());
        pos += 1;
    }
    return output;
}
