#include "common.h"

static const char *const OPS_KEYS[3] = {"flow", "accidents", "quality"};
static const int64_t OPS_HIGH[3] = {1000, 100, 100};

void ops_init(OperationEngine *engine)
{
    reg_init(&engine->reg);
    jrn_init(&engine->journal);
}

void ops_free(OperationEngine *engine)
{
    reg_free(&engine->reg);
    jrn_free(&engine->journal);
}

StatusCode ops_commit(OperationEngine *engine)
{
    Snapshot snap;
    StatusCode status;
    reg_bump(&engine->reg);
    status = reg_snapshot(&engine->reg, &snap);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(&engine->journal, &snap);
    return ST_OK;
}

StatusCode ops_register(OperationEngine *engine, const ParsedLine *parsed,
                        char *out, size_t cap)
{
    static const char *const CLASSES[3] = {"HWY", "ART", "LOC"};
    char sid[25];
    char a[17];
    char b[17];
    char cls[4];
    int64_t length = 0;
    int64_t quality = 0;
    Segment seg;
    StatusCode status;
    status = lex_name(parsed, "id", false, sid, sizeof(sid));
    if (status != ST_OK) {
        return status;
    }
    status = lex_name(parsed, "a", true, a, sizeof(a));
    if (status != ST_OK) {
        return status;
    }
    status = lex_name(parsed, "b", true, b, sizeof(b));
    if (status != ST_OK) {
        return status;
    }
    status = lex_enum(parsed, "class", CLASSES, 3, true, "", cls, sizeof(cls));
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(parsed, "length", 1, 100000, true, 0, &length);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(parsed, "quality", 0, 100, false, 100, &quality);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(&engine->reg, sid) != NULL) {
        return ST_DUPLICATE;
    }
    status = dom_build(sid, a, b, cls, length, quality, &seg);
    if (status != ST_OK) {
        return status;
    }
    status = reg_put(&engine->reg, &seg);
    if (status != ST_OK) {
        return status;
    }
    status = ops_commit(engine);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, cap, "OK REGISTER id=%s count=%d", sid, reg_count(&engine->reg));
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const ParsedLine *parsed,
                      char *out, size_t cap)
{
    char sid[25];
    Segment *seg;
    int64_t vals[3] = {0, 0, 0};
    bool present[3] = {false, false, false};
    int touched = 0;
    int i;
    StatusCode status = lex_name(parsed, "id", false, sid, sizeof(sid));
    if (status != ST_OK) {
        return status;
    }
    seg = reg_find(&engine->reg, sid);
    if (seg == NULL) {
        return ST_NOT_FOUND;
    }
    for (i = 0; i < 3; i++) {
        if (lex_find(parsed, OPS_KEYS[i]) != NULL) {
            present[i] = true;
            touched += 1;
            status = lex_int(parsed, OPS_KEYS[i], 0, OPS_HIGH[i], true, 0, &vals[i]);
            if (status != ST_OK) {
                return status;
            }
        }
    }
    if (touched == 0) {
        return ST_BAD_ARG;
    }
    if (present[0]) {
        seg->flow = vals[0];
    }
    if (present[1]) {
        seg->accidents = vals[1];
    }
    if (present[2]) {
        seg->quality = vals[2];
    }
    status = ops_commit(engine);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, cap,
             "OK UPDATE id=%s flow=%" PRId64 " accidents=%" PRId64
             " quality=%" PRId64 " rev=%" PRId64,
             sid, seg->flow, seg->accidents, seg->quality, engine->reg.rev);
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const ParsedLine *parsed,
                      char *out, size_t cap)
{
    char sid[25];
    StatusCode status = lex_name(parsed, "id", false, sid, sizeof(sid));
    if (status != ST_OK) {
        return status;
    }
    if (!reg_drop(&engine->reg, sid)) {
        return ST_NOT_FOUND;
    }
    status = ops_commit(engine);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, cap, "OK REMOVE id=%s count=%d rev=%" PRId64,
             sid, reg_count(&engine->reg), engine->reg.rev);
    return ST_OK;
}

StatusCode ops_inspect(OperationEngine *engine, const ParsedLine *parsed,
                       char *out, size_t cap)
{
    char sid[25];
    Segment *seg;
    StatusCode status = lex_name(parsed, "id", false, sid, sizeof(sid));
    if (status != ST_OK) {
        return status;
    }
    seg = reg_find(&engine->reg, sid);
    if (seg == NULL) {
        return ST_NOT_FOUND;
    }
    dom_render(seg, out, cap);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const ParsedLine *parsed,
                        char *out, size_t cap)
{
    int64_t steps = 0;
    Snapshot *snap;
    StatusCode status = lex_int(parsed, "steps", 1, 50, false, 1, &steps);
    if (status != ST_OK) {
        return status;
    }
    if (!jrn_can_rewind(&engine->journal, steps)) {
        return ST_EMPTY;
    }
    snap = jrn_rewind(&engine->journal, steps);
    reg_restore(&engine->reg, snap);
    snprintf(out, cap, "OK ROLLBACK steps=%" PRId64 " depth=%" PRId64
             " count=%d rev=%" PRId64,
             steps, jrn_depth(&engine->journal), reg_count(&engine->reg),
             engine->reg.rev);
    return ST_OK;
}
