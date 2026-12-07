#include "common.hpp"

namespace engine {

std::string grade_for(i64 bp) {
    if (bp >= 9000) {
        return "EXEMPLARY";
    }
    if (bp >= 7000) {
        return "PROFICIENT";
    }
    if (bp >= 5000) {
        return "PASS";
    }
    return "REMEDIAL";
}

Stats compute_stats(const std::vector<Body> &bodies) {
    Stats stats;
    stats.count = static_cast<i64>(bodies.size());
    if (bodies.empty()) {
        return stats;
    }
    i64 total = 0;
    std::vector<i64> orbits;
    std::vector<i64> hazards;
    for (std::size_t i = 0; i < bodies.size(); ++i) {
        total += bodies[i].hazard;
        orbits.push_back(bodies[i].orbit);
        hazards.push_back(bodies[i].hazard);
    }
    stats.avg_hazard = total / stats.count;
    std::sort(orbits.begin(), orbits.end());
    i64 mid = stats.count / 2;
    if (stats.count % 2 == 1) {
        stats.median_orbit = orbits[static_cast<std::size_t>(mid)];
    } else {
        stats.median_orbit =
            (orbits[static_cast<std::size_t>(mid - 1)] + orbits[static_cast<std::size_t>(mid)]) / 2;
    }
    std::sort(hazards.begin(), hazards.end());
    i64 rank = (9 * stats.count + 9) / 10;
    stats.p90_hazard = hazards[static_cast<std::size_t>(rank - 1)];
    return stats;
}

std::string render_report(const Registry &registry) {
    std::vector<Body> bodies = registry.values();
    Stats stats = compute_stats(bodies);
    std::string out = "REPORT " + std::to_string(stats.count);
    for (int i = 0; i < KIND_COUNT; ++i) {
        out += " " + std::to_string(registry.kind_count(KINDS[i]));
    }
    out += " " + std::to_string(stats.avg_hazard);
    out += " " + std::to_string(stats.median_orbit);
    out += " " + std::to_string(stats.p90_hazard);
    return out;
}

}  // namespace engine
