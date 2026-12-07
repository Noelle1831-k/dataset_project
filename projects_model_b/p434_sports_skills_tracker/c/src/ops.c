#include "common.h"

static StatusCode fail(StatusCode code, const char *message) {
    printf("ERR %s\n", message);
    return code;
}

static bool keys_are(const KvList *kv, const char *const *keys, int count) {
    if (kv->count != count) return false;
    for (int i = 0; i < kv->count; i++) {
        bool found = false;
        for (int j = 0; j < count; j++) {
            if (strcmp(kv->items[i].key, keys[j]) == 0) { found = true; break; }
        }
        if (!found) return false;
    }
    return true;
}

void ops_init(OperationEngine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

void ops_free(OperationEngine *engine) {
    jrn_free(&engine->journal);
    reg_free(&engine->registry);
}

StatusCode ops_register(OperationEngine *engine, const TokenList *tokens) {
    const char *keys[] = {"id", "name", "sport", "level", "target"};
    KvList kv;
    if (!lex_split_kv(tokens, &kv) || !keys_are(&kv, keys, 5)) return fail(ST_SYNTAX, "SYNTAX");
    int64_t level = 0, target = 0;
    if (!lex_bounded_int(lex_kv_get(&kv, "level"), 1, 5, &level) ||
        !lex_bounded_int(lex_kv_get(&kv, "target"), 1, 100000, &target)) return fail(ST_BAD_ARG, "ARG");
    const char *sid = lex_kv_get(&kv, "id");
    const char *name = lex_kv_get(&kv, "name");
    const char *sport = lex_kv_get(&kv, "sport");
    if (!lex_valid_atom(sid) || !lex_valid_atom(name) || !lex_valid_atom(sport)) return fail(ST_BAD_ARG, "ARG");
    if (reg_find(&engine->registry, sid) >= 0) return fail(ST_EXISTS, "EXISTS");
    Skill record;
    if (dom_build_skill(sid, name, sport, level, target, &record) != ST_OK) return fail(ST_BAD_ARG, "ARG");
    State state;
    if (reg_snapshot(&engine->registry, &state) != ST_OK) return fail(ST_MEMORY, "MEMORY");
    if (jrn_record(&engine->journal, state) != ST_OK) return fail(ST_MEMORY, "MEMORY");
    reg_add(&engine->registry, &record);
    printf("OK REGISTERED %s\n", record.sid);
    return ST_OK;
}

StatusCode ops_log(OperationEngine *engine, const TokenList *tokens) {
    const char *keys[] = {"id", "reps", "score"};
    KvList kv;
    if (!lex_split_kv(tokens, &kv) || !keys_are(&kv, keys, 3)) return fail(ST_SYNTAX, "SYNTAX");
    int64_t reps = 0, score = 0;
    if (!lex_bounded_int(lex_kv_get(&kv, "reps"), 1, 10000, &reps) ||
        !lex_bounded_int(lex_kv_get(&kv, "score"), 0, 100, &score)) return fail(ST_BAD_ARG, "ARG");
    int index = reg_find(&engine->registry, lex_kv_get(&kv, "id"));
    if (index < 0) return fail(ST_NOT_FOUND, "NOT_FOUND");
    Skill *record = &engine->registry.items[index];
    State state;
    if (reg_snapshot(&engine->registry, &state) != ST_OK) return fail(ST_MEMORY, "MEMORY");
    if (jrn_record(&engine->journal, state) != ST_OK) return fail(ST_MEMORY, "MEMORY");
    record->reps += reps;
    record->sessions += 1;
    if (score > record->best) record->best = score;
    record->last = score;
    printf("OK LOGGED %s mastery=%" PRId64 "\n", record->sid, met_mastery(record));
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const TokenList *tokens) {
    KvList kv;
    if (!lex_split_kv(tokens, &kv)) return fail(ST_SYNTAX, "SYNTAX");
    for (int i = 0; i < kv.count; i++) {
        const char *key = kv.items[i].key;
        if (strcmp(key, "id") != 0 && strcmp(key, "target") != 0 && strcmp(key, "level") != 0) {
            return fail(ST_SYNTAX, "SYNTAX");
        }
    }
    const char *sid = lex_kv_get(&kv, "id");
    if (sid == NULL) return fail(ST_SYNTAX, "SYNTAX");
    if (kv.count == 1) return fail(ST_BAD_ARG, "ARG");
    bool has_level = lex_kv_get(&kv, "level") != NULL;
    bool has_target = lex_kv_get(&kv, "target") != NULL;
    int64_t level = 0, target = 0;
    if (has_level && !lex_bounded_int(lex_kv_get(&kv, "level"), 1, 5, &level)) return fail(ST_BAD_ARG, "ARG");
    if (has_target && !lex_bounded_int(lex_kv_get(&kv, "target"), 1, 100000, &target)) return fail(ST_BAD_ARG, "ARG");
    int index = reg_find(&engine->registry, sid);
    if (index < 0) return fail(ST_NOT_FOUND, "NOT_FOUND");
    State state;
    if (reg_snapshot(&engine->registry, &state) != ST_OK) return fail(ST_MEMORY, "MEMORY");
    if (jrn_record(&engine->journal, state) != ST_OK) return fail(ST_MEMORY, "MEMORY");
    Skill *record = &engine->registry.items[index];
    if (has_level) record->level = level;
    if (has_target) record->target = target;
    printf("OK UPDATED %s\n", record->sid);
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const TokenList *tokens) {
    const char *keys[] = {"id"};
    KvList kv;
    if (!lex_split_kv(tokens, &kv) || !keys_are(&kv, keys, 1)) return fail(ST_SYNTAX, "SYNTAX");
    const char *sid = lex_kv_get(&kv, "id");
    if (reg_find(&engine->registry, sid) < 0) return fail(ST_NOT_FOUND, "NOT_FOUND");
    State state;
    if (reg_snapshot(&engine->registry, &state) != ST_OK) return fail(ST_MEMORY, "MEMORY");
    if (jrn_record(&engine->journal, state) != ST_OK) return fail(ST_MEMORY, "MEMORY");
    reg_remove(&engine->registry, sid);
    printf("OK REMOVED %s\n", sid);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const TokenList *tokens) {
    int64_t steps = 1;
    if (tokens->count > 0) {
        const char *keys[] = {"steps"};
        KvList kv;
        if (!lex_split_kv(tokens, &kv) || !keys_are(&kv, keys, 1)) return fail(ST_SYNTAX, "SYNTAX");
        if (!lex_bounded_int(lex_kv_get(&kv, "steps"), 1, 1000, &steps)) return fail(ST_BAD_ARG, "ARG");
    }
    State state;
    if (!jrn_undo(&engine->journal, steps, &state)) return fail(ST_EMPTY, "EMPTY");
    reg_restore(&engine->registry, &state);
    printf("OK ROLLBACK %" PRId64 "\n", steps);
    return ST_OK;
}
