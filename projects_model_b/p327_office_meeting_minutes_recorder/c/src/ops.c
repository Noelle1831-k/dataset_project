#include "common.h"

static bool key_in_list(const char *key, const char *const *list, size_t count)
{
    size_t index;
    for (index = 0; index < count; ++index) {
        if (strcmp(key, list[index]) == 0) {
            return true;
        }
    }
    return false;
}

static StatusCode check_schema(const Args *args, const char *const *required,
                               size_t required_count, const char *const *optional,
                               size_t optional_count)
{
    int index;
    size_t need;
    for (index = 0; index < args->count; ++index) {
        if (!key_in_list(args->items[index].key, required, required_count) &&
            !key_in_list(args->items[index].key, optional, optional_count)) {
            return ST_BAD_ARG;
        }
    }
    for (need = 0; need < required_count; ++need) {
        if (!args_has(args, required[need])) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode ops_register(OperationEngine *engine, const Args *args, char *out, size_t capacity)
{
    static const char *required[] = {
        "id", "title", "dept", "date", "duration", "attendees"
    };
    static const char *optional[] = {"owner", "actions", "decisions"};
    const char *record_id = NULL;
    Record record;
    StatusCode status;
    status = check_schema(args, required, 6, optional, 3);
    if (status != ST_OK) {
        return status;
    }
    status = lex_valid_name(args_get(args, "id"), 16, &record_id);
    if (status != ST_OK) {
        return status;
    }
    if (reg_contains(&engine->registry, record_id)) {
        return ST_DUPLICATE;
    }
    status = dom_build_record(args, &record);
    if (status != ST_OK) {
        return status;
    }
    if (engine->registry.count >= MAX_RECORDS || !jrn_record(&engine->journal, record.id, NULL)) {
        return ST_RANGE;
    }
    status = reg_put(&engine->registry, &record);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, capacity, "OK REGISTER id=%s version=%" PRId64, record.id, record.version);
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const Args *args, char *out, size_t capacity)
{
    static const char *required[] = {"id"};
    static const char *optional[] = {
        "title", "dept", "owner", "date", "duration", "attendees",
        "actions", "decisions", "status"
    };
    const char *record_id = NULL;
    Record *found;
    Record before;
    Record amended;
    Args payload;
    StatusCode status;
    status = check_schema(args, required, 1, optional, 9);
    if (status != ST_OK) {
        return status;
    }
    status = lex_valid_name(args_get(args, "id"), 16, &record_id);
    if (status != ST_OK) {
        return status;
    }
    found = reg_find(&engine->registry, record_id);
    if (found == NULL) {
        return ST_NOTFOUND;
    }
    before = *found;
    payload.count = 0;
    for (int index = 0; index < args->count; ++index) {
        if (strcmp(args->items[index].key, "id") != 0) {
            payload.items[payload.count] = args->items[index];
            payload.count += 1;
        }
    }
    status = dom_apply_update(&before, &payload, &amended);
    if (status != ST_OK) {
        return status;
    }
    if (!jrn_record(&engine->journal, before.id, &before)) {
        return ST_RANGE;
    }
    status = reg_put(&engine->registry, &amended);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, capacity, "OK UPDATE id=%s version=%" PRId64, amended.id, amended.version);
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const Args *args, char *out, size_t capacity)
{
    static const char *required[] = {"id"};
    const char *record_id = NULL;
    Record *found;
    Record before;
    StatusCode status;
    status = check_schema(args, required, 1, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    status = lex_valid_name(args_get(args, "id"), 16, &record_id);
    if (status != ST_OK) {
        return status;
    }
    found = reg_find(&engine->registry, record_id);
    if (found == NULL) {
        return ST_NOTFOUND;
    }
    before = *found;
    if (!jrn_record(&engine->journal, before.id, &before)) {
        return ST_RANGE;
    }
    reg_erase(&engine->registry, before.id);
    snprintf(out, capacity, "OK REMOVE id=%s", before.id);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const Args *args, char *out, size_t capacity)
{
    static const char *required[] = {"id"};
    static const char *optional[] = {"steps"};
    const char *record_id = NULL;
    int steps = 1;
    int taken_count;
    Snapshot taken[10];
    bool exists = false;
    int64_t version = 0;
    StatusCode status;
    status = check_schema(args, required, 1, optional, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_valid_name(args_get(args, "id"), 16, &record_id);
    if (status != ST_OK) {
        return status;
    }
    if (args_has(args, "steps")) {
        int64_t parsed;
        status = lex_parse_int(args_get(args, "steps"), 1, 10, &parsed);
        if (status != ST_OK) {
            return status;
        }
        steps = (int)parsed;
    }
    if (steps > jrn_depth(&engine->journal, record_id)) {
        return ST_EMPTY;
    }
    taken_count = jrn_consume(&engine->journal, record_id, steps, taken);
    if (taken_count != steps) {
        return ST_EMPTY;
    }
    for (int index = 0; index < taken_count; ++index) {
        if (taken[index].exists) {
            status = reg_put(&engine->registry, &taken[index].record);
            if (status != ST_OK) {
                return status;
            }
            exists = true;
            version = taken[index].record.version;
        } else {
            reg_erase(&engine->registry, record_id);
            exists = false;
            version = 0;
        }
    }
    if (!exists) {
        snprintf(out, capacity, "OK ROLLBACK id=%s state=absent version=0", record_id);
    } else {
        snprintf(out, capacity, "OK ROLLBACK id=%s version=%" PRId64, record_id, version);
    }
    return ST_OK;
}

StatusCode ops_inspect(OperationEngine *engine, const Args *args, char *out, size_t capacity)
{
    static const char *required[] = {"id"};
    const char *record_id = NULL;
    Record *found;
    char detail[MAX_LINE_OUT];
    StatusCode status;
    status = check_schema(args, required, 1, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    status = lex_valid_name(args_get(args, "id"), 16, &record_id);
    if (status != ST_OK) {
        return status;
    }
    found = reg_find(&engine->registry, record_id);
    if (found == NULL) {
        return ST_NOTFOUND;
    }
    dom_format_detail(found, detail, sizeof(detail));
    snprintf(out, capacity, "OK INSPECT %s journal=%d", detail,
             jrn_depth(&engine->journal, record_id));
    return ST_OK;
}
