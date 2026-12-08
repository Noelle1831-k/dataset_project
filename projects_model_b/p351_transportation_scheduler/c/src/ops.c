#include "common.h"

static bool pair_id(const Pairs *pairs, char id[33], Err *err) {
    const Pair *pair = pairs_find(pairs, "id");
    if (pair == NULL) {
        err_set(err, "ERR BAD_ARG");
        return false;
    }
    return lex_token(pair->value, 32, id, 33, err);
}

bool ops_register(Engine *engine, const Pairs *pairs, char id[33], Err *err) {
    Trip trip;
    TripVec before;
    if (!dom_build(pairs, &trip, err)) {
        return false;
    }
    if (reg_contains(engine->reg, trip.id)) {
        err_set(err, "ERR DUP_ID");
        return false;
    }
    if (!reg_snapshot(engine->reg, &before)) {
        err_set(err, "ERR BAD_ARG");
        return false;
    }
    if (!jrn_record(engine->jrn, &before, err)) {
        vec_free(&before);
        return false;
    }
    vec_free(&before);
    if (!reg_add(engine->reg, &trip, err)) {
        return false;
    }
    memcpy(id, trip.id, sizeof(trip.id));
    return true;
}

bool ops_update(Engine *engine, const Pairs *pairs, char id[33], Err *err) {
    Trip changed;
    TripVec before;
    const Trip *current;
    if (!pair_id(pairs, id, err)) {
        return false;
    }
    current = reg_get(engine->reg, id, err);
    if (current == NULL) {
        return false;
    }
    if (!dom_apply(current, pairs, &changed, err)) {
        return false;
    }
    if (!reg_snapshot(engine->reg, &before)) {
        err_set(err, "ERR BAD_ARG");
        return false;
    }
    if (!jrn_record(engine->jrn, &before, err)) {
        vec_free(&before);
        return false;
    }
    vec_free(&before);
    return reg_replace(engine->reg, &changed, err);
}

bool ops_remove(Engine *engine, const Pairs *pairs, char id[33], Err *err) {
    TripVec before;
    if (!pair_id(pairs, id, err)) {
        return false;
    }
    if (reg_get(engine->reg, id, err) == NULL) {
        return false;
    }
    if (!reg_snapshot(engine->reg, &before)) {
        err_set(err, "ERR BAD_ARG");
        return false;
    }
    if (!jrn_record(engine->jrn, &before, err)) {
        vec_free(&before);
        return false;
    }
    vec_free(&before);
    return reg_remove(engine->reg, id, err);
}

bool ops_rollback(Engine *engine, const Pairs *pairs, int64_t *steps, Err *err) {
    const Pair *pair = pairs_find(pairs, "steps");
    TripVec state;
    if (pair == NULL) {
        err_set(err, "ERR BAD_ARG");
        return false;
    }
    if (!lex_int(pair->value, 1, 500, steps, err)) {
        return false;
    }
    if (!jrn_rollback(engine->jrn, *steps, &state, err)) {
        return false;
    }
    if (!reg_restore(engine->reg, &state)) {
        vec_free(&state);
        err_set(err, "ERR BAD_ARG");
        return false;
    }
    vec_free(&state);
    return true;
}
