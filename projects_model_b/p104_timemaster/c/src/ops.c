#include "common.h"

static const char *REGISTER_KEYS[] = {"id", "day", "start", "dur", "pri"};
static const char *UPDATE_KEYS[] = {"id", "day", "start", "dur", "pri", "state"};
static const char *FIELD_KEYS[] = {"day", "start", "dur", "pri"};
static const char *ID_KEY[] = {"id"};

void ops_init(OpsEngine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

static bool ops_conflicts(OpsEngine *engine, const Task *candidate) {
    Registry *registry = engine->registry;
    for (size_t index = 0; index < registry->count; index++) {
        Task *other = registry->items[index];
        if (strcmp(other->id, candidate->id) != 0 && dom_overlaps(candidate, other)) {
            return true;
        }
    }
    return false;
}

static void ops_alert(Registry *registry, int64_t day) {
    int64_t load = reg_day_load(registry, day);
    if (load > OVERLOAD_LIMIT) {
        printf("ALERT day=%" PRId64 " load=%" PRId64 " limit=%d\n", day, load, OVERLOAD_LIMIT);
    }
}

StatusCode ops_add_task(OpsEngine *engine, const LexResult *args) {
    if (lex_reject_unknown(args, REGISTER_KEYS, 5)) {
        lex_print_error("ARG_SYNTAX");
        return ST_BAD_ARG;
    }
    if (lex_missing(args, REGISTER_KEYS, 5) != NULL) {
        lex_print_error("ARG_MISSING");
        return ST_BAD_ARG;
    }
    const char *tid = lex_arg(args, "id");
    if (!lex_valid_id(tid)) {
        lex_print_error("ARG_TYPE");
        return ST_BAD_ARG;
    }
    int64_t values[4] = {0, 0, 0, 0};
    for (int index = 0; index < 4; index++) {
        if (!lex_decode_int(lex_arg(args, FIELD_KEYS[index]), &values[index])) {
            lex_print_error("ARG_TYPE");
            return ST_BAD_ARG;
        }
    }
    for (int index = 0; index < 4; index++) {
        if (!dom_range_ok(FIELD_KEYS[index], values[index])) {
            lex_print_error("RANGE");
            return ST_BAD_ARG;
        }
    }
    if (reg_has(engine->registry, tid)) {
        lex_print_error("DUP_ID");
        return ST_BAD_ARG;
    }
    Task task = dom_task_make(tid, values[0], values[1], values[2], values[3]);
    if (ops_conflicts(engine, &task)) {
        lex_print_error("CONFLICT");
        return ST_BAD_ARG;
    }
    jrn_record(engine->journal, "register", tid, false, NULL);
    reg_insert(engine->registry, &task);
    printf("OK REGISTER %s day=%" PRId64 " start=%" PRId64 " end=%" PRId64 " pri=%" PRId64 "\n",
           tid, task.day, task.start, dom_end(&task), task.pri);
    ops_alert(engine->registry, task.day);
    return ST_OK;
}

StatusCode ops_update(OpsEngine *engine, const LexResult *args) {
    if (lex_reject_unknown(args, UPDATE_KEYS, 6)) {
        lex_print_error("ARG_SYNTAX");
        return ST_BAD_ARG;
    }
    if (lex_arg(args, "id") == NULL) {
        lex_print_error("ARG_MISSING");
        return ST_BAD_ARG;
    }
    bool touched = false;
    for (int index = 1; index < 6; index++) {
        if (lex_arg(args, UPDATE_KEYS[index]) != NULL) {
            touched = true;
        }
    }
    if (!touched) {
        lex_print_error("ARG_MISSING");
        return ST_BAD_ARG;
    }
    const char *tid = lex_arg(args, "id");
    if (!lex_valid_id(tid)) {
        lex_print_error("ARG_TYPE");
        return ST_BAD_ARG;
    }
    Task *current = reg_find(engine->registry, tid);
    if (current == NULL) {
        lex_print_error("NOT_FOUND");
        return ST_NOT_FOUND;
    }
    Task candidate = *current;
    for (int index = 0; index < 4; index++) {
        const char *text = lex_arg(args, FIELD_KEYS[index]);
        if (text == NULL) {
            continue;
        }
        int64_t value = 0;
        if (!lex_decode_int(text, &value)) {
            lex_print_error("ARG_TYPE");
            return ST_BAD_ARG;
        }
        if (!dom_range_ok(FIELD_KEYS[index], value)) {
            lex_print_error("RANGE");
            return ST_BAD_ARG;
        }
        if (strcmp(FIELD_KEYS[index], "day") == 0) {
            candidate.day = value;
        } else if (strcmp(FIELD_KEYS[index], "start") == 0) {
            candidate.start = value;
        } else if (strcmp(FIELD_KEYS[index], "dur") == 0) {
            candidate.dur = value;
        } else {
            candidate.pri = value;
        }
    }
    const char *state_text = lex_arg(args, "state");
    if (state_text != NULL) {
        TaskState parsed = ST_PENDING;
        if (!dom_parse_state(state_text, &parsed)) {
            lex_print_error("ARG_TYPE");
            return ST_BAD_ARG;
        }
        candidate.state = parsed;
    }
    if (ops_conflicts(engine, &candidate)) {
        lex_print_error("CONFLICT");
        return ST_BAD_ARG;
    }
    jrn_record(engine->journal, "update", tid, true, current);
    reg_replace(engine->registry, &candidate);
    printf("OK UPDATE %s day=%" PRId64 " start=%" PRId64 " end=%" PRId64
           " dur=%" PRId64 " pri=%" PRId64 " state=%s\n",
           tid, candidate.day, candidate.start, dom_end(&candidate),
           candidate.dur, candidate.pri, dom_state_name(candidate.state));
    ops_alert(engine->registry, candidate.day);
    return ST_OK;
}

StatusCode ops_remove(OpsEngine *engine, const LexResult *args) {
    if (lex_reject_unknown(args, ID_KEY, 1)) {
        lex_print_error("ARG_SYNTAX");
        return ST_BAD_ARG;
    }
    if (lex_arg(args, "id") == NULL) {
        lex_print_error("ARG_MISSING");
        return ST_BAD_ARG;
    }
    const char *tid = lex_arg(args, "id");
    if (!lex_valid_id(tid)) {
        lex_print_error("ARG_TYPE");
        return ST_BAD_ARG;
    }
    Task *current = reg_find(engine->registry, tid);
    if (current == NULL) {
        lex_print_error("NOT_FOUND");
        return ST_NOT_FOUND;
    }
    jrn_record(engine->journal, "remove", tid, true, current);
    reg_remove(engine->registry, tid);
    printf("OK REMOVE %s\n", tid);
    return ST_OK;
}
