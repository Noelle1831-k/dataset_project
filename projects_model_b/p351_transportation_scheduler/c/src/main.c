#include "common.h"

static const char *REGISTER_KEYS[8] = {
    "id", "origin", "destination", "mode", "distance_m", "duration_min", "cost_cents", "seats"
};
static const char *UPDATE_KEYS[5] = {"id", "mode", "duration_min", "cost_cents", "seats"};
static const char *FILTER_KEYS[5] = {"mode", "origin", "destination", "max_duration", "max_cost"};
static const char *PLAN_KEYS[4] = {"origin", "destination", "max_duration", "budget_cents"};

static bool parse_filter(const Pairs *pairs, FilterSpec *spec, Err *err) {
    const Pair *pair;
    memset(spec, 0, sizeof(*spec));
    if (!lex_optional(pairs, FILTER_KEYS, 5, err)) {
        return false;
    }
    pair = pairs_find(pairs, "mode");
    if (pair != NULL) {
        if (dom_mode_index(pair->value) < 0) {
            err_set(err, "ERR BAD_ARG");
            return false;
        }
        spec->has_mode = true;
        snprintf(spec->mode, sizeof(spec->mode), "%s", pair->value);
    }
    pair = pairs_find(pairs, "origin");
    if (pair != NULL) {
        spec->has_origin = true;
        if (!lex_token(pair->value, 32, spec->origin, sizeof(spec->origin), err)) {
            return false;
        }
    }
    pair = pairs_find(pairs, "destination");
    if (pair != NULL) {
        spec->has_destination = true;
        if (!lex_token(pair->value, 32, spec->destination, sizeof(spec->destination), err)) {
            return false;
        }
    }
    pair = pairs_find(pairs, "max_duration");
    if (pair != NULL) {
        spec->has_max_duration = true;
        if (!lex_int(pair->value, 1, 10000, &spec->max_duration, err)) {
            return false;
        }
    }
    pair = pairs_find(pairs, "max_cost");
    if (pair != NULL) {
        spec->has_max_cost = true;
        if (!lex_int(pair->value, 0, 10000000, &spec->max_cost, err)) {
            return false;
        }
    }
    return true;
}

static bool dispatch(Engine *engine, const char *command, char tokens[][TOKEN_CAP],
                     int count, Err *err) {
    Pairs pairs;
    if (!lex_parse_pairs(tokens, count, &pairs, err)) {
        return false;
    }
    if (strcmp(command, "REGISTER") == 0) {
        char id[33];
        if (!lex_require_exact(&pairs, REGISTER_KEYS, 8, err)
            || !ops_register(engine, &pairs, id, err)) {
            return false;
        }
        printf("OK REGISTER %s\n", id);
        return true;
    }
    if (strcmp(command, "UPDATE") == 0) {
        char id[33];
        if (!lex_optional(&pairs, UPDATE_KEYS, 5, err)
            || !ops_update(engine, &pairs, id, err)) {
            return false;
        }
        printf("OK UPDATE %s\n", id);
        return true;
    }
    if (strcmp(command, "REMOVE") == 0) {
        char id[33];
        if (!lex_require_exact(&pairs, UPDATE_KEYS, 1, err)
            || !ops_remove(engine, &pairs, id, err)) {
            return false;
        }
        printf("OK REMOVE %s\n", id);
        return true;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        int64_t steps;
        const char *step_keys[1] = {"steps"};
        if (!lex_require_exact(&pairs, step_keys, 1, err)
            || !ops_rollback(engine, &pairs, &steps, err)) {
            return false;
        }
        printf("OK ROLLBACK %" PRId64 "\n", steps);
        return true;
    }
    if (strcmp(command, "FILTER") == 0) {
        FilterSpec spec;
        TripVec selected;
        if (!parse_filter(&pairs, &spec, err) || !srch_filter(engine->reg, &spec, &selected)) {
            err_set(err, "ERR BAD_ARG");
            return false;
        }
        met_filter(&selected, stdout);
        vec_free(&selected);
        return true;
    }
    if (strcmp(command, "PLAN") == 0) {
        char origin[33];
        char destination[33];
        int64_t max_duration;
        int64_t budget;
        int64_t score;
        Trip best;
        StatusCode status;
        const Pair *pair;
        if (!lex_require_exact(&pairs, PLAN_KEYS, 4, err)) {
            return false;
        }
        pair = pairs_find(&pairs, "origin");
        if (!lex_token(pair->value, 32, origin, sizeof(origin), err)) {
            return false;
        }
        pair = pairs_find(&pairs, "destination");
        if (!lex_token(pair->value, 32, destination, sizeof(destination), err)) {
            return false;
        }
        pair = pairs_find(&pairs, "max_duration");
        if (!lex_int(pair->value, 1, 10000, &max_duration, err)) {
            return false;
        }
        pair = pairs_find(&pairs, "budget_cents");
        if (!lex_int(pair->value, 0, 10000000, &budget, err)) {
            return false;
        }
        status = srch_plan(engine->reg, origin, destination, max_duration, budget, &best, &score);
        if (status == ST_EMPTY) {
            err_set(err, "ERR NO_PLAN");
            return false;
        }
        met_plan(&best, score, stdout);
        return true;
    }
    if (strcmp(command, "REPORT") == 0) {
        const char *mode_keys[1] = {"mode"};
        const Pair *pair;
        TripVec selected;
        int i;
        vec_init(&selected);
        if (!lex_optional(&pairs, mode_keys, 1, err)) {
            return false;
        }
        pair = pairs_find(&pairs, "mode");
        if (pair != NULL && dom_mode_index(pair->value) < 0) {
            err_set(err, "ERR BAD_ARG");
            return false;
        }
        for (i = 0; i < engine->reg->len; ++i) {
            if (pair == NULL || strcmp(engine->reg->items[i].mode, pair->value) == 0) {
                if (!vec_push(&selected, &engine->reg->items[i])) {
                    vec_free(&selected);
                    err_set(err, "ERR BAD_ARG");
                    return false;
                }
            }
        }
        met_report(&selected, stdout);
        vec_free(&selected);
        return true;
    }
    err_set(err, "ERR UNKNOWN_CMD");
    return false;
}

int main(void) {
    Registry reg;
    Journal journal;
    Engine engine;
    char line[2048];
    reg_init(&reg);
    jrn_init(&journal);
    engine.reg = &reg;
    engine.jrn = &journal;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_CAP];
        int count = 0;
        Err err;
        char command[TOKEN_CAP];
        int i;
        memset(&err, 0, sizeof(err));
        if (!lex_tokenize(line, tokens, &count, &err)) {
            printf("%s\n", err.code);
            continue;
        }
        if (count == 0) {
            continue;
        }
        snprintf(command, sizeof(command), "%s", tokens[0]);
        for (i = 0; command[i] != '\0'; ++i) {
            command[i] = (char)toupper((unsigned char)command[i]);
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            reg_free(&reg);
            jrn_free(&journal);
            return 0;
        }
        if (!dispatch(&engine, command, tokens + 1, count - 1, &err)) {
            printf("%s\n", err.code[0] == '\0' ? "ERR BAD_ARG" : err.code);
        }
    }
    reg_free(&reg);
    jrn_free(&journal);
    return 0;
}
