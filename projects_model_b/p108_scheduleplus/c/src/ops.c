#include "common.h"

static const char *const ADD_KEYS[] = {"id", "title", "dur", "pri", "start", "tag"};
static const char *const UPDATE_KEYS[] = {"id", "dur", "pri", "start", "progress", "title", "tag"};
static const char *const ID_KEYS[] = {"id"};
static const char *const ROLLBACK_KEYS[] = {"n"};

static StatusCode take_int(const PairMap *pairs, const char *key, long long low, long long high,
                           int *out)
{
    long long value = 0;
    const char *raw = pair_get(pairs, key);
    StatusCode code = ST_OK;
    if (raw == NULL) {
        return ST_BAD_ARG;
    }
    code = lex_integer(raw, low, high, &value);
    if (code != ST_OK) {
        return code;
    }
    *out = (int)value;
    return ST_OK;
}

StatusCode ops_add(Registry *reg, Journal *log, const PairMap *pairs)
{
    const char *id = pair_get(pairs, "id");
    const char *title = pair_get(pairs, "title");
    const char *tag = pair_get(pairs, "tag");
    int dur = 0;
    int pri = 0;
    int start = 0;
    Task task;
    StatusCode code = ST_OK;
    if (id == NULL || title == NULL || pair_get(pairs, "dur") == NULL ||
        pair_get(pairs, "pri") == NULL || pair_get(pairs, "start") == NULL) {
        return ST_BAD_ARG;
    }
    if (tag == NULL) {
        tag = "general";
    }
    if (!lex_id(id) || !lex_label(title, 24) || !lex_label(tag, 16)) {
        return ST_BAD_ARG;
    }
    code = take_int(pairs, "dur", 1, 600, &dur);
    if (code != ST_OK) {
        return code;
    }
    code = take_int(pairs, "pri", 0, 100, &pri);
    if (code != ST_OK) {
        return code;
    }
    code = take_int(pairs, "start", 0, 10080, &start);
    if (code != ST_OK) {
        return code;
    }
    if (reg_find(reg, id) >= 0) {
        return ST_DUP;
    }
    code = dom_build(&task, id, title, dur, pri, start, tag);
    if (code != ST_OK) {
        return code;
    }
    code = reg_insert(reg, &task);
    if (code != ST_OK) {
        return code;
    }
    jrn_record(log, "ADD", reg);
    printf("OK ADD %s %s\n", task.id, dom_flow_name(dom_flow(&task)));
    return ST_OK;
}

static bool has_mutable(const PairMap *pairs)
{
    return pair_has(pairs, "dur") || pair_has(pairs, "pri") || pair_has(pairs, "start") ||
           pair_has(pairs, "progress") || pair_has(pairs, "title") || pair_has(pairs, "tag");
}

StatusCode ops_update(Registry *reg, Journal *log, const PairMap *pairs)
{
    const char *id = pair_get(pairs, "id");
    const char *raw = NULL;
    int index = -1;
    int value = 0;
    Task draft;
    StatusCode code = ST_OK;
    if (id == NULL || !lex_id(id)) {
        return ST_BAD_ARG;
    }
    index = reg_find(reg, id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    if (!has_mutable(pairs)) {
        return ST_BAD_ARG;
    }
    draft = reg->items[index];
    if (pair_has(pairs, "dur")) {
        code = take_int(pairs, "dur", 1, 600, &draft.dur);
        if (code != ST_OK) {
            return code;
        }
    }
    if (pair_has(pairs, "pri")) {
        code = take_int(pairs, "pri", 0, 100, &draft.pri);
        if (code != ST_OK) {
            return code;
        }
    }
    if (pair_has(pairs, "start")) {
        code = take_int(pairs, "start", 0, 10080, &draft.start);
        if (code != ST_OK) {
            return code;
        }
    }
    if (pair_has(pairs, "progress")) {
        code = take_int(pairs, "progress", 0, 100, &value);
        if (code != ST_OK) {
            return code;
        }
        dom_progress(&draft, value);
    }
    if (pair_has(pairs, "title")) {
        raw = pair_get(pairs, "title");
        if (!lex_label(raw, 24)) {
            return ST_BAD_ARG;
        }
        snprintf(draft.title, TITLE_CAP, "%s", raw);
    }
    if (pair_has(pairs, "tag")) {
        raw = pair_get(pairs, "tag");
        if (!lex_label(raw, 16)) {
            return ST_BAD_ARG;
        }
        snprintf(draft.tag, TAG_CAP, "%s", raw);
    }
    reg->items[index] = draft;
    jrn_record(log, "UPDATE", reg);
    printf("OK UPDATE %s %s\n", draft.id, dom_flow_name(dom_flow(&draft)));
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *log, const PairMap *pairs)
{
    const char *id = pair_get(pairs, "id");
    if (id == NULL || !lex_id(id)) {
        return ST_BAD_ARG;
    }
    if (reg_find(reg, id) < 0) {
        return ST_NOT_FOUND;
    }
    reg_remove(reg, id);
    jrn_record(log, "REMOVE", reg);
    printf("OK REMOVE %s %d\n", id, reg_count(reg));
    return ST_OK;
}

StatusCode ops_inspect(const Registry *reg, const PairMap *pairs)
{
    const char *id = pair_get(pairs, "id");
    int index = -1;
    char line[256];
    if (id == NULL || !lex_id(id)) {
        return ST_BAD_ARG;
    }
    index = reg_find(reg, id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    dom_render(&reg->items[index], line, sizeof(line));
    printf("%s\n", line);
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *log, const PairMap *pairs)
{
    int steps = 0;
    int remaining = 0;
    StatusCode code = take_int(pairs, "n", 1, 100000, &steps);
    if (code != ST_OK) {
        return code;
    }
    if (steps > jrn_depth(log)) {
        return ST_RANGE;
    }
    code = jrn_rollback(log, steps, reg, &remaining);
    if (code != ST_OK) {
        return code;
    }
    printf("ROLLBACK n=%d tasks=%d\n", steps, remaining);
    return ST_OK;
}

int ops_add_key_count(void)
{
    return (int)(sizeof(ADD_KEYS) / sizeof(ADD_KEYS[0]));
}

const char *const *ops_add_keys(void)
{
    return ADD_KEYS;
}

const char *const *ops_update_keys(void)
{
    return UPDATE_KEYS;
}

const char *const *ops_id_keys(void)
{
    return ID_KEYS;
}

const char *const *ops_rollback_keys(void)
{
    return ROLLBACK_KEYS;
}
