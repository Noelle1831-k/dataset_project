#include "common.hpp"

namespace engine {
namespace {
struct FieldDef { const char *name; int weight; };
const FieldDef kFields[] = {
    {"physics", 5}, {"chemistry", 4}, {"biology", 3}, {"astronomy", 6}, {"geology", 2}
};
constexpr i64 kVerifyScore = 2000;
}

bool validField(const std::string &field) {
    for (const FieldDef &entry : kFields) {
        if (field == entry.name) return true;
    }
    return false;
}

int fieldWeight(const std::string &field) {
    for (const FieldDef &entry : kFields) {
        if (field == entry.name) return entry.weight;
    }
    return 0;
}

Experiment makeExperiment(const std::string &id, const std::string &field, int tier) {
    Experiment experiment;
    experiment.id = id;
    experiment.field = field;
    experiment.tier = tier;
    return experiment;
}

std::string stateName(ExperimentState state) {
    switch (state) {
        case ExperimentState::Open: return "OPEN";
        case ExperimentState::Active: return "ACTIVE";
        case ExperimentState::Verified: return "VERIFIED";
        case ExperimentState::Removed: return "REMOVED";
    }
    return "UNKNOWN";
}

bool validStateName(const std::string &name) {
    return name == "OPEN" || name == "ACTIVE" || name == "VERIFIED" || name == "REMOVED";
}

ExperimentState stateForScore(i64 score) {
    if (score >= kVerifyScore) return ExperimentState::Verified;
    if (score > 0) return ExperimentState::Active;
    return ExperimentState::Open;
}

i64 applyRun(Experiment &experiment, i64 amount) {
    const i64 gain = amount * (fieldWeight(experiment.field) + experiment.tier);
    experiment.score += gain;
    experiment.samples += amount;
    experiment.runs += 1;
    experiment.state = stateForScore(experiment.score);
    experiment.revision += 1;
    return gain;
}
}  // namespace engine
