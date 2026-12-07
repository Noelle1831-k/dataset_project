#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::medianOf(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

Metrics engine::evaluateMetrics(const Registry &registry,
                                const Mission &mission) {
    vector<Agent> agents = registry.agentList();
    vector<i64> scores;
    for (const Agent &agent : agents) {
        scores.push_back(agent.score);
    }
    Metrics values;
    i64 totalTargets = registry.targetCount();
    i64 eliminated = registry.eliminatedTargets();
    values.agents = registry.agentCount();
    values.targets = totalTargets;
    values.active_targets = registry.activeTargets();
    values.eliminated = eliminated;
    values.silent_hits = mission.silent_hits;
    values.completion_bp = eliminated * 10000 / max(totalTargets, static_cast<i64>(1));
    values.average_score =
        registry.totalScore() / max(values.agents, static_cast<i64>(1));
    values.median_score = medianOf(scores);
    values.max_score = scores.empty() ? 0 : *max_element(scores.begin(), scores.end());
    values.efficiency_bp =
        mission.silent_hits * 10000 / max(mission.turn, static_cast<i64>(1));
    return values;
}

string engine::formatState(const Registry &registry, const Mission &mission) {
    return "STATE mission=" + mission.mission_id +
           " status=" + statusName(mission.status) +
           " security=" + to_string(mission.security) +
           " alert=" + to_string(mission.alert) +
           " alert_limit=" + to_string(mission.alert_limit) +
           " turn=" + to_string(mission.turn) +
           " turn_limit=" + to_string(mission.turn_limit) +
           " agents=" + to_string(registry.agentCount()) +
           " targets=" + to_string(registry.activeTargets()) + "/" +
           to_string(registry.targetCount()) +
           " score=" + to_string(registry.totalScore());
}

string engine::formatMetrics(const Registry &registry,
                             const Mission &mission) {
    Metrics values = evaluateMetrics(registry, mission);
    return "METRICS agents=" + to_string(values.agents) +
           " targets=" + to_string(values.targets) +
           " active_targets=" + to_string(values.active_targets) +
           " eliminated=" + to_string(values.eliminated) +
           " silent_hits=" + to_string(values.silent_hits) +
           " completion_bp=" + to_string(values.completion_bp) +
           " average_score=" + to_string(values.average_score) +
           " median_score=" + to_string(values.median_score) +
           " max_score=" + to_string(values.max_score) +
           " efficiency_bp=" + to_string(values.efficiency_bp);
}

vector<string> engine::formatLeaderboard(const vector<Agent> &rows) {
    vector<string> lines;
    lines.push_back("LEADERBOARD count=" + to_string(rows.size()));
    i64 rank = 1;
    for (const Agent &agent : rows) {
        lines.push_back("RANK " + to_string(rank) + " id=" + agent.agent_id +
                        " score=" + to_string(agent.score) +
                        " strikes=" + to_string(agent.strikes) +
                        " detections=" + to_string(agent.detections));
        rank += 1;
    }
    return lines;
}
