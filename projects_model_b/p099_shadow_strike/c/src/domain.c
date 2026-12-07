#include "common.h"

Mission dom_make_mission(const char *id, int64_t security, int64_t alert_limit,
                         int64_t turn_limit)
{
    Mission mission;
    memset(&mission, 0, sizeof(mission));
    strncpy(mission.mission_id, id, MAX_ID);
    mission.security = security;
    mission.alert_limit = alert_limit;
    mission.turn_limit = turn_limit;
    mission.status = MISSION_ACTIVE;
    return mission;
}

Agent dom_make_agent(const char *id, int64_t stealth, int64_t skill)
{
    Agent agent;
    memset(&agent, 0, sizeof(agent));
    strncpy(agent.agent_id, id, MAX_ID);
    agent.stealth = stealth;
    agent.skill = skill;
    return agent;
}

Target dom_make_target(const char *id, int64_t guard, int64_t value)
{
    Target target;
    memset(&target, 0, sizeof(target));
    strncpy(target.target_id, id, MAX_ID);
    target.guard = guard;
    target.value = value;
    target.active = true;
    return target;
}

int64_t dom_attack(const Agent *agent)
{
    return agent->skill * 3 + agent->stealth + 100;
}

int64_t dom_defense(const Target *target, const Mission *mission)
{
    return target->guard * 2 + mission->security;
}

bool dom_success(const Agent *agent, const Target *target, const Mission *mission)
{
    return dom_attack(agent) >= dom_defense(target, mission);
}

bool dom_silent(const Agent *agent, const Target *target, const Mission *mission)
{
    return dom_attack(agent) >= dom_defense(target, mission) + 250;
}

int64_t dom_exposure(const Agent *agent, const Target *target,
                     const Mission *mission)
{
    if (!dom_success(agent, target, mission)) {
        return 300;
    }
    if (dom_silent(agent, target, mission)) {
        int64_t value = 80 - agent->stealth / 20;
        return value > 0 ? value : 0;
    }
    return 180;
}

int64_t dom_points(const Target *target, bool silent)
{
    return target->value * 100 + (silent ? 300 : 100);
}

MissionStatus dom_status(const Mission *mission, int64_t active_targets)
{
    if (mission->alert > mission->alert_limit ||
        mission->turn > mission->turn_limit) {
        return MISSION_FAILED;
    }
    if (active_targets == 0) {
        return MISSION_COMPLETED;
    }
    return MISSION_ACTIVE;
}

const char *dom_status_name(MissionStatus status)
{
    if (status == MISSION_FAILED) {
        return "failed";
    }
    if (status == MISSION_COMPLETED) {
        return "completed";
    }
    return "active";
}
