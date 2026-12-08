#include "common.h"

static const char *CREATE_KEYS[] = {
    "id", "len", "upper", "lower", "digits", "symbols", "ambiguous", "seed"
};
static const int CREATE_KEY_COUNT = 8;
static const char *UPDATE_KEYS[] = {
    "id", "len", "upper", "lower", "digits", "symbols", "ambiguous", "seed"
};
static const int UPDATE_KEY_COUNT = 8;

static StatusCode add_line(Output *out, const char *format, ...) {
    va_list args;
    va_start(args, format);
    StatusCode status = out_vadd(out, format, args);
    va_end(args);
    return status;
}

static StatusCode commit(OpsEngine *engine, const char *kind,
                         const Recipe *recipe, const Recipe *before,
                         int *revision_out) {
    reg_put(engine->reg, recipe);
    int revision = engine->reg->revision + 1;
    StatusCode status = jrn_record(engine->log, kind, recipe->rid, before,
                                   engine->reg->revision);
    if (status != ST_OK) {
        return status;
    }
    engine->reg->revision = revision;
    *revision_out = revision;
    return ST_OK;
}

void ops_init(OpsEngine *engine, Registry *registry, JournalLog *log) {
    engine->reg = registry;
    engine->log = log;
}

StatusCode ops_create(OpsEngine *engine, const ParsedLine *parsed,
                      Output *out) {
    StatusCode status = lex_reject_unknown(parsed, CREATE_KEYS, CREATE_KEY_COUNT);
    if (status != ST_OK) {
        return status;
    }
    Recipe recipe;
    status = dom_build_recipe(parsed, &recipe);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(engine->reg, recipe.rid) >= 0) {
        return ST_DUPLICATE;
    }
    int revision = 0;
    status = commit(engine, "create", &recipe, NULL, &revision);
    if (status != ST_OK) {
        return status;
    }
    return add_line(out, "OK CREATE id=%s rev=%d", recipe.rid, revision);
}

StatusCode ops_update(OpsEngine *engine, const ParsedLine *parsed, Output *out) {
    StatusCode status = lex_reject_unknown(parsed, UPDATE_KEYS, UPDATE_KEY_COUNT);
    if (status != ST_OK) {
        return status;
    }
    char rid[MAX_ID_LEN + 1];
    status = lex_parse_id(parsed, "id", true, rid);
    if (status != ST_OK) {
        return status;
    }
    Recipe *current = reg_get(engine->reg, rid);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    int changed = 0;
    for (int i = 0; i < UPDATE_KEY_COUNT; ++i) {
        if (strcmp(UPDATE_KEYS[i], "id") != 0 &&
            lex_value(parsed, UPDATE_KEYS[i]) != NULL) {
            changed += 1;
        }
    }
    if (changed == 0) {
        return ST_BAD_ARG;
    }
    Recipe before;
    dom_copy(&before, current);
    int64_t number = 0;
    status = lex_parse_int(parsed, "len", 4, 128, false, current->length, &number);
    if (status != ST_OK) {
        return status;
    }
    int length = (int)number;
    int upper = 0, lower = 0, digits = 0, symbols = 0, ambiguous = 0;
    status = lex_parse_bool(parsed, "upper", false, current->upper, &upper);
    if (status == ST_OK) status = lex_parse_bool(parsed, "lower", false, current->lower, &lower);
    if (status == ST_OK) status = lex_parse_bool(parsed, "digits", false, current->digits, &digits);
    if (status == ST_OK) status = lex_parse_bool(parsed, "symbols", false, current->symbols, &symbols);
    if (status == ST_OK) status = lex_parse_bool(parsed, "ambiguous", false, current->ambiguous, &ambiguous);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(parsed, "seed", 1, 2147483647, false, current->seed, &number);
    if (status != ST_OK) {
        return status;
    }
    dom_validate_policy(length, upper, lower, digits, symbols, &status);
    if (status != ST_OK) {
        return status;
    }
    current->length = length;
    current->upper = upper;
    current->lower = lower;
    current->digits = digits;
    current->symbols = symbols;
    current->ambiguous = ambiguous;
    current->seed = number;
    dom_invalidate(current);
    int revision = 0;
    status = commit(engine, "update", current, &before, &revision);
    if (status != ST_OK) {
        return status;
    }
    return add_line(out, "OK UPDATE id=%s rev=%d version=%d", rid, revision,
                   current->version);
}

StatusCode ops_remove(OpsEngine *engine, const ParsedLine *parsed, Output *out) {
    const char *allowed[] = {"id"};
    StatusCode status = lex_reject_unknown(parsed, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    char rid[MAX_ID_LEN + 1];
    status = lex_parse_id(parsed, "id", true, rid);
    if (status != ST_OK) {
        return status;
    }
    int index = reg_find(engine->reg, rid);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    Recipe before;
    dom_copy(&before, &engine->reg->items[index]);
    reg_remove(engine->reg, rid);
    int revision = engine->reg->revision + 1;
    status = jrn_record(engine->log, "remove", rid, &before,
                        engine->reg->revision);
    if (status != ST_OK) {
        return status;
    }
    engine->reg->revision = revision;
    return add_line(out, "OK REMOVE id=%s rev=%d", rid, revision);
}

int ops_materialize(const Recipe *recipe, char *out, size_t cap) {
    char storage[MAX_POOLS][POOL_BUF];
    const char *pools[MAX_POOLS];
    int pool_count = dom_fill_pools(recipe, storage, pools);
    if (pool_count <= 0 || recipe->length <= 0) {
        return 0;
    }
    char chars[MAX_PASSWORD_LEN];
    int used = 0;
    uint32_t state = (uint32_t)recipe->seed;
    for (int i = 0; i < pool_count; ++i) {
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
        size_t size = strlen(pools[i]);
        chars[used++] = pools[i][state % size];
    }
    while (used < recipe->length) {
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
        const char *pool = pools[state % (uint32_t)pool_count];
        size_t size = strlen(pool);
        chars[used++] = pool[state % size];
    }
    for (int pos = used - 1; pos > 0; --pos) {
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
        int swap = (int)(state % (uint32_t)(pos + 1));
        char saved = chars[pos];
        chars[pos] = chars[swap];
        chars[swap] = saved;
    }
    if ((size_t)used >= cap) {
        return 0;
    }
    for (int i = 0; i < used; ++i) {
        out[i] = chars[i];
    }
    out[used] = '\0';
    return used;
}

StatusCode ops_generate(OpsEngine *engine, const ParsedLine *parsed,
                        Output *out) {
    const char *allowed[] = {"id"};
    StatusCode status = lex_reject_unknown(parsed, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    char rid[MAX_ID_LEN + 1];
    status = lex_parse_id(parsed, "id", true, rid);
    if (status != ST_OK) {
        return status;
    }
    Recipe *recipe = reg_get(engine->reg, rid);
    if (recipe == NULL) {
        return ST_NOT_FOUND;
    }
    Recipe before;
    dom_copy(&before, recipe);
    int length = ops_materialize(recipe, recipe->password, MAX_PASSWORD_LEN + 1);
    if (length == 0) {
        return ST_STATE;
    }
    recipe->generated = true;
    recipe->entropy = recipe->length * (dom_ilog2(dom_pool_size(recipe)) > 0
                                            ? dom_ilog2(dom_pool_size(recipe))
                                            : 1);
    recipe->score = dom_signed_score(recipe);
    recipe->version += 1;
    int revision = 0;
    status = commit(engine, "generate", recipe, &before, &revision);
    if (status != ST_OK) {
        return status;
    }
    return add_line(out, "PASSWORD id=%s value=%s len=%d entropy=%d score=%d rev=%d version=%d",
                   rid, recipe->password, recipe->length, recipe->entropy,
                   recipe->score, revision, recipe->version);
}

StatusCode ops_rollback(OpsEngine *engine, const ParsedLine *parsed, Output *out) {
    const char *allowed[] = {"steps"};
    StatusCode status = lex_reject_unknown(parsed, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t number = 0;
    status = lex_parse_int(parsed, "steps", 1, 1000, true, 0, &number);
    if (status != ST_OK) {
        return status;
    }
    int steps = (int)number;
    if (!jrn_can_rollback(engine->log, steps)) {
        return ST_ROLLBACK;
    }
    int revision = engine->reg->revision;
    for (int i = 0; i < steps; ++i) {
        JournalEntry *entry = jrn_pop(engine->log);
        if (entry == NULL) {
            return ST_ROLLBACK;
        }
        if (strcmp(entry->kind, "create") == 0) {
            reg_remove_any(engine->reg, entry->rid);
        } else {
            reg_put(engine->reg, &entry->before);
        }
        revision = entry->revision_before;
    }
    engine->reg->revision = revision;
    return add_line(out, "OK ROLLBACK steps=%d rev=%d", steps, revision);
}
