#include "common.hpp"

#include <algorithm>
#include <numeric>

namespace engine {

Summary summarize(const std::vector<Player>& players) {
    std::vector<int> active_hp;
    active_hp.reserve(players.size());
    for (const Player& player : players) {
        if (player.status == Status::Active) {
            active_hp.push_back(player.hp);
        }
    }

    Summary summary;
    if (!active_hp.empty()) {
        const long long total =
            std::accumulate(active_hp.begin(), active_hp.end(), 0LL);
        summary.mean_hp = static_cast<int>(total /
                                          static_cast<long long>(active_hp.size()));
        std::sort(active_hp.begin(), active_hp.end());
        const std::size_t middle = active_hp.size() / 2;
        if (active_hp.size() % 2 == 1) {
            summary.median_hp = active_hp[middle];
        } else {
            summary.median_hp = (active_hp[middle - 1] + active_hp[middle]) / 2;
        }
    }

    for (const Player& player : players) {
        summary.top_score = std::max(summary.top_score, player.score());
    }
    return summary;
}

std::string render_stats(const OperationEngine& engine) {
    const std::vector<Player>& players = engine.registry.players;
    const Summary summary = summarize(players);
    const Counters& count = engine.counters;
    return "STATS roster=" + std::to_string(players.size()) +
           " active=" + std::to_string(engine.registry.active_count()) +
           " down=" + std::to_string(engine.registry.down_count()) +
           " mean_hp=" + std::to_string(summary.mean_hp) +
           " median_hp=" + std::to_string(summary.median_hp) +
           " top_score=" + std::to_string(summary.top_score) +
           " registered=" + std::to_string(count.total_registered) +
           " removed=" + std::to_string(count.total_removed) +
           " strikes=" + std::to_string(count.total_strikes) +
           " damage=" + std::to_string(count.total_damage) +
           " kos=" + std::to_string(count.knockouts) +
           " journal=" + std::to_string(engine.journal.history_size());
}

std::vector<std::string> render_rank(const std::vector<const Player*>& players,
                                     const std::string& mode) {
    std::vector<std::string> lines;
    lines.reserve(players.size() + 1);
    lines.push_back("RANK count=" + std::to_string(players.size()) +
                    " sort=" + mode);
    int position = 1;
    for (const Player* player : players) {
        lines.push_back(
            "#" + std::to_string(position) + " id=" + player->pid +
            " score=" + std::to_string(player->score()) +
            " wins=" + std::to_string(player->wins) +
            " damage=" + std::to_string(player->damage) +
            " hp=" + std::to_string(player->hp) +
            " status=" +
            (player->status == Status::Active ? "ACTIVE" : "DOWN"));
        ++position;
    }
    return lines;
}

}  // namespace engine
