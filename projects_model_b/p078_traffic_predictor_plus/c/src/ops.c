#include "common.h"

static bool has_key(const Pairs *pairs, const char *key)
{
    int i;
    for (i = 0; i < pairs->count; ++i) {
        if (strcmp(pairs->items[i].key, key) == 0) {
            return true;
        }
    }
    return false;
}

static bool requires_alert(const Segment *segment)
{
    return segment->status == 1 || dom_congestion_bps(segment, 1) >= 8500;
}

static void add_mutation_lines(Response *response, const char *verb,
                               const Segment *segment)
{
    char line[MAX_LINE];
    snprintf(line, sizeof(line), "OK %s id=%s", verb, segment->sid);
    resp_add(response, line);
    if (requires_alert(segment)) {
        snprintf(line, sizeof(line), "ALERT id=%s congestion_bps=%" PRId64,
                 segment->sid, dom_congestion_bps(segment, 1));
        resp_add(response, line);
    }
}

StatusCode ops_register(OpsContext *engine, const Pairs *pairs, Response *response)
{
    static const char *const allowed[] = {
        "id", "from", "to", "length", "speed", "capacity", "volume",
        "incidents", "status"
    };
    StatusCode status;
    char sid[MAX_ID_LEN + 1];
    char origin[MAX_ID_LEN + 1];
    char dest[MAX_ID_LEN + 1];
    int64_t length;
    int64_t speed;
    int64_t capacity;
    int64_t volume;
    int64_t incidents;
    int64_t mode;
    Segment segment;
    response->count = 0;
    status = lex_reject_extra(pairs, allowed, 9);
    if (status != ST_OK) {
        return status;
    }
    status = lex_id(pairs, "id", true, "", sid);
    if (status != ST_OK) {
        return status;
    }
    status = lex_id(pairs, "from", true, "", origin);
    if (status != ST_OK) {
        return status;
    }
    status = lex_id(pairs, "to", true, "", dest);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(pairs, "length", 1, 200000, true, 0, &length);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(pairs, "speed", 1, 200, true, 0, &speed);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(pairs, "capacity", 1, 100000, true, 0, &capacity);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(pairs, "volume", 0, 100000, false, 0, &volume);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(pairs, "incidents", 0, 10, false, 0, &incidents);
    if (status != ST_OK) {
        return status;
    }
    status = lex_status(pairs, 0, &mode);
    if (status != ST_OK) {
        return status;
    }
    if (jrn_full(engine->jrn)) {
        return ST_STATE;
    }
    dom_build_segment(&segment, sid, origin, dest, length, speed, capacity,
                      volume, incidents, mode, reg_allocate_seq(engine->reg));
    if (!dom_invariant(&segment)) {
        return ST_STATE;
    }
    status = reg_add(engine->reg, &segment);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(engine->jrn, "REGISTER", sid, NULL, &segment);
    add_mutation_lines(response, "REGISTER", &segment);
    return ST_OK;
}

StatusCode ops_update(OpsContext *engine, const Pairs *pairs, Response *response)
{
    static const char *const allowed[] = {
        "id", "from", "to", "length", "speed", "capacity", "volume",
        "incidents", "status"
    };
    static const char *const editable[] = {
        "from", "to", "length", "speed", "capacity", "volume", "incidents", "status"
    };
    StatusCode status;
    char sid[MAX_ID_LEN + 1];
    char origin[MAX_ID_LEN + 1];
    char dest[MAX_ID_LEN + 1];
    int64_t length;
    int64_t speed;
    int64_t capacity;
    int64_t volume;
    int64_t incidents;
    int64_t mode;
    bool changing = false;
    Segment *found;
    Segment before;
    Segment after;
    int i;
    response->count = 0;
    status = lex_reject_extra(pairs, allowed, 9);
    if (status != ST_OK) {
        return status;
    }
    status = lex_id(pairs, "id", true, "", sid);
    if (status != ST_OK) {
        return status;
    }
    for (i = 0; i < 8; ++i) {
        if (has_key(pairs, editable[i])) {
            changing = true;
        }
    }
    if (!changing) {
        return ST_SYNTAX;
    }
    status = reg_get(engine->reg, sid, &found);
    if (status != ST_OK) {
        return status;
    }
    before = *found;
    after = before;
    status = lex_id(pairs, "from", false, before.origin, origin);
    if (status != ST_OK) {
        return status;
    }
    status = lex_id(pairs, "to", false, before.dest, dest);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(pairs, "length", 1, 200000, false, before.length_m, &length);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(pairs, "speed", 1, 200, false, before.speed_kph, &speed);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(pairs, "capacity", 1, 100000, false, before.capacity_vph, &capacity);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(pairs, "volume", 0, 100000, false, before.volume_vph, &volume);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(pairs, "incidents", 0, 10, false, before.incidents, &incidents);
    if (status != ST_OK) {
        return status;
    }
    status = lex_status(pairs, before.status, &mode);
    if (status != ST_OK) {
        return status;
    }
    snprintf(after.origin, MAX_ID_LEN + 1, "%s", origin);
    snprintf(after.dest, MAX_ID_LEN + 1, "%s", dest);
    after.length_m = length;
    after.speed_kph = speed;
    after.capacity_vph = capacity;
    after.volume_vph = volume;
    after.incidents = incidents;
    after.status = mode;
    if (!dom_invariant(&after)) {
        return ST_STATE;
    }
    if (jrn_full(engine->jrn)) {
        return ST_STATE;
    }
    reg_restore(engine->reg, &after);
    jrn_record(engine->jrn, "UPDATE", sid, &before, &after);
    add_mutation_lines(response, "UPDATE", &after);
    return ST_OK;
}

StatusCode ops_remove(OpsContext *engine, const Pairs *pairs, Response *response)
{
    static const char *const allowed[] = {"id"};
    StatusCode status;
    char sid[MAX_ID_LEN + 1];
    Segment *found;
    Segment before;
    char line[MAX_LINE];
    response->count = 0;
    status = lex_reject_extra(pairs, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_id(pairs, "id", true, "", sid);
    if (status != ST_OK) {
        return status;
    }
    status = reg_get(engine->reg, sid, &found);
    if (status != ST_OK) {
        return status;
    }
    if (jrn_full(engine->jrn)) {
        return ST_STATE;
    }
    before = *found;
    reg_drop(engine->reg, sid);
    jrn_record(engine->jrn, "REMOVE", sid, &before, NULL);
    snprintf(line, sizeof(line), "OK REMOVE id=%s", sid);
    resp_add(response, line);
    return ST_OK;
}

StatusCode ops_rollback(OpsContext *engine, const Pairs *pairs, Response *response)
{
    static const char *const allowed[] = {"n"};
    StatusCode status;
    int64_t count;
    int64_t reverted;
    char line[MAX_LINE];
    response->count = 0;
    status = lex_reject_extra(pairs, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(pairs, "n", 1, 100, false, 1, &count);
    if (status != ST_OK) {
        return status;
    }
    if (jrn_empty(engine->jrn)) {
        return ST_EMPTY;
    }
    reverted = jrn_rollback(engine->jrn, engine->reg, count);
    snprintf(line, sizeof(line), "OK ROLLBACK reverted=%" PRId64 " remaining=%d",
             reverted, jrn_size(engine->jrn));
    resp_add(response, line);
    return ST_OK;
}
