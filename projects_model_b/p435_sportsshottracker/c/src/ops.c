#include "common.h"

static const char *const REGISTER_KEYS[] = {"id", "name", "sport"};
static const char *const LOG_KEYS[] = {"shot", "athlete", "type", "dist", "outcome"};
static const char *const UPDATE_KEYS[] = {"shot", "dist", "outcome"};
static const char *const REMOVE_KEYS[] = {"shot"};
static const char *const ROLLBACK_KEYS[] = {"steps"};

static StatusCode ops_need_int(const Args *args, const char *key, int64_t low, int64_t high,
                               int64_t *out) {
    const char *raw = lex_fetch(args, key);
    if (raw == NULL) {
        return ST_BAD_ARG;
    }
    return lex_decode_int(raw, low, high, out);
}

static StatusCode ops_need_id(const Args *args, const char *key, char *out, size_t cap) {
    const char *raw = lex_fetch(args, key);
    if (raw == NULL) {
        return ST_BAD_ARG;
    }
    return lex_decode_id(raw, out, cap);
}

static StatusCode ops_need_choice(const Args *args, const char *key, const char *const *allowed,
                                  int allowed_count, char *out, size_t cap) {
    const char *raw = lex_fetch(args, key);
    if (raw == NULL) {
        return ST_BAD_ARG;
    }
    return lex_decode_choice(raw, allowed, allowed_count, out, cap);
}

StatusCode ops_register(OpEngine *engine, const Args *args, RegisterResult *out) {
    StatusCode status = lex_check_keys(args, REGISTER_KEYS, 3);
    Athlete athlete;
    if (status != ST_OK) {
        return status;
    }
    status = ops_need_id(args, "id", out->id, ID_CAP);
    if (status != ST_OK) {
        return status;
    }
    status = ops_need_id(args, "name", out->name, NAME_CAP);
    if (status != ST_OK) {
        return status;
    }
    status = ops_need_choice(args, "sport", SPORTS, SPORT_COUNT, out->sport, SPORT_CAP);
    if (status != ST_OK) {
        return status;
    }
    if (reg_has_athlete(engine->registry, out->id)) {
        return ST_DUP_ID;
    }
    jrn_record(engine->journal, "REGISTER", engine->registry);
    dom_set_athlete(&athlete, out->id, out->name, out->sport);
    return reg_add_athlete(engine->registry, &athlete);
}

StatusCode ops_log(OpEngine *engine, const Args *args, LogResult *out) {
    StatusCode status = lex_check_keys(args, LOG_KEYS, 5);
    char shot_type[TYPE_CAP];
    Shot shot;
    if (status != ST_OK) {
        return status;
    }
    status = ops_need_int(args, "shot", 1, 1000000, &out->shot);
    if (status != ST_OK) {
        return status;
    }
    status = ops_need_id(args, "athlete", out->athlete, ID_CAP);
    if (status != ST_OK) {
        return status;
    }
    status = ops_need_choice(args, "type", SHOT_TYPES, SHOT_TYPE_COUNT, shot_type, TYPE_CAP);
    if (status != ST_OK) {
        return status;
    }
    status = ops_need_int(args, "dist", 0, 9999, &out->dist);
    if (status != ST_OK) {
        return status;
    }
    status = ops_need_choice(args, "outcome", OUTCOMES, OUTCOME_COUNT, out->outcome, OUTCOME_CAP);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find_shot(engine->registry, out->shot) != NULL) {
        return ST_DUP_SHOT;
    }
    if (!reg_has_athlete(engine->registry, out->athlete)) {
        return ST_NO_ATHLETE;
    }
    jrn_record(engine->journal, "LOG", engine->registry);
    dom_set_shot(&shot, out->shot, out->athlete, shot_type, out->dist, out->outcome);
    return reg_add_shot(engine->registry, &shot);
}

StatusCode ops_update(OpEngine *engine, const Args *args, UpdateResult *out) {
    StatusCode status = lex_check_keys(args, UPDATE_KEYS, 3);
    const char *raw_dist;
    const char *raw_outcome;
    Shot *shot;
    Shot next;
    char athlete_id[ID_CAP];
    char shot_type[TYPE_CAP];
    if (status != ST_OK) {
        return status;
    }
    status = ops_need_int(args, "shot", 1, 1000000, &out->shot);
    if (status != ST_OK) {
        return status;
    }
    shot = reg_find_shot(engine->registry, out->shot);
    if (shot == NULL) {
        return ST_NO_SHOT;
    }
    raw_dist = lex_fetch(args, "dist");
    raw_outcome = lex_fetch(args, "outcome");
    if (raw_dist == NULL && raw_outcome == NULL) {
        return ST_BAD_ARG;
    }
    out->dist = shot->dist;
    strcpy(out->outcome, shot->outcome);
    strcpy(athlete_id, shot->athlete_id);
    strcpy(shot_type, shot->shot_type);
    if (raw_dist != NULL) {
        status = lex_decode_int(raw_dist, 0, 9999, &out->dist);
        if (status != ST_OK) {
            return status;
        }
    }
    if (raw_outcome != NULL) {
        status = lex_decode_choice(raw_outcome, OUTCOMES, OUTCOME_COUNT, out->outcome, OUTCOME_CAP);
        if (status != ST_OK) {
            return status;
        }
    }
    jrn_record(engine->journal, "UPDATE", engine->registry);
    dom_set_shot(&next, out->shot, athlete_id, shot_type, out->dist, out->outcome);
    return reg_replace_shot(engine->registry, &next);
}

StatusCode ops_remove(OpEngine *engine, const Args *args, RemoveResult *out) {
    StatusCode status = lex_check_keys(args, REMOVE_KEYS, 1);
    Shot *shot;
    Shot removed;
    if (status != ST_OK) {
        return status;
    }
    status = ops_need_int(args, "shot", 1, 1000000, &out->shot);
    if (status != ST_OK) {
        return status;
    }
    shot = reg_find_shot(engine->registry, out->shot);
    if (shot == NULL) {
        return ST_NO_SHOT;
    }
    strcpy(out->athlete, shot->athlete_id);
    jrn_record(engine->journal, "REMOVE", engine->registry);
    status = reg_remove_shot(engine->registry, out->shot, &removed);
    if (status != ST_OK) {
        return ST_NO_SHOT;
    }
    return ST_OK;
}

StatusCode ops_rollback(OpEngine *engine, const Args *args, RollbackResult *out) {
    StatusCode status = lex_check_keys(args, ROLLBACK_KEYS, 1);
    int64_t steps = 0;
    if (status != ST_OK) {
        return status;
    }
    status = ops_need_int(args, "steps", 1, 64, &steps);
    if (status != ST_OK) {
        return status;
    }
    return jrn_rollback(engine->journal, (int)steps, engine->registry, out);
}

const char *ops_alert_for(const OpEngine *engine, const char *athlete_id) {
    static Shot shots[MAX_SHOTS];
    int count = reg_shots_for(engine->registry, athlete_id, shots, MAX_SHOTS);
    int64_t made = 0;
    int64_t acc_bps;
    int64_t streak = 0;
    int idx;
    if (count < ALERT_MIN_ATTEMPTS) {
        return "none";
    }
    for (idx = 0; idx < count; idx++) {
        if (dom_is_made(&shots[idx])) {
            made++;
        }
    }
    acc_bps = made * 10000 / count;
    for (idx = count - 1; idx >= 0; idx--) {
        if (!dom_is_made(&shots[idx])) {
            break;
        }
        streak++;
    }
    if (streak >= STREAK_LENGTH && acc_bps >= HOT_ACC_BPS) {
        return "HOT_STREAK";
    }
    if (acc_bps < COLD_ACC_BPS) {
        return "COLD";
    }
    return "none";
}
