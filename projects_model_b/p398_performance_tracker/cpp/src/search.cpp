#include "common.hpp"

namespace engine {

std::vector<Player *> srch_order(const std::vector<Player *> &players,
                                 const std::string &metric) {
    std::vector<Player *> ordered = players;
    std::size_t index = dom_metric_index(metric);
    std::sort(ordered.begin(), ordered.end(),
              [index](const Player *left, const Player *right) {
                  i64 left_score = left->metrics[index];
                  i64 right_score = right->metrics[index];
                  if (left_score != right_score) {
                      return left_score > right_score;
                  }
                  return left->name < right->name;
              });
    return ordered;
}

SearchResult srch_filter(Registry &registry, const std::string &metric, i64 minimum,
                         const std::string &sport, std::size_t limit) {
    std::size_t index = dom_metric_index(metric);
    std::vector<Player *> matches;
    for (Player *player : registry.all_players()) {
        if (player->metrics[index] >= minimum &&
            (sport == "*" || player->sport == sport)) {
            matches.push_back(player);
        }
    }
    std::vector<Player *> ordered = srch_order(matches, metric);
    std::size_t shown = std::min(limit, ordered.size());
    SearchResult result;
    result.players.assign(ordered.begin(), ordered.begin() + static_cast<long>(shown));
    result.matched = ordered.size();
    return result;
}

SearchResult srch_leaderboard(Registry &registry, const std::string &metric,
                              std::size_t top) {
    std::vector<Player *> ordered = srch_order(registry.all_players(), metric);
    std::size_t shown = std::min(top, ordered.size());
    SearchResult result;
    result.players.assign(ordered.begin(), ordered.begin() + static_cast<long>(shown));
    result.matched = ordered.size();
    return result;
}

std::string srch_entry_text(const std::vector<Player *> &players,
                            const std::string &metric) {
    if (players.empty()) {
        return "-";
    }
    std::size_t index = dom_metric_index(metric);
    std::string text;
    for (std::size_t i = 0; i < players.size(); ++i) {
        if (i > 0) {
            text += ",";
        }
        text += players[i]->name + ":" + std::to_string(players[i]->metrics[index]);
    }
    return text;
}

} // namespace engine
