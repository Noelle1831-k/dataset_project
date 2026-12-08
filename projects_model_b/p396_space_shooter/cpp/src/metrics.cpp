#include "common.hpp"

namespace engine {
std::vector<std::string> render_state(const Registry& reg) {
    const Ship& ship = reg.ship;
    const std::pair<i64, i64> counts = reg.counters();
    return {"STATE x=" + std::to_string(ship.x) + " y=" + std::to_string(ship.y) +
            " power=" + std::to_string(ship.power) + " hull=" + std::to_string(ship.hull) +
            " shield=" + std::to_string(ship.shield) + " fuel=" + std::to_string(ship.fuel) +
            " credits=" + std::to_string(ship.credits) + " score=" + std::to_string(ship.score) +
            " kills=" + std::to_string(ship.kills) + " active=" + std::to_string(counts.first)};
}

std::vector<std::string> render_stats(const Registry& reg) {
    const std::pair<i64, i64> counts = reg.counters();
    std::vector<i64> hps;
    for (const Enemy& enemy : reg.ordered()) {
        if (enemy.status == "active") hps.push_back(enemy.hp);
    }
    std::sort(hps.begin(), hps.end());
    i64 total = 0;
    for (i64 value : hps) total += value;
    const std::size_t count = hps.size();
    const i64 mean = count == 0 ? 0 : total / static_cast<i64>(count);
    i64 median = 0;
    if (count % 2 == 1) {
        median = hps[count / 2];
    } else if (count > 0) {
        median = (hps[count / 2 - 1] + hps[count / 2]) / 2;
    }
    const i64 maximum = count == 0 ? 0 : hps.back();
    const i64 minimum = count == 0 ? 0 : hps.front();
    const i64 ratio = reg.spawned == 0 ? 0 : reg.ship.kills * 10000 / reg.spawned;
    return {"STATS spawned=" + std::to_string(reg.spawned) +
            " active=" + std::to_string(counts.first) +
            " destroyed=" + std::to_string(counts.second) +
            " kills=" + std::to_string(reg.ship.kills) +
            " score=" + std::to_string(reg.ship.score) +
            " credits=" + std::to_string(reg.ship.credits) +
            " fuel=" + std::to_string(reg.ship.fuel) +
            " meanhp=" + std::to_string(mean) + " medianhp=" + std::to_string(median) +
            " maxhp=" + std::to_string(maximum) + " minhp=" + std::to_string(minimum) +
            " killratio=" + std::to_string(ratio)};
}
}  // namespace engine
