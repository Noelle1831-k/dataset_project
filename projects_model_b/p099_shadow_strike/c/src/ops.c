#include "common.h"

void ops_init(Engine *engine)
{
    memset(engine, 0, sizeof(*engine));
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

const char *ops_initialize(Engine *engine, const Parsed *parsed)
{
    const char *allowed[] = {"mission", "security", "alert_limit", "turn_limit"};
    char mission_id[MAX_ID + 1];
    int64_t security;
    int64_t alert_limit;
    int64_t turn_limit;
    const char *error = lex_ensure_keys(parsed, allowed, 4);
    if (error != NULL) {
        return error;
    }
    error = lex_require_id(parsed, "mission", mission_id);
    if (error != NULL) {
        return error;
    }
    error = lex_require_int(parsed, "security", 1, 1000, &security);
    if (error != NULL) {
        return error;
    }
    error = lex_require_int(parsed, "alert_limit", 1, 1000, &alert_limit);
    if (error != NULL) {
        return error;
    }
    error = lex_require_int(parsed, "turn_limit", 1, 200, &turn_limit);
    if (error != NULL) {
        return error;
    }
    engine->mission = dom_make_mission(mission_id, security, alert_limit, turn_limit);
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
    engine->initialized = true;
    return NULL;
}

const char *ops_deploy(Engine *engine, const Parsed *parsed, DeployResult *result)
{
    bool has_agent;
    bool has_target;
    memset(result, 0, sizeof(*result));
    if (!engine->initialized) {
        return "STATE";
    }
    has_agent = lex_has(parsed, "agent");
    has_target = lex_has(parsed, "target");
    if (has_agent == has_target) {
        return "ARG";
    }
    if (has_agent) {
        const char *allowed[] = {"agent", "stealth", "skill"};
        char agent_id[MAX_ID + 1];
        int64_t stealth;
        int64_t skill;
        Agent agent;
        const char *error = lex_ensure_keys(parsed, allowed, 3);
        if (error != NULL) {
            return error;
        }
        error = lex_require_id(parsed, "agent", agent_id);
        if (error != NULL) {
            return error;
        }
        error = lex_require_int(parsed, "stealth", 0, 1000, &stealth);
        if (error != NULL) {
            return error;
        }
        error = lex_require_int(parsed, "skill", 0, 1000, &skill);
        if (error != NULL) {
            return error;
        }
        agent = dom_make_agent(agent_id, stealth, skill);
        error = reg_add_agent(&engine->registry, &agent);
        if (error != NULL) {
            return error;
        }
        jrn_record_deploy(&engine->journal, "agent", agent_id);
        result->is_agent = true;
        result->agent = agent;
        return NULL;
    }
    {
        const char *allowed[] = {"target", "guard", "value"};
        char target_id[MAX_ID + 1];
        int64_t guard;
        int64_t value;
        Target target;
        const char *error = lex_ensure_keys(parsed, allowed, 3);
        if (error != NULL) {
            return error;
        }
        error = lex_require_id(parsed, "target", target_id);
        if (error != NULL) {
            return error;
        }
        error = lex_require_int(parsed, "guard", 0, 1000, &guard);
        if (error != NULL) {
            return error;
        }
        error = lex_require_int(parsed, "value", 1, 1000, &value);
        if (error != NULL) {
            return error;
        }
        target = dom_make_target(target_id, guard, value);
        error = reg_add_target(&engine->registry, &target);
        if (error != NULL) {
            return error;
        }
        jrn_record_deploy(&engine->journal, "target", target_id);
        result->is_agent = false;
        result->target = target;
        return NULL;
    }
}

const char *ops_strike(Engine *engine, const Parsed *parsed, StrikeResult *result)
{
    const char *allowed[] = {"agent", "target"};
    char agent_id[MAX_ID + 1];
    char target_id[MAX_ID + 1];
    const char *error;
    Agent *agent;
    Target *target;
    Agent before_agent;
    Target before_target;
    Mission before_mission;
    bool success;
    bool silent;
    int64_t points;
    int64_t exposure;
    memset(result, 0, sizeof(*result));
    if (!engine->initialized) {
        return "STATE";
    }
    error = lex_ensure_keys(parsed, allowed, 2);
    if (error != NULL) {
        return error;
    }
    error = lex_require_id(parsed, "agent", agent_id);
    if (error != NULL) {
        return error;
    }
    error = lex_require_id(parsed, "target", target_id);
    if (error != NULL) {
        return error;
    }
    if (engine->mission.status != MISSION_ACTIVE) {
        return "STATE";
    }
    agent = reg_agent_mut(&engine->registry, agent_id);
    target = reg_target_mut(&engine->registry, target_id);
    if (agent == NULL || target == NULL) {
        return "NOT_FOUND";
    }
    if (!target->active) {
        return "STATE";
    }
    success = dom_success(agent, target, &engine->mission);
    silent = success && dom_silent(agent, target, &engine->mission);
    points = success ? dom_points(target, silent) : 0;
    exposure = dom_exposure(agent, target, &engine->mission);
    before_agent = *agent;
    before_target = *target;
    before_mission = engine->mission;
    if (success) {
        target->active = false;
        agent->strikes++;
        agent->score += points;
        if (silent) {
            engine->mission.silent_hits++;
        }
    } else {
        agent->detections++;
    }
    engine->mission.alert += exposure;
    engine->mission.turn++;
    engine->mission.status = dom_status(&engine->mission,
                                        reg_active_targets(&engine->registry));
    jrn_record_strike(&engine->journal, &before_agent, &before_target,
                      &before_mission);
    strcpy(result->agent_id, agent_id);
    strcpy(result->target_id, target_id);
    result->hit = success;
    result->silent = silent;
    result->points = points;
    result->alert = engine->mission.alert;
    result->turn = engine->mission.turn;
    result->status = engine->mission.status;
    return NULL;
}

const char *ops_rollback(Engine *engine, int steps, RollbackResult *result)
{
    const char *error;
    memset(result, 0, sizeof(*result));
    if (!engine->initialized) {
        return "STATE";
    }
    error = jrn_rollback(&engine->journal, steps, &engine->registry,
                         &engine->mission, &result->reverted);
    if (error != NULL) {
        return error;
    }
    result->mission = engine->mission;
    return NULL;
}
