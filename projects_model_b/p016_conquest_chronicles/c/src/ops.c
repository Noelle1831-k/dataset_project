#include "common.h"

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

static void set_error(OpResult *result, const char *code) {
    result->ok = 0;
    result->code = code;
}

static bool get_integer(const char *token, int64_t low, int64_t high,
                        OpResult *result, int64_t *out) {
    LexStatus status = lex_bounded_int(token, low, high, out);
    if (status == LEX_RANGE) {
        set_error(result, "RANGE");
        return false;
    }
    if (status != LEX_OK) {
        set_error(result, "SYNTAX");
        return false;
    }
    return true;
}

void ops_register(OperationEngine *engine, const TokenList *tokens,
                  OpResult *result) {
    int64_t pid = 0;
    int64_t garrison = 0;
    int64_t resource = 0;
    int64_t tech = 0;
    int64_t owner = 0;
    if (!get_integer(tokens->words[1], C_ID_MIN, C_ID_MAX, result, &pid) ||
        !get_integer(tokens->words[3], 0, C_GARRISON_MAX, result, &garrison) ||
        !get_integer(tokens->words[4], 0, C_RESOURCE_MAX, result, &resource) ||
        !get_integer(tokens->words[5], 0, C_TECH_MAX, result, &tech) ||
        !get_integer(tokens->words[6], 0, C_OWNER_MAX, result, &owner)) {
        return;
    }
    Province province;
    const char *error = dom_build_province(pid, tokens->words[2], garrison,
                                           resource, tech, owner, &province);
    if (error != NULL) {
        set_error(result, error);
        return;
    }
    if (reg_contains(engine->registry, pid)) {
        set_error(result, "EXISTS");
        return;
    }
    if (!jrn_record(engine->journal, engine->registry) ||
        !reg_add(engine->registry, &province)) {
        set_error(result, "INTERNAL");
        return;
    }
    result->ok = 1;
    result->code = NULL;
    snprintf(result->line, sizeof(result->line), "OK REGISTER %" PRId64, pid);
}

void ops_muster(OperationEngine *engine, const TokenList *tokens,
                OpResult *result) {
    int64_t pid = 0;
    int64_t troops = 0;
    if (!get_integer(tokens->words[1], C_ID_MIN, C_ID_MAX, result, &pid) ||
        !get_integer(tokens->words[2], C_TROOP_MIN, C_TROOP_MAX,
                      result, &troops)) {
        return;
    }
    StatusCode status;
    Province *province = reg_require(engine->registry, pid, &status);
    if (province == NULL) {
        set_error(result, "NOT_FOUND");
        return;
    }
    if (province->owner != 1) {
        set_error(result, "STATE");
        return;
    }
    if (!dom_troops_ok(troops)) {
        set_error(result, "RANGE");
        return;
    }
    int64_t cost = troops * 3;
    if (province->resource < cost) {
        set_error(result, "RESOURCE");
        return;
    }
    if (province->garrison + troops > C_GARRISON_MAX) {
        set_error(result, "RANGE");
        return;
    }
    if (!jrn_record(engine->journal, engine->registry)) {
        set_error(result, "INTERNAL");
        return;
    }
    province->resource -= cost;
    province->garrison += troops;
    result->ok = 1;
    result->code = NULL;
    snprintf(result->line, sizeof(result->line),
             "OK MUSTER %" PRId64 " %" PRId64, pid, province->garrison);
}

void ops_march(OperationEngine *engine, const TokenList *tokens,
               OpResult *result) {
    int64_t source_id = 0;
    int64_t target_id = 0;
    int64_t troops = 0;
    if (!get_integer(tokens->words[1], C_ID_MIN, C_ID_MAX,
                     result, &source_id) ||
        !get_integer(tokens->words[2], C_ID_MIN, C_ID_MAX,
                     result, &target_id) ||
        !get_integer(tokens->words[3], C_TROOP_MIN, C_TROOP_MAX,
                     result, &troops)) {
        return;
    }
    if (source_id == target_id) {
        set_error(result, "STATE");
        return;
    }
    StatusCode status;
    Province *source = reg_require(engine->registry, source_id, &status);
    if (source == NULL) {
        set_error(result, "NOT_FOUND");
        return;
    }
    Province *target = reg_require(engine->registry, target_id, &status);
    if (target == NULL) {
        set_error(result, "NOT_FOUND");
        return;
    }
    if (source->owner != 1 || target->owner == 1) {
        set_error(result, "STATE");
        return;
    }
    if (!dom_troops_ok(troops)) {
        set_error(result, "RANGE");
        return;
    }
    if (source->garrison < troops) {
        set_error(result, "FORCE");
        return;
    }
    int64_t attack = troops * (10000 + source->tech) / 10000;
    int64_t multiplier = dom_multiplier(target->terrain);
    int64_t defence = target->garrison * multiplier / 1000;
    if (!jrn_record(engine->journal, engine->registry)) {
        set_error(result, "INTERNAL");
        return;
    }
    source->garrison -= troops;
    result->ok = 1;
    result->code = NULL;
    if (attack > defence) {
        target->owner = 1;
        target->garrison = (attack - defence) / 2;
        if (target->garrison < 1) {
            target->garrison = 1;
        }
        if (source->tech / 2 > target->tech) {
            target->tech = source->tech / 2;
        }
        snprintf(result->line, sizeof(result->line),
                 "OK CONQUER %" PRId64 " %" PRId64,
                 target_id, target->garrison);
        return;
    }
    int64_t removed = attack * 1000 / multiplier / 2;
    target->garrison -= removed;
    if (target->garrison < 0) {
        target->garrison = 0;
    }
    snprintf(result->line, sizeof(result->line),
             "OK REPEL %" PRId64 " %" PRId64, target_id, target->garrison);
}
