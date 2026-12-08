#include "common.h"
#include <stdarg.h>

static OpResult error_result(StatusCode code) {
    OpResult result;
    memset(&result, 0, sizeof(result));
    result.code = code;
    return result;
}

static OpResult ok_line(const char *format, ...) {
    OpResult result;
    memset(&result, 0, sizeof(result));
    result.code = ST_OK;
    result.line_count = 1;
    va_list args;
    va_start(args, format);
    vsnprintf(result.lines[0], MAX_LINE_OUT, format, args);
    va_end(args);
    return result;
}

static OpResult apply_commit(OpResult result, Registry *registry, JournalLog *journal) {
    if (result.code != ST_OK) return result;
    if (jrn_commit(journal, registry) != ST_OK) return error_result(ST_STATE);
    return result;
}

static bool get_int(const KeyMap *pairs, const char *key, int64_t low, int64_t high,
                    int64_t *value, StatusCode *issue) {
    const char *text = lex_get(pairs, key);
    if (text == NULL) {
        *issue = ST_BAD_ARG;
        return false;
    }
    *issue = lex_int(text, low, high, value);
    return *issue == ST_OK;
}

OpResult ops_init(Registry *registry, JournalLog *journal, const KeyMap *pairs) {
    if (!lex_keys(pairs, "budget", "")) return error_result(ST_BAD_ARG);
    int64_t budget = 0;
    StatusCode issue = ST_BAD_ARG;
    if (!get_int(pairs, "budget", 0, 1000000, &budget, &issue)) return error_result(issue);
    if (registry->initialized) return error_result(ST_STATE);
    reg_reset(registry, budget);
    if (jrn_reset(journal, registry) != ST_OK) return error_result(ST_STATE);
    return ok_line("OK INIT budget=%" PRId64, budget);
}

OpResult ops_recruit(Registry *registry, JournalLog *journal, const KeyMap *pairs) {
    if (!registry->initialized) return error_result(ST_NO_INIT);
    if (!lex_keys(pairs, "id skill stealth weapon", "")) return error_result(ST_BAD_ARG);
    char id[MAX_ID];
    StatusCode issue = lex_id(lex_get(pairs, "id"), id);
    if (issue != ST_OK) return error_result(issue);
    int64_t skill = 0;
    int64_t stealth = 0;
    if (!get_int(pairs, "skill", 0, 100, &skill, &issue)) return error_result(issue);
    if (!get_int(pairs, "stealth", 0, 100, &stealth, &issue)) return error_result(issue);
    Sniper sniper;
    issue = dom_build_sniper(id, (int)skill, (int)stealth, lex_get(pairs, "weapon"), &sniper);
    if (issue != ST_OK) return error_result(issue);
    if (reg_find_sniper(registry, id) != NULL) return error_result(ST_DUP);
    int64_t cost = dom_sniper_cost((int)skill, (int)stealth, sniper.weapon);
    if (registry->budget < cost) return error_result(ST_BUDGET);
    registry->budget -= cost;
    reg_add_sniper(registry, &sniper);
    OpResult result = ok_line("OK RECRUIT id=%s cost=%" PRId64 " budget=%" PRId64,
                              id, cost, registry->budget);
    return apply_commit(result, registry, journal);
}

OpResult ops_mission(Registry *registry, JournalLog *journal, const KeyMap *pairs) {
    if (!registry->initialized) return error_result(ST_NO_INIT);
    if (!lex_keys(pairs, "id threat difficulty reward", "")) return error_result(ST_BAD_ARG);
    char id[MAX_ID];
    StatusCode issue = lex_id(lex_get(pairs, "id"), id);
    if (issue != ST_OK) return error_result(issue);
    int64_t threat = 0;
    int64_t difficulty = 0;
    int64_t reward = 0;
    if (!get_int(pairs, "threat", 10, 240, &threat, &issue)) return error_result(issue);
    if (!get_int(pairs, "difficulty", 1, 5, &difficulty, &issue)) return error_result(issue);
    if (!get_int(pairs, "reward", 0, 1000, &reward, &issue)) return error_result(issue);
    Mission mission;
    issue = dom_build_mission(id, (int)threat, (int)difficulty, (int)reward, &mission);
    if (issue != ST_OK) return error_result(issue);
    if (reg_find_mission(registry, id) != NULL) return error_result(ST_DUP);
    reg_add_mission(registry, &mission);
    OpResult result = ok_line("OK MISSION id=%s target=%d", id,
                              dom_mission_target((int)threat, (int)difficulty));
    return apply_commit(result, registry, journal);
}

OpResult ops_assign(Registry *registry, JournalLog *journal, const KeyMap *pairs) {
    if (!registry->initialized) return error_result(ST_NO_INIT);
    if (!lex_keys(pairs, "sniper mission", "")) return error_result(ST_BAD_ARG);
    char sniper_id[MAX_ID];
    char mission_id[MAX_ID];
    StatusCode issue = lex_id(lex_get(pairs, "sniper"), sniper_id);
    if (issue != ST_OK) return error_result(issue);
    issue = lex_id(lex_get(pairs, "mission"), mission_id);
    if (issue != ST_OK) return error_result(issue);
    Sniper *sniper = reg_find_sniper(registry, sniper_id);
    Mission *mission = reg_find_mission(registry, mission_id);
    if (sniper == NULL || mission == NULL) return error_result(ST_NOT_FOUND);
    if (sniper->status != SNIPER_READY || mission->status != MISSION_OPEN) {
        return error_result(ST_CONFLICT);
    }
    sniper->status = SNIPER_ASSIGNED;
    mission->status = MISSION_ASSIGNED;
    strcpy(mission->sniper_id, sniper->id);
    mission->paired = true;
    OpResult result = ok_line("OK ASSIGN sniper=%s mission=%s power=%d target=%d",
                              sniper->id, mission->id, dom_power(sniper), dom_target(mission));
    return apply_commit(result, registry, journal);
}

OpResult ops_fire(Registry *registry, JournalLog *journal, const KeyMap *pairs) {
    if (!registry->initialized) return error_result(ST_NO_INIT);
    if (!lex_keys(pairs, "mission", "")) return error_result(ST_BAD_ARG);
    char mission_id[MAX_ID];
    StatusCode issue = lex_id(lex_get(pairs, "mission"), mission_id);
    if (issue != ST_OK) return error_result(issue);
    Mission *mission = reg_find_mission(registry, mission_id);
    if (mission == NULL) return error_result(ST_NOT_FOUND);
    if (mission->status != MISSION_ASSIGNED) return error_result(ST_CONFLICT);
    Sniper *sniper = reg_find_sniper(registry, mission->sniper_id);
    if (sniper == NULL) return error_result(ST_STATE);
    int power = dom_power(sniper);
    int target = dom_target(mission);
    sniper->status = SNIPER_READY;
    OpResult result;
    if (power >= target) {
        mission->status = MISSION_CLEARED;
        sniper->cleared++;
        registry->budget += mission->reward;
        result = ok_line("OK FIRE mission=%s result=SUCCESS power=%d target=%d reward=%d budget=%" PRId64,
                         mission->id, power, target, mission->reward, registry->budget);
    } else {
        mission->status = MISSION_FAILED;
        int penalty = 5 * mission->difficulty;
        registry->budget -= penalty;
        result = ok_line("OK FIRE mission=%s result=FAIL power=%d target=%d penalty=%d budget=%" PRId64,
                         mission->id, power, target, penalty, registry->budget);
    }
    return apply_commit(result, registry, journal);
}
