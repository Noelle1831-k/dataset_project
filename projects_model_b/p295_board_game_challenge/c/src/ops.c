#include "common.h"

StatusCode ops_init(OperationEngine *engine, const FieldMap *fields, Challenge **out) {
    if (!lex_require(fields, INIT_KEYS, INIT_KEY_COUNT)) return ST_BAD_ARG;
    InitValues values;
    memset(&values, 0, sizeof(values));
    if (!lex_decode_id(lex_get(fields, "id"), values.cid)) return ST_BAD_ARG;
    if (!lex_decode_choice(lex_get(fields, "difficulty"), DIFFICULTIES, 3,
                           values.difficulty, DIFF_LEN)) return ST_BAD_ARG;
    int64_t number = 0;
    if (!lex_decode_int(lex_get(fields, "size"), 4, 12, &number)) return ST_BAD_ARG;
    values.size = (int)number;
    if (!lex_decode_int(lex_get(fields, "energy"), 0, 100, &number)) return ST_BAD_ARG;
    values.energy = (int)number;
    if (!lex_decode_int(lex_get(fields, "limit"), 1, 200, &number)) return ST_BAD_ARG;
    values.limit = (int)number;
    if (!lex_decode_int(lex_get(fields, "target"), 1, 10000, &number)) return ST_BAD_ARG;
    values.target = (int)number;
    Challenge challenge;
    if (!dom_build_challenge(&values, &challenge)) return ST_BAD_ARG;
    if (!reg_add(engine->registry, &challenge)) return ST_BAD_ARG;
    *out = reg_get(engine->registry, values.cid);
    return ST_OK;
}

StatusCode ops_move(OperationEngine *engine, const FieldMap *fields, Challenge **out) {
    const char *const keys[3] = {"id", "points", "cost"};
    if (!lex_require(fields, keys, 3)) return ST_BAD_ARG;
    char cid[ID_LEN];
    int64_t points = 0;
    int64_t cost = 0;
    if (!lex_decode_id(lex_get(fields, "id"), cid)) return ST_BAD_ARG;
    if (!lex_decode_int(lex_get(fields, "points"), 0, 1000, &points)) return ST_BAD_ARG;
    if (!lex_decode_int(lex_get(fields, "cost"), 0, 100, &cost)) return ST_BAD_ARG;
    Challenge *challenge = reg_get(engine->registry, cid);
    if (challenge == NULL) return ST_NOT_FOUND;
    if (dom_finished(challenge)) return ST_STATE;
    if ((int)cost > challenge->energy) return ST_ENERGY;
    if (challenge->moves + 1 > challenge->limit) return ST_LIMIT;
    const Snapshot snapshot = dom_snapshot(challenge);
    if (!jrn_record(engine->journal, cid, &snapshot)) return ST_BAD_ARG;
    challenge->moves += 1;
    challenge->energy -= (int)cost;
    challenge->score += (int)points;
    if (challenge->score >= challenge->target) {
        strcpy(challenge->status, "completed");
    } else if (challenge->energy == 0 || challenge->moves == challenge->limit) {
        strcpy(challenge->status, "failed");
    }
    *out = challenge;
    return ST_OK;
}

StatusCode ops_undo(OperationEngine *engine, const FieldMap *fields, Challenge **out) {
    const char *const keys[1] = {"id"};
    if (!lex_require(fields, keys, 1)) return ST_BAD_ARG;
    char cid[ID_LEN];
    if (!lex_decode_id(lex_get(fields, "id"), cid)) return ST_BAD_ARG;
    Challenge *challenge = reg_get(engine->registry, cid);
    if (challenge == NULL) return ST_NOT_FOUND;
    Snapshot snapshot;
    if (!jrn_rollback(engine->journal, cid, &snapshot)) return ST_EMPTY;
    dom_restore(challenge, &snapshot);
    *out = challenge;
    return ST_OK;
}
