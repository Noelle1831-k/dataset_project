#include "common.h"

static const char *const REGISTER_FIELDS[] = {
    "id", "title", "artist", "genre", "bpm", "theme", "lyrics"
};
static const int REGISTER_COUNT = 7;

StatusCode ops_register(Operations *ops, const FieldMap *map, char *out, size_t cap) {
    StatusCode status = lex_reject_unknown(map, REGISTER_FIELDS, REGISTER_COUNT);
    if (status != ST_OK) return status;
    Song song;
    status = dom_build(map, &song, NULL);
    if (status != ST_OK) return status;
    if (reg_has(ops->registry, song.sid)) return ST_DUPLICATE;
    if (reg_full(ops->registry)) return ST_LIMIT;
    jrn_record(ops->journal, NULL, song.sid);
    reg_put(ops->registry, &song);
    snprintf(out, cap, "OK REGISTER id=%s", song.sid);
    return ST_OK;
}

StatusCode ops_update(Operations *ops, const FieldMap *map, char *out, size_t cap) {
    StatusCode status = lex_reject_unknown(map, REGISTER_FIELDS, REGISTER_COUNT);
    if (status != ST_OK) return status;
    char sid[MAX_ID_LEN + 1];
    status = lex_text_arg(map, "id", true, MAX_ID_LEN, sid, sizeof(sid));
    if (status != ST_OK) return status;
    if (map->count == 1) return ST_BAD_ARG;
    const Song *old = reg_get(ops->registry, sid);
    if (old == NULL) return ST_NOT_FOUND;
    Song song;
    status = dom_build(map, &song, old);
    if (status != ST_OK) return status;
    jrn_record(ops->journal, old, sid);
    reg_put(ops->registry, &song);
    snprintf(out, cap, "OK UPDATE id=%s", sid);
    return ST_OK;
}

StatusCode ops_remove(Operations *ops, const FieldMap *map, char *out, size_t cap) {
    const char *allowed[] = {"id"};
    StatusCode status = lex_reject_unknown(map, allowed, 1);
    if (status != ST_OK) return status;
    char sid[MAX_ID_LEN + 1];
    status = lex_text_arg(map, "id", true, MAX_ID_LEN, sid, sizeof(sid));
    if (status != ST_OK) return status;
    const Song *old = reg_get(ops->registry, sid);
    if (old == NULL) return ST_NOT_FOUND;
    jrn_record(ops->journal, old, sid);
    reg_remove(ops->registry, sid);
    snprintf(out, cap, "OK REMOVE id=%s", sid);
    return ST_OK;
}

StatusCode ops_rollback(Operations *ops, const FieldMap *map, char *out, size_t cap) {
    const char *allowed[] = {"steps"};
    StatusCode status = lex_reject_unknown(map, allowed, 1);
    if (status != ST_OK) return status;
    int64_t steps = 0;
    status = lex_int_arg(map, "steps", 1, 64, true, 0, &steps);
    if (status != ST_OK) return status;
    int restored = 0;
    int remaining = 0;
    status = jrn_rollback(ops->journal, ops->registry, (int)steps, &restored, &remaining);
    if (status != ST_OK) return status;
    snprintf(out, cap, "OK ROLLBACK restored=%d remaining=%d", restored, remaining);
    return ST_OK;
}
