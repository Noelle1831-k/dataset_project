#include "common.hpp"

using namespace std;
using namespace engine;

Mission engine::makeMission(const string &id, i64 security, i64 alertLimit,
                            i64 turnLimit) {
    Mission mission;
    mission.mission_id = id;
    mission.security = security;
    mission.alert_limit = alertLimit;
    mission.turn_limit = turnLimit;
    return mission;
}

Agent engine::makeAgent(const string &id, i64 stealth, i64 skill) {
    Agent agent;
    agent.agent_id = id;
    agent.stealth = stealth;
    agent.skill = skill;
    return agent;
}

Target engine::makeTarget(const string &id, i64 guard, i64 value) {
    Target target;
    target.target_id = id;
    target.guard = guard;
    target.value = value;
    return target;
}

i64 engine::attackRating(const Agent &agent) {
    return agent.skill * 3 + agent.stealth + 100;
}

i64 engine::defenseRating(const Target &target, const Mission &mission) {
    return target.guard * 2 + mission.security;
}

bool engine::isSuccess(const Agent &agent, const Target &target,
                       const Mission &mission) {
    return attackRating(agent) >= defenseRating(target, mission);
}

bool engine::isSilent(const Agent &agent, const Target &target,
                      const Mission &mission) {
    return attackRating(agent) >= defenseRating(target, mission) + 250;
}

i64 engine::exposureFor(const Agent &agent, const Target &target,
                        const Mission &mission) {
    if (!isSuccess(agent, target, mission)) {
        return 300;
    }
    if (isSilent(agent, target, mission)) {
        i64 value = 80 - agent.stealth / 20;
        return value > 0 ? value : 0;
    }
    return 180;
}

i64 engine::pointsFor(const Target &target, bool silent) {
    return target.value * 100 + (silent ? 300 : 100);
}

MissionStatus engine::resolveStatus(const Mission &mission, i64 activeTargets) {
    if (mission.alert > mission.alert_limit ||
        mission.turn > mission.turn_limit) {
        return MissionStatus::Failed;
    }
    if (activeTargets == 0) {
        return MissionStatus::Completed;
    }
    return MissionStatus::Active;
}

string engine::statusName(MissionStatus status) {
    if (status == MissionStatus::Failed) {
        return "failed";
    }
    if (status == MissionStatus::Completed) {
        return "completed";
    }
    return "active";
}
