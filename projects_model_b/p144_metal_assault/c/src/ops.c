#include "common.h"

void ops_init(Engine *engine, int64_t capacity) {
    reg_clear(&engine->repo, capacity);
    jrn_clear(&engine->journal);
}

StatusCode ops_register(Engine *engine, const char *eid, const char *role,
                        int64_t hp, int64_t atk, char *out, size_t out_size) {
    if (reg_find(&engine->repo, eid) != NULL) {
        return ST_DUP_ID;
    }
    Unit unit;
    if (!dom_make_unit(&unit, eid, role, hp, atk)) {
        return ST_BAD_VALUE;
    }
    if ((int64_t)reg_count(&engine->repo) >= reg_capacity(&engine->repo)) {
        return ST_FULL;
    }
    if (!jrn_record(&engine->journal, &engine->repo)) {
        return ST_BAD_VALUE;
    }
    reg_add(&engine->repo, &unit);
    snprintf(out, out_size, "OK REGISTER id=%s role=%s hp=%" PRId64
             " atk=%" PRId64, eid, role, hp, atk);
    return ST_OK;
}

StatusCode ops_engage(Engine *engine, const char *attacker_id,
                      const char *target_id, int64_t power,
                      char *out, size_t out_size) {
    if (strcmp(attacker_id, target_id) == 0) {
        return ST_SAME_ID;
    }
    Unit *attacker = reg_find(&engine->repo, attacker_id);
    Unit *target = reg_find(&engine->repo, target_id);
    if (attacker == NULL || target == NULL) {
        return ST_NOT_FOUND;
    }
    if (attacker->status != 0) {
        return ST_KIA;
    }
    if (target->status != 0) {
        return ST_TARGET_DOWN;
    }
    if (!jrn_record(&engine->journal, &engine->repo)) {
        return ST_BAD_VALUE;
    }
    int64_t damage = attacker->atk + power;
    dom_apply_damage(target, damage);
    if (target->status != 0) {
        attacker->kills += 1;
    }
    snprintf(out, out_size, "HIT attacker=%s target=%s damage=%" PRId64
             " hp=%" PRId64 " status=%s", attacker_id, target_id, damage,
             target->hp, dom_status_name(target));
    return ST_OK;
}

StatusCode ops_remove(Engine *engine, const char *eid, char *out, size_t out_size) {
    if (reg_find(&engine->repo, eid) == NULL) {
        return ST_NOT_FOUND;
    }
    if (!jrn_record(&engine->journal, &engine->repo)) {
        return ST_BAD_VALUE;
    }
    reg_remove(&engine->repo, eid);
    snprintf(out, out_size, "OK REMOVE id=%s", eid);
    return ST_OK;
}

int jrn_safe_take(Journal *journal, Registry *reg, int64_t steps) {
    return jrn_undo(journal, reg, steps);
}

void ops_free(Engine *engine) {
    jrn_free(&engine->journal);
}
