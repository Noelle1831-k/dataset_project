#include "common.hpp"

using namespace std;

namespace engine {

bool srch_metric_value(const Pilot &pilot, const string &metric, i64 &value) {
    if (metric == "score") {
        value = pilot.score;
    } else if (metric == "kills") {
        value = pilot.kills;
    } else if (metric == "hull") {
        value = pilot.hull;
    } else {
        return false;
    }
    return true;
}

vector<const Pilot *> srch_rank(const Registry &registry, const string &metric,
                               i64 limit) {
    vector<const Pilot *> ordered;
    for (const auto &entry : registry.pilots) {
        ordered.push_back(&entry.second);
    }
    sort(ordered.begin(), ordered.end(), [&metric](const Pilot *left,
                                                   const Pilot *right) {
        i64 left_value = 0;
        i64 right_value = 0;
        srch_metric_value(*left, metric, left_value);
        srch_metric_value(*right, metric, right_value);
        if (left_value != right_value) return left_value > right_value;
        return left->ident < right->ident;
    });
    if (static_cast<i64>(ordered.size()) > limit) {
        ordered.resize(static_cast<size_t>(limit));
    }
    return ordered;
}

i64 srch_active_count(const Registry &registry) {
    i64 total = 0;
    for (const auto &entry : registry.pilots) {
        const Pilot &pilot = entry.second;
        if (pilot.status == PilotState::Active && pilot.hull > 0) ++total;
    }
    return total;
}

i64 srch_count_status(const Registry &registry, SectorState status) {
    i64 total = 0;
    for (const auto &entry : registry.sectors) {
        if (entry.second.status == status) ++total;
    }
    return total;
}

i64 srch_total_power(const Registry &registry) {
    i64 total = 0;
    for (const auto &entry : registry.pilots) {
        const Pilot &pilot = entry.second;
        if (pilot.status == PilotState::Active && pilot.hull > 0) {
            total += pilot.ship * pilot.hull;
        }
    }
    return total;
}

}  // namespace engine
