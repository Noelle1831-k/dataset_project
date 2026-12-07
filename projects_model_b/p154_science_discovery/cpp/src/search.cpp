#include "common.hpp"

namespace engine {
Status buildQuery(const Pairs &pairs, Query &query) {
    auto field = pairs.find("field");
    if (field != pairs.end()) {
        if (!validField(field->second)) return Status::Field;
        query.hasField = true;
        query.field = field->second;
    }
    auto state = pairs.find("status");
    if (state != pairs.end()) {
        if (!validStateName(state->second)) return Status::BadState;
        query.hasState = true;
        query.state = state->second;
    }
    auto minimum = pairs.find("min");
    if (minimum != pairs.end()) {
        if (!parseInteger(minimum->second, 0, 1000000000, query.minScore)) return Status::Range;
    }
    auto sort = pairs.find("sort");
    if (sort != pairs.end()) {
        if (sort->second != "score" && sort->second != "id") return Status::BadArg;
        query.sort = sort->second;
    }
    auto limit = pairs.find("limit");
    if (limit != pairs.end()) {
        i64 value = 0;
        if (!parseInteger(limit->second, 1, 50, value)) return Status::Range;
        query.limit = static_cast<int>(value);
    }
    return Status::Ok;
}

FilterResult filterExperiments(const Registry &registry, const Query &query) {
    FilterResult result;
    std::vector<Experiment> candidates;
    for (const Experiment &experiment : registry.all()) {
        if (!query.hasState) {
            if (experiment.state == ExperimentState::Removed) continue;
        } else if (stateName(experiment.state) != query.state) {
            continue;
        }
        if (query.hasField && experiment.field != query.field) continue;
        if (experiment.score < query.minScore) continue;
        candidates.push_back(experiment);
    }
    if (query.sort == "id") {
        std::sort(candidates.begin(), candidates.end(),
                  [](const Experiment &a, const Experiment &b) { return a.id < b.id; });
    } else {
        std::sort(candidates.begin(), candidates.end(),
                  [](const Experiment &a, const Experiment &b) {
                      if (a.score != b.score) return a.score > b.score;
                      return a.id < b.id;
                  });
    }
    result.total = static_cast<int>(candidates.size());
    const size_t shown = std::min(candidates.size(), static_cast<size_t>(query.limit));
    result.rows.assign(candidates.begin(), candidates.begin() + shown);
    return result;
}

std::vector<std::string> renderFilter(const FilterResult &result) {
    std::vector<std::string> lines;
    lines.push_back("COUNT " + std::to_string(result.total));
    for (const Experiment &experiment : result.rows) {
        lines.push_back("EXP " + experiment.id + " " + experiment.field + " " +
                        std::to_string(experiment.tier) + " " + stateName(experiment.state) + " " +
                        std::to_string(experiment.score) + " " + std::to_string(experiment.samples) +
                        " " + std::to_string(experiment.runs) + " " +
                        std::to_string(experiment.revision));
    }
    return lines;
}
}  // namespace engine
