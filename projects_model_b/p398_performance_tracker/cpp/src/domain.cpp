#include "common.hpp"

namespace engine {

const std::vector<std::string> &dom_metrics() {
    static const std::vector<std::string> metrics{"speed", "agility", "accuracy"};
    return metrics;
}

std::size_t dom_metric_index(const std::string &metric) {
    const auto &metrics = dom_metrics();
    for (std::size_t i = 0; i < metrics.size(); ++i) {
        if (metrics[i] == metric) {
            return i;
        }
    }
    return 0;
}

std::string dom_metric_name(std::size_t index) {
    const auto &metrics = dom_metrics();
    return index < metrics.size() ? metrics[index] : metrics[0];
}

i64 Player::total() const {
    i64 sum = 0;
    for (i64 value : metrics) {
        sum += value;
    }
    return sum;
}

std::string Player::best_metric() const {
    const auto &metrics = dom_metrics();
    std::string best = metrics[0];
    i64 best_score = metrics[0] == "speed" ? this->metrics[0] : 0;
    for (std::size_t i = 0; i < metrics.size(); ++i) {
        i64 score = this->metrics[i];
        if (score > best_score || (score == best_score && metrics[i] < best)) {
            best = metrics[i];
            best_score = score;
        }
    }
    return best;
}

i64 dom_total(const Player &player) {
    return player.total();
}

std::string dom_best_metric(const Player &player) {
    return player.best_metric();
}

std::string dom_band(i64 total) {
    if (total >= 240) {
        return "elite";
    }
    if (total >= 180) {
        return "steady";
    }
    return "developing";
}

std::array<i64, 3> dom_snapshot(const Player &player) {
    return player.metrics;
}

void dom_restore(Player &player, const std::array<i64, 3> &snap) {
    player.metrics = snap;
}

Player dom_build(const std::string &name, const std::string &sport) {
    Player player;
    player.name = name;
    player.sport = sport;
    player.metrics = {0, 0, 0};
    return player;
}

} // namespace engine
