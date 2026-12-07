#include "common.hpp"

namespace engine {
OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Result OperationEngine::registerExperiment(const std::string &id, const std::string &field, int tier) {
    if (registry_.find(id) != nullptr) return {Status::Duplicate, ""};
    const Experiment experiment = makeExperiment(id, field, tier);
    if (!registry_.add(experiment)) return {Status::Limit, ""};
    return {Status::Ok, "OK REGISTER " + id};
}

Result OperationEngine::run(const std::string &id, i64 samples) {
    Experiment *experiment = registry_.find(id);
    if (experiment == nullptr) return {Status::NotFound, ""};
    if (experiment->state == ExperimentState::Removed ||
        experiment->state == ExperimentState::Verified) {
        return {Status::State, ""};
    }
    if (experiment->runs >= 20 || experiment->samples + samples > 3000) {
        return {Status::Limit, ""};
    }
    if (!journal_.record(*experiment)) return {Status::Limit, ""};
    const i64 gain = applyRun(*experiment, samples);
    return {Status::Ok, "OK RUN " + id + " gain=" + std::to_string(gain) +
            " score=" + std::to_string(experiment->score) +
            " status=" + stateName(experiment->state)};
}

Result OperationEngine::update(const std::string &id, int tier) {
    Experiment *experiment = registry_.find(id);
    if (experiment == nullptr) return {Status::NotFound, ""};
    if (experiment->state == ExperimentState::Removed ||
        experiment->state == ExperimentState::Verified) {
        return {Status::State, ""};
    }
    if (experiment->tier == tier) return {Status::Noop, ""};
    if (!journal_.record(*experiment)) return {Status::Limit, ""};
    experiment->tier = tier;
    experiment->revision += 1;
    return {Status::Ok, "OK UPDATE " + id + " tier=" + std::to_string(tier) +
            " rev=" + std::to_string(experiment->revision)};
}

Result OperationEngine::remove(const std::string &id) {
    Experiment *experiment = registry_.find(id);
    if (experiment == nullptr) return {Status::NotFound, ""};
    if (experiment->state == ExperimentState::Removed) return {Status::State, ""};
    if (!journal_.record(*experiment)) return {Status::Limit, ""};
    experiment->state = ExperimentState::Removed;
    experiment->revision += 1;
    return {Status::Ok, "OK REMOVE " + id + " rev=" + std::to_string(experiment->revision)};
}

Result OperationEngine::rollback(const std::string &id) {
    if (registry_.find(id) == nullptr) return {Status::NotFound, ""};
    Experiment restored;
    if (!journal_.restore(id, restored)) return {Status::Empty, ""};
    registry_.put(restored);
    return {Status::Ok, "OK ROLLBACK " + id + " rev=" + std::to_string(restored.revision) +
            " status=" + stateName(restored.state)};
}
}  // namespace engine
