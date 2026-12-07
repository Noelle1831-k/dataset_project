#include "app.hpp"

namespace analytics {

int medianOf(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    int size = static_cast<int>(values.size());
    int mid = size / 2;
    if (size % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

int maxOf(const std::vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    int best = values[0];
    for (std::size_t i = 1; i < values.size(); i += 1) {
        if (values[i] > best) {
            best = values[i];
        }
    }
    return best;
}

Agg collapse(const State &state) {
    Agg agg;
    agg.shots = 0;
    agg.kills = 0;
    agg.misses = 0;
    agg.accuracy = 0;
    agg.score = 0;
    agg.value = 0;
    agg.mean = 0;
    agg.median = 0;
    agg.best = 0;
    for (std::size_t i = 0; i < state.snipers.size(); i += 1) {
        agg.kills += state.snipers[i].kills;
        agg.misses += state.snipers[i].misses;
        agg.score += state.snipers[i].score;
    }
    agg.shots = agg.kills + agg.misses;
    if (agg.shots > 0) {
        agg.accuracy = agg.kills * 10000 / agg.shots;
    }
    std::vector<int> values;
    for (std::size_t i = 0; i < state.targets.size(); i += 1) {
        if (state.targets[i].state == "ELIMINATED") {
            values.push_back(state.targets[i].value);
        }
    }
    for (std::size_t i = 0; i < values.size(); i += 1) {
        agg.value += values[i];
    }
    if (!values.empty()) {
        agg.mean = agg.value / static_cast<int>(values.size());
    }
    agg.median = medianOf(values);
    agg.best = maxOf(values);
    return agg;
}

std::vector<std::string> queryStats(const State &state) {
    Agg agg = collapse(state);
    std::string top = ranking::leader(state);
    std::vector<std::string> out;
    out.push_back("STATS shots " + std::to_string(agg.shots) + " kills " +
                  std::to_string(agg.kills) + " misses " + std::to_string(agg.misses) +
                  " accuracy " + std::to_string(agg.accuracy));
    out.push_back("STATS score " + std::to_string(agg.score) + " value " +
                  std::to_string(agg.value));
    out.push_back("STATS mean " + std::to_string(agg.mean) + " median " +
                  std::to_string(agg.median) + " best " + std::to_string(agg.best));
    out.push_back("STATS alert " + std::to_string(state.alert) + " status " + state.status +
                  " top " + top);
    return out;
}

}
