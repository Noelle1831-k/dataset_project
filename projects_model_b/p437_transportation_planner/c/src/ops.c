#include "common.h"

static Schema g_add;
static Schema g_update;
static Schema g_id;
static Schema g_rollback;
static Schema g_filter;
static Schema g_rank;
static int g_built = 0;

static void spec_int(Schema *schema, const char *key, int64_t low, int64_t high) {
    FieldSpec *spec = &schema->specs[schema->count];
    memset(spec, 0, sizeof(FieldSpec));
    spec->key = key;
    spec->kind = FK_INT;
    spec->low = low;
    spec->high = high;
    spec->code = NULL;
    schema->count += 1;
}

static void spec_kind(Schema *schema, const char *key, FieldKind kind, const char *code) {
    FieldSpec *spec = &schema->specs[schema->count];
    memset(spec, 0, sizeof(FieldSpec));
    spec->key = key;
    spec->kind = kind;
    spec->code = code;
    schema->count += 1;
}

static void spec_choice(Schema *schema, const char *key, const char **options, int option_count,
                        const char *code) {
    FieldSpec *spec = &schema->specs[schema->count];
    int index = 0;
    memset(spec, 0, sizeof(FieldSpec));
    spec->key = key;
    spec->kind = FK_CHOICE;
    spec->code = code;
    for (index = 0; index < option_count && index < 6; index += 1) {
        spec->options[index] = options[index];
    }
    spec->option_count = option_count;
    schema->count += 1;
}

const Schema *ops_add_schema(void) {
    return &g_add;
}

const Schema *ops_update_schema(void) {
    return &g_update;
}

const Schema *ops_id_schema(void) {
    return &g_id;
}

const Schema *ops_rollback_schema(void) {
    return &g_rollback;
}

const Schema *ops_filter_schema(void) {
    return &g_filter;
}

const Schema *ops_rank_schema(void) {
    return &g_rank;
}

static void build_schemas(void) {
    static const char *field_options[3] = {"dist", "dur", "cost"};
    static const char *sort_options[5] = {"score", "dist", "dur", "cost", "id"};
    if (g_built) {
        return;
    }
    g_built = 1;
    memset(&g_add, 0, sizeof(g_add));
    spec_kind(&g_add, "id", FK_ID, NULL);
    spec_kind(&g_add, "mode", FK_MODE, NULL);
    spec_int(&g_add, "dist", 1, INT64_C(1000000));
    spec_int(&g_add, "dur", 1, INT64_C(100000));
    spec_int(&g_add, "cost", 0, INT64_C(10000000));

    memset(&g_update, 0, sizeof(g_update));
    spec_kind(&g_update, "id", FK_ID, NULL);
    spec_choice(&g_update, "field", field_options, 3, "BAD_VALUE");
    spec_int(&g_update, "value", 0, INT64_C(10000000));

    memset(&g_id, 0, sizeof(g_id));
    spec_kind(&g_id, "id", FK_ID, NULL);

    memset(&g_rollback, 0, sizeof(g_rollback));
    spec_int(&g_rollback, "n", 1, MAX_ROLLBACK);

    memset(&g_filter, 0, sizeof(g_filter));
    spec_kind(&g_filter, "mode", FK_MODE, NULL);
    spec_int(&g_filter, "maxcost", 0, INT64_C(10000000));
    spec_int(&g_filter, "mindist", 1, INT64_C(1000000));
    spec_int(&g_filter, "minscore", 0, INT64_C(10000));
    spec_choice(&g_filter, "sort", sort_options, 5, "BAD_SORT");
    spec_int(&g_filter, "k", 1, MAX_ROLLBACK);

    memset(&g_rank, 0, sizeof(g_rank));
    spec_kind(&g_rank, "mode", FK_MODE, NULL);
    spec_int(&g_rank, "k", 1, MAX_ROLLBACK);
}

void ops_init(Engine *engine) {
    build_schemas();
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

void ops_free(Engine *engine) {
    jrn_free(&engine->journal);
    reg_free(&engine->registry);
}

int ops_is_mutation(const char *verb) {
    return strcmp(verb, "ADD") == 0 || strcmp(verb, "UPDATE") == 0 ||
           strcmp(verb, "REMOVE") == 0 || strcmp(verb, "ROLLBACK") == 0;
}

static void push_error(Lines *lines, const char *code) {
    char buf[64];
    snprintf(buf, sizeof(buf), "ERR %s", code);
    lines_push(lines, buf);
}

static void apply_add(Engine *engine, const Request *req, Lines *lines) {
    static const char *required[5] = {"id", "mode", "dist", "dur", "cost"};
    ValueSet values;
    const char *err = NULL;
    Route route;
    char buf[96];
    if (!lex_decode_request(req, &g_add, required, 5, &values, &err)) {
        push_error(lines, err);
        return;
    }
    if (reg_find(&engine->registry, val_text(&values, "id")) != NULL) {
        push_error(lines, "DUP_ID");
        return;
    }
    dom_build(&values, &route);
    {
        Snapshot state;
        if (!reg_snapshot(&engine->registry, &state)) {
            push_error(lines, "BAD_ARG");
            return;
        }
        if (!jrn_record(&engine->journal, "ADD", &state)) {
            snap_free(&state);
            push_error(lines, "BAD_ARG");
            return;
        }
        snap_free(&state);
    }
    reg_add(&engine->registry, &route);
    snprintf(buf, sizeof(buf), "OK ADD id=%s total=%d", route.id, engine->registry.count);
    lines_push(lines, buf);
}

static void apply_update(Engine *engine, const Request *req, Lines *lines) {
    static const char *required[3] = {"id", "field", "value"};
    ValueSet values;
    const char *err = NULL;
    int64_t low = 0;
    int64_t high = 0;
    int64_t value = 0;
    const char *rid = NULL;
    const char *field = NULL;
    char buf[128];
    if (!lex_decode_request(req, &g_update, required, 3, &values, &err)) {
        push_error(lines, err);
        return;
    }
    rid = val_text(&values, "id");
    field = val_text(&values, "field");
    if (reg_find(&engine->registry, rid) == NULL) {
        push_error(lines, "NOT_FOUND");
        return;
    }
    if (!dom_field_bounds(field, &low, &high)) {
        push_error(lines, "BAD_VALUE");
        return;
    }
    value = val_num(&values, "value");
    if (value < low || value > high) {
        push_error(lines, "BAD_VALUE");
        return;
    }
    {
        Snapshot state;
        if (!reg_snapshot(&engine->registry, &state)) {
            push_error(lines, "BAD_ARG");
            return;
        }
        if (!jrn_record(&engine->journal, "UPDATE", &state)) {
            snap_free(&state);
            push_error(lines, "BAD_ARG");
            return;
        }
        snap_free(&state);
    }
    reg_update(&engine->registry, rid, field, value);
    snprintf(buf, sizeof(buf), "OK UPDATE id=%s field=%s value=%" PRId64, rid, field, value);
    lines_push(lines, buf);
}

static void apply_remove(Engine *engine, const Request *req, Lines *lines) {
    static const char *required[1] = {"id"};
    ValueSet values;
    const char *err = NULL;
    const char *rid = NULL;
    char buf[96];
    if (!lex_decode_request(req, &g_id, required, 1, &values, &err)) {
        push_error(lines, err);
        return;
    }
    rid = val_text(&values, "id");
    if (reg_find(&engine->registry, rid) == NULL) {
        push_error(lines, "NOT_FOUND");
        return;
    }
    {
        Snapshot state;
        if (!reg_snapshot(&engine->registry, &state)) {
            push_error(lines, "BAD_ARG");
            return;
        }
        if (!jrn_record(&engine->journal, "REMOVE", &state)) {
            snap_free(&state);
            push_error(lines, "BAD_ARG");
            return;
        }
        snap_free(&state);
    }
    reg_remove(&engine->registry, rid);
    snprintf(buf, sizeof(buf), "OK REMOVE id=%s remaining=%d", rid, engine->registry.count);
    lines_push(lines, buf);
}

static void apply_rollback(Engine *engine, const Request *req, Lines *lines) {
    static const char *required[1] = {"n"};
    ValueSet values;
    const char *err = NULL;
    Snapshot state;
    int64_t actual = 0;
    char buf[96];
    if (!lex_decode_request(req, &g_rollback, required, 1, &values, &err)) {
        push_error(lines, err);
        return;
    }
    if (!jrn_undo(&engine->journal, val_num(&values, "n"), &state, &err, &actual)) {
        push_error(lines, err);
        return;
    }
    reg_restore(&engine->registry, &state);
    snap_free(&state);
    snprintf(buf, sizeof(buf), "OK ROLLBACK restored=%" PRId64 " depth=%d", actual,
             jrn_depth(&engine->journal));
    lines_push(lines, buf);
}

void ops_apply(Engine *engine, const Request *req, Lines *lines) {
    if (strcmp(req->verb, "ADD") == 0) {
        apply_add(engine, req, lines);
        return;
    }
    if (strcmp(req->verb, "UPDATE") == 0) {
        apply_update(engine, req, lines);
        return;
    }
    if (strcmp(req->verb, "REMOVE") == 0) {
        apply_remove(engine, req, lines);
        return;
    }
    if (strcmp(req->verb, "ROLLBACK") == 0) {
        apply_rollback(engine, req, lines);
    }
}
