#include "common.h"

static int64_t role_multiplier(const char *role) {
    if (strcmp(role, "assault") == 0) return 2;
    if (strcmp(role, "heavy") == 0) return 3;
    return 1;
}

static int64_t target_hp(const char *target) {
    if (strcmp(target, "elite") == 0) return 18;
    if (strcmp(target, "boss") == 0) return 40;
    return 8;
}

static int64_t target_drop(const char *target) {
    if (strcmp(target, "elite") == 0) return 10;
    if (strcmp(target, "boss") == 0) return 20;
    return 5;
}

StatusCode ops_init_agent(Ops *ops, const Command *command, char *out, size_t capacity) {
    static const char *const allowed[] = {"id", "call", "role", "zone", "threat", "ammo", "medkits"};
    static const char *const required[] = {"id", "call", "role", "zone", "threat", "ammo", "medkits"};
    static const char *const roles[] = {"assault", "recon", "support", "heavy"};
    StatusCode status = lex_check_keys(command, allowed, 7, required, 7);
    if (status != ST_OK) return status;
    int64_t id = 0;
    int64_t threat = 0;
    int64_t ammo = 0;
    int64_t medkits = 0;
    char call[NAME_CAP];
    char role[16];
    char zone[NAME_CAP];
    status = lex_read_int(command, "id", 1, 999999, &id);
    if (status != ST_OK) return status;
    status = lex_read_token(command, "call", true, false, call, sizeof(call));
    if (status != ST_OK) return status;
    status = lex_read_choice(command, "role", roles, 4, role, sizeof(role));
    if (status != ST_OK) return status;
    status = lex_read_token(command, "zone", false, true, zone, sizeof(zone));
    if (status != ST_OK) return status;
    status = lex_read_int(command, "threat", 0, 100, &threat);
    if (status != ST_OK) return status;
    status = lex_read_int(command, "ammo", 0, 9999, &ammo);
    if (status != ST_OK) return status;
    status = lex_read_int(command, "medkits", 0, 999, &medkits);
    if (status != ST_OK) return status;
    if (reg_contains(ops->reg, id)) return ST_DUPLICATE;
    if (!jrn_capture(ops->journal, ops->reg)) return ST_CAPACITY;
    Agent agent;
    dom_build_agent(&agent, id, call, role, zone, threat, ammo, medkits);
    status = reg_add(ops->reg, &agent);
    if (status != ST_OK) return status;
    snprintf(out, capacity, "OK INIT id=%" PRId64 " status=%s score=0",
             id, dom_status_for(threat));
    return ST_OK;
}

StatusCode ops_engage(Ops *ops, const Command *command, char *out, size_t capacity) {
    static const char *const allowed[] = {"id", "target", "shots", "power"};
    static const char *const required[] = {"id", "target", "shots", "power"};
    static const char *const targets[] = {"grunt", "elite", "boss"};
    StatusCode status = lex_check_keys(command, allowed, 4, required, 4);
    if (status != ST_OK) return status;
    int64_t id = 0;
    int64_t shots = 0;
    int64_t power = 0;
    char target[16];
    status = lex_read_int(command, "id", 1, 999999, &id);
    if (status != ST_OK) return status;
    status = lex_read_choice(command, "target", targets, 3, target, sizeof(target));
    if (status != ST_OK) return status;
    status = lex_read_int(command, "shots", 1, 100, &shots);
    if (status != ST_OK) return status;
    status = lex_read_int(command, "power", 1, 5, &power);
    if (status != ST_OK) return status;
    Agent *agent = reg_get(ops->reg, id);
    if (agent == NULL) return ST_NOT_FOUND;
    if (agent->ammo < shots) return ST_NO_AMMO;
    int64_t damage = shots * power * role_multiplier(agent->role);
    int64_t hp = target_hp(target);
    if (!jrn_capture(ops->journal, ops->reg)) return ST_CAPACITY;
    agent->ammo -= shots;
    agent->shots += shots;
    agent->engagements += 1;
    int64_t killed = damage >= hp ? 1 : 0;
    if (killed) {
        agent->kills += 1;
        agent->score += hp * 10 + shots * power;
        dom_apply_threat(agent, target_drop(target));
    } else {
        int64_t partial = damage / 2;
        agent->score += partial > 1 ? partial : 1;
    }
    snprintf(out, capacity,
             "OK ENGAGE id=%" PRId64 " target=%s kill=%" PRId64 " damage=%" PRId64
             " score=%" PRId64 " threat=%" PRId64 " ammo=%" PRId64,
             id, target, killed, damage, agent->score, agent->threat, agent->ammo);
    return ST_OK;
}

StatusCode ops_resupply(Ops *ops, const Command *command, char *out, size_t capacity) {
    static const char *const allowed[] = {"id", "ammo", "medkits"};
    static const char *const required[] = {"id", "ammo", "medkits"};
    StatusCode status = lex_check_keys(command, allowed, 3, required, 3);
    if (status != ST_OK) return status;
    int64_t id = 0;
    int64_t ammo_add = 0;
    int64_t medkit_add = 0;
    status = lex_read_int(command, "id", 1, 999999, &id);
    if (status != ST_OK) return status;
    status = lex_read_int(command, "ammo", 0, 500, &ammo_add);
    if (status != ST_OK) return status;
    status = lex_read_int(command, "medkits", 0, 50, &medkit_add);
    if (status != ST_OK) return status;
    if (ammo_add == 0 && medkit_add == 0) return ST_BAD_ARG;
    Agent *agent = reg_get(ops->reg, id);
    if (agent == NULL) return ST_NOT_FOUND;
    if (!jrn_capture(ops->journal, ops->reg)) return ST_CAPACITY;
    agent->ammo += ammo_add;
    if (agent->ammo > 9999) agent->ammo = 9999;
    agent->medkits += medkit_add;
    if (agent->medkits > 999) agent->medkits = 999;
    snprintf(out, capacity,
             "OK RESUPPLY id=%" PRId64 " ammo=%" PRId64 " medkits=%" PRId64 " status=%s",
             id, agent->ammo, agent->medkits, agent->status);
    return ST_OK;
}
