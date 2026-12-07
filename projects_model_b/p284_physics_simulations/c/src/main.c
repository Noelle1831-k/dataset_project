#include "common.h"

static const char *const BODY_KEYS[] = {"id", "mass", "x", "v", "q"};
static const char *const FILTER_NAMES[] = {"mass", "x", "v", "q"};
static const char *const FILTER_ALLOWED[] = {
    "mass_min", "mass_max", "x_min", "x_max", "v_min", "v_max",
    "q_min", "q_max", "sort", "desc", "limit"
};
static const char *const SORT_CHOICES[] = {"id", "mass", "x", "v", "ke"};

static void filter_bounds(int field, i64 *low, i64 *high) {
    switch (field) {
    case FIELD_MASS: *low = 0; *high = 10000; break;
    case FIELD_X: *low = -1000000000000LL; *high = 1000000000000LL; break;
    case FIELD_V: *low = -1000000; *high = 1000000; break;
    default: *low = -1000; *high = 1000; break;
    }
}

static StatusCode decode_body(const PairList *pairs, Body *body) {
    StatusCode status = lex_select(pairs, BODY_KEYS, 5, BODY_KEYS, 5);
    if (status != ST_OK) return status;
    char ident[IDENT_MAX + 1];
    status = lex_parse_id(lex_get(pairs, "id"), ident);
    if (status != ST_OK) return status;
    i64 values[FIELD_COUNT];
    for (int field = 0; field < FIELD_COUNT; field++) {
        i64 low = 0, high = 0;
        dom_bounds(field, &low, &high);
        status = lex_scalar(pairs, BODY_KEYS[field + 1], low, high, false, 0, &values[field]);
        if (status != ST_OK) return status;
    }
    return dom_make_body(ident, values[FIELD_MASS], values[FIELD_X],
                         values[FIELD_V], values[FIELD_Q], body);
}

static StatusCode handle_register(const TokenList *args, Engine *engine) {
    PairList pairs;
    StatusCode status = lex_parse_pairs(args, &pairs);
    if (status != ST_OK) return status;
    Body body;
    status = decode_body(&pairs, &body);
    if (status != ST_OK) return status;
    status = eng_register(engine, &body);
    if (status != ST_OK) return status;
    char line[512];
    met_body_line("OK REGISTER", &body, line, sizeof(line));
    printf("%s\n", line);
    return ST_OK;
}

static StatusCode handle_update(const TokenList *args, Engine *engine) {
    PairList pairs;
    StatusCode status = lex_parse_pairs(args, &pairs);
    if (status != ST_OK) return status;
    status = lex_select(&pairs, BODY_KEYS, 5, BODY_KEYS, 1);
    if (status != ST_OK) return status;
    char ident[IDENT_MAX + 1];
    status = lex_parse_id(lex_get(&pairs, "id"), ident);
    if (status != ST_OK) return status;
    i64 values[FIELD_COUNT] = {0, 0, 0, 0};
    bool flags[FIELD_COUNT] = {false, false, false, false};
    for (int field = 0; field < FIELD_COUNT; field++) {
        if (!lex_has(&pairs, BODY_KEYS[field + 1])) continue;
        i64 low = 0, high = 0;
        dom_bounds(field, &low, &high);
        status = lex_scalar(&pairs, BODY_KEYS[field + 1], low, high, false, 0, &values[field]);
        if (status != ST_OK) return status;
        flags[field] = true;
    }
    Body revised;
    status = eng_update(engine, ident, values, flags, &revised);
    if (status != ST_OK) return status;
    char line[512];
    met_body_line("OK UPDATE", &revised, line, sizeof(line));
    printf("%s\n", line);
    return ST_OK;
}

static StatusCode handle_remove(const TokenList *args, Engine *engine) {
    PairList pairs;
    StatusCode status = lex_parse_pairs(args, &pairs);
    if (status != ST_OK) return status;
    status = lex_select(&pairs, BODY_KEYS, 1, BODY_KEYS, 1);
    if (status != ST_OK) return status;
    char ident[IDENT_MAX + 1];
    status = lex_parse_id(lex_get(&pairs, "id"), ident);
    if (status != ST_OK) return status;
    status = eng_remove(engine, ident);
    if (status != ST_OK) return status;
    printf("OK REMOVE id=%s\n", ident);
    return ST_OK;
}

static StatusCode handle_step(const TokenList *args, Engine *engine) {
    PairList pairs;
    StatusCode status = lex_parse_pairs(args, &pairs);
    if (status != ST_OK) return status;
    static const char *const keys[] = {"ticks", "g"};
    status = lex_select(&pairs, keys, 2, keys, 1);
    if (status != ST_OK) return status;
    i64 ticks = 0, gravity = 0;
    status = lex_scalar(&pairs, "ticks", 1, 1000, false, 0, &ticks);
    if (status != ST_OK) return status;
    status = lex_scalar(&pairs, "g", -1000, 1000, true, 0, &gravity);
    if (status != ST_OK) return status;
    status = eng_step(engine, ticks, gravity);
    if (status != ST_OK) return status;
    printf("OK STEP ticks=%" PRId64 " g=%" PRId64 " bodies=%d time=%" PRId64 "\n",
           ticks, gravity, reg_count(&engine->registry), engine->time);
    return ST_OK;
}

static StatusCode handle_rollback(const TokenList *args, Engine *engine) {
    PairList pairs;
    StatusCode status = lex_parse_pairs(args, &pairs);
    if (status != ST_OK) return status;
    static const char *const keys[] = {"n"};
    status = lex_select(&pairs, keys, 1, keys, 1);
    if (status != ST_OK) return status;
    i64 count = 0;
    status = lex_scalar(&pairs, "n", 1, HISTORY_LIMIT, false, 0, &count);
    if (status != ST_OK) return status;
    status = eng_rollback(engine, (int)count);
    if (status != ST_OK) return status;
    printf("OK ROLLBACK n=%" PRId64 " bodies=%d time=%" PRId64 " rev=%d\n",
           count, reg_count(&engine->registry), engine->time, jrn_size(&engine->journal));
    return ST_OK;
}

static StatusCode build_spec(const PairList *pairs, FilterSpec *spec) {
    srch_spec_init(spec);
    for (int field = 0; field < FIELD_COUNT; field++) {
        i64 low = 0, high = 0;
        filter_bounds(field, &low, &high);
        char key[16];
        snprintf(key, sizeof(key), "%s_min", FILTER_NAMES[field]);
        if (lex_has(pairs, key)) {
            i64 value = 0;
            StatusCode status = lex_scalar(pairs, key, low, high, false, 0, &value);
            if (status != ST_OK) return status;
            srch_set_min(spec, field, value);
        }
        snprintf(key, sizeof(key), "%s_max", FILTER_NAMES[field]);
        if (lex_has(pairs, key)) {
            i64 value = 0;
            StatusCode status = lex_scalar(pairs, key, low, high, false, 0, &value);
            if (status != ST_OK) return status;
            srch_set_max(spec, field, value);
        }
        if (spec->has_min[field] && spec->has_max[field] &&
            spec->min_value[field] > spec->max_value[field])
            return ST_BAD_ARG;
    }
    return ST_OK;
}

static StatusCode handle_filter(const TokenList *args, Engine *engine) {
    PairList pairs;
    StatusCode status = lex_parse_pairs(args, &pairs);
    if (status != ST_OK) return status;
    status = lex_select(&pairs, FILTER_ALLOWED, 11, FILTER_ALLOWED, 0);
    if (status != ST_OK) return status;
    FilterSpec spec;
    status = build_spec(&pairs, &spec);
    if (status != ST_OK) return status;
    const char *sort_name = "id";
    status = lex_literal(&pairs, "sort", SORT_CHOICES, 5, true, "id", &sort_name);
    if (status != ST_OK) return status;
    SortKey key;
    status = srch_sort_key(sort_name, &key);
    if (status != ST_OK) return status;
    i64 desc = 0;
    status = lex_scalar(&pairs, "desc", 0, 1, true, 0, &desc);
    if (status != ST_OK) return status;
    i64 limit = MAX_BODIES;
    status = lex_scalar(&pairs, "limit", 0, MAX_BODIES, true, MAX_BODIES, &limit);
    if (status != ST_OK) return status;
    Ranked ranked;
    status = srch_select(&engine->registry, &spec, key, desc == 1, (int)limit, &ranked);
    if (status != ST_OK) return status;
    printf("FILTER matched=%d returned=%d\n", ranked.matched, ranked.visible_count);
    char line[512];
    for (int i = 0; i < ranked.visible_count; i++) {
        met_body_line("ITEM", &ranked.visible[i], line, sizeof(line));
        printf("%s\n", line);
    }
    return ST_OK;
}

static StatusCode handle_report(const TokenList *args, Engine *engine) {
    PairList pairs;
    StatusCode status = lex_parse_pairs(args, &pairs);
    if (status != ST_OK) return status;
    static const char *const keys[] = {"id"};
    status = lex_select(&pairs, keys, 1, keys, 0);
    if (status != ST_OK) return status;
    if (lex_has(&pairs, "id")) {
        char ident[IDENT_MAX + 1];
        status = lex_parse_id(lex_get(&pairs, "id"), ident);
        if (status != ST_OK) return status;
        const Body *body = reg_find(&engine->registry, ident);
        if (body == NULL) return ST_NOT_FOUND;
        char line[512];
        met_body_line("BODY", body, line, sizeof(line));
        printf("%s\n", line);
        return ST_OK;
    }
    Stats stats;
    met_evaluate(&engine->registry, engine->steps, engine->time, &stats);
    char line[512];
    met_report_line(&stats, line, sizeof(line));
    printf("%s\n", line);
    return ST_OK;
}

static StatusCode dispatch(const char *command, const TokenList *args, Engine *engine) {
    if (strcmp(command, "REGISTER") == 0) return handle_register(args, engine);
    if (strcmp(command, "UPDATE") == 0) return handle_update(args, engine);
    if (strcmp(command, "REMOVE") == 0) return handle_remove(args, engine);
    if (strcmp(command, "STEP") == 0) return handle_step(args, engine);
    if (strcmp(command, "ROLLBACK") == 0) return handle_rollback(args, engine);
    if (strcmp(command, "FILTER") == 0) return handle_filter(args, engine);
    if (strcmp(command, "REPORT") == 0) return handle_report(args, engine);
    return ST_UNKNOWN;
}

int main(void) {
    Engine engine;
    eng_init(&engine);
    char input[4096];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        input[strcspn(input, "\r\n")] = '\0';
        TokenList tokens;
        StatusCode status = lex_split(input, &tokens);
        if (status != ST_OK) {
            printf("ERR %s\n", st_name(status));
            continue;
        }
        if (tokens.count == 0) continue;
        char command[TOKEN_MAX];
        strcpy(command, tokens.items[0].text);
        for (size_t i = 0; command[i] != '\0'; i++)
            command[i] = (char)toupper((unsigned char)command[i]);
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) break;
        TokenList args;
        args.count = tokens.count - 1;
        for (int i = 1; i < tokens.count; i++) args.items[i - 1] = tokens.items[i];
        status = dispatch(command, &args, &engine);
        if (status != ST_OK) printf("ERR %s\n", st_name(status));
    }
    return 0;
}
