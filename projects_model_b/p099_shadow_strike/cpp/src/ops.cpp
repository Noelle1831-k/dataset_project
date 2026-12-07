#include "common.hpp"

using namespace std;
using namespace engine;

void Engine::initialize(const Parsed &parsed) {
    ensureKeys(parsed.args, {"mission", "security", "alert_limit", "turn_limit"});
    string id = requireId(parsed.args, "mission");
    i64 security = requireInt(parsed.args, "security", 1, 1000);
    i64 alertLimit = requireInt(parsed.args, "alert_limit", 1, 1000);
    i64 turnLimit = requireInt(parsed.args, "turn_limit", 1, 200);
    mission_ = makeMission(id, security, alertLimit, turnLimit);
    registry_ = Registry();
    journal_.clear();
}

bool Engine::initialized() const {
    return mission_.has_value();
}

const Mission &Engine::mission() const {
    if (!mission_) {
        throw Fault("STATE");
    }
    return *mission_;
}

Registry &Engine::registry() {
    return registry_;
}

Mission &Engine::requireMission() {
    if (!mission_) {
        throw Fault("STATE");
    }
    return *mission_;
}

DeployResult Engine::deploy(const Parsed &parsed) {
    requireMission();
    bool hasAgent = has_key(parsed.args, "agent");
    bool hasTarget = has_key(parsed.args, "target");
    if (hasAgent == hasTarget) {
        throw Fault("ARG");
    }
    DeployResult result;
    if (hasAgent) {
        ensureKeys(parsed.args, {"agent", "stealth", "skill"});
        string id = requireId(parsed.args, "agent");
        i64 stealth = requireInt(parsed.args, "stealth", 0, 1000);
        i64 skill = requireInt(parsed.args, "skill", 0, 1000);
        Agent agent = makeAgent(id, stealth, skill);
        registry_.addAgent(agent);
        journal_.recordDeploy("agent", id);
        result.is_agent = true;
        result.agent = agent;
        return result;
    }
    ensureKeys(parsed.args, {"target", "guard", "value"});
    string id = requireId(parsed.args, "target");
    i64 guard = requireInt(parsed.args, "guard", 0, 1000);
    i64 value = requireInt(parsed.args, "value", 1, 1000);
    Target target = makeTarget(id, guard, value);
    registry_.addTarget(target);
    journal_.recordDeploy("target", id);
    result.is_agent = false;
    result.target = target;
    return result;
}

StrikeResult Engine::strike(const Parsed &parsed) {
    Mission &current = requireMission();
    ensureKeys(parsed.args, {"agent", "target"});
    string agentId = requireId(parsed.args, "agent");
    string targetId = requireId(parsed.args, "target");
    if (current.status != MissionStatus::Active) {
        throw Fault("STATE");
    }
    Agent &agent = registry_.getAgentMutable(agentId);
    Target &target = registry_.getTargetMutable(targetId);
    if (!target.active) {
        throw Fault("STATE");
    }
    bool success = isSuccess(agent, target, current);
    bool silent = success && isSilent(agent, target, current);
    i64 points = success ? pointsFor(target, silent) : 0;
    i64 exposure = exposureFor(agent, target, current);
    Agent beforeAgent = agent;
    Target beforeTarget = target;
    Mission beforeMission = current;
    if (success) {
        target.active = false;
        agent.strikes += 1;
        agent.score += points;
        if (silent) {
            current.silent_hits += 1;
        }
    } else {
        agent.detections += 1;
    }
    current.alert += exposure;
    current.turn += 1;
    current.status = resolveStatus(current, registry_.activeTargets());
    journal_.recordStrike(beforeAgent, beforeTarget, beforeMission);
    StrikeResult result;
    result.agent = agentId;
    result.target = targetId;
    result.hit = success;
    result.silent = silent;
    result.points = points;
    result.alert = current.alert;
    result.turn = current.turn;
    result.status = current.status;
    return result;
}

RollbackResult Engine::rollback(int steps) {
    Mission &current = requireMission();
    RollbackResult result;
    result.reverted = journal_.rollback(steps, registry_, current);
    result.mission = current;
    return result;
}
