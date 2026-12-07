#include "common.h"

void ops_init(OpsEngine *ops, Registry *registry, Journal *journal) {
    ops->registry = registry;
    ops->journal = journal;
}

static void set_error(char *out, size_t cap, const char *code) {
    snprintf(out, cap, "ERR %s", code);
}

void ops_define(OpsEngine *ops, const LexFields *fields, char *out, size_t cap) {
    static const char *const required[] = {"id", "name", "root", "octaves"};
    if (!lex_require_keys(fields, required, 4, NULL, 0)) {
        set_error(out, cap, "BAD_ARGS");
        return;
    }
    const char *sid = lex_field(fields, "id");
    const char *name = lex_field(fields, "name");
    if (!lex_valid_token(sid, 16, "") || !lex_valid_token(name, 24, "")) {
        set_error(out, cap, "BAD_VALUE");
        return;
    }
    int64_t root = 0;
    int64_t octaves = 0;
    if (!lex_bounded(lex_field(fields, "root"), 0, 127, &root)
        || !lex_bounded(lex_field(fields, "octaves"), 1, 8, &octaves)) {
        set_error(out, cap, "BAD_VALUE");
        return;
    }
    if (reg_has(ops->registry, sid)) {
        snprintf(out, cap, "ERR DUPLICATE id=%s", sid);
        return;
    }
    DomScale scale;
    if (dom_make_scale(sid, name, (int)root, (int)octaves, &scale) != ST_OK
        || !reg_add(ops->registry, &scale)) {
        set_error(out, cap, "BAD_VALUE");
        return;
    }
    snprintf(out, cap, "OK DEFINE id=%s name=%s root=%" PRId64 " octaves=%" PRId64,
             sid, name, root, octaves);
}

void ops_add(OpsEngine *ops, const LexFields *fields, char *out, size_t cap) {
    static const char *const required[] = {"id", "pitch"};
    static const char *const optional[] = {"label"};
    if (!lex_require_keys(fields, required, 2, optional, 1)) {
        set_error(out, cap, "BAD_ARGS");
        return;
    }
    const char *sid = lex_field(fields, "id");
    int64_t pitch = 0;
    if (!lex_valid_token(sid, 16, "") || !lex_bounded(lex_field(fields, "pitch"), 0, 127, &pitch)) {
        set_error(out, cap, "BAD_VALUE");
        return;
    }
    DomScale *scale = reg_get(ops->registry, sid);
    if (scale == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND id=%s", sid);
        return;
    }
    const char *label = lex_field(fields, "label");
    if (label != NULL && !lex_valid_token(label, 8, "#")) {
        set_error(out, cap, "BAD_VALUE");
        return;
    }
    char resolved[9];
    if (label == NULL) {
        strncpy(resolved, dom_note_label((int)pitch), 8);
        resolved[8] = '\0';
    } else {
        strncpy(resolved, label, 8);
        resolved[8] = '\0';
    }
    if (dom_find_pitch(scale, (int)pitch) >= 0) {
        snprintf(out, cap, "ERR DUPLICATE id=%s pitch=%" PRId64, sid, pitch);
        return;
    }
    if (!dom_can_add(scale, (int)pitch)) {
        set_error(out, cap, "BAD_VALUE");
        return;
    }
    DomSnapshot snapshot;
    dom_snapshot(scale, &snapshot);
    jrn_record(ops->journal, sid, &snapshot);
    dom_insert_pitch(scale, (int)pitch, resolved);
    snprintf(out, cap, "OK ADD id=%s pitch=%" PRId64 " label=%s count=%d",
             sid, pitch, resolved, scale->count);
}

void ops_remove(OpsEngine *ops, const LexFields *fields, char *out, size_t cap) {
    static const char *const required[] = {"id", "pitch"};
    if (!lex_require_keys(fields, required, 2, NULL, 0)) {
        set_error(out, cap, "BAD_ARGS");
        return;
    }
    const char *sid = lex_field(fields, "id");
    int64_t pitch = 0;
    if (!lex_valid_token(sid, 16, "") || !lex_bounded(lex_field(fields, "pitch"), 0, 127, &pitch)) {
        set_error(out, cap, "BAD_VALUE");
        return;
    }
    DomScale *scale = reg_get(ops->registry, sid);
    if (scale == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND id=%s", sid);
        return;
    }
    if (dom_find_pitch(scale, (int)pitch) < 0) {
        snprintf(out, cap, "ERR NOT_FOUND id=%s pitch=%" PRId64, sid, pitch);
        return;
    }
    DomSnapshot snapshot;
    dom_snapshot(scale, &snapshot);
    jrn_record(ops->journal, sid, &snapshot);
    dom_remove_pitch(scale, (int)pitch);
    snprintf(out, cap, "OK REMOVE id=%s pitch=%" PRId64 " count=%d",
             sid, pitch, scale->count);
}

void ops_rollback(OpsEngine *ops, const LexFields *fields, char *out, size_t cap) {
    static const char *const required[] = {"id"};
    if (!lex_require_keys(fields, required, 1, NULL, 0)) {
        set_error(out, cap, "BAD_ARGS");
        return;
    }
    const char *sid = lex_field(fields, "id");
    if (!lex_valid_token(sid, 16, "")) {
        set_error(out, cap, "BAD_VALUE");
        return;
    }
    DomScale *scale = reg_get(ops->registry, sid);
    if (scale == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND id=%s", sid);
        return;
    }
    int count = jrn_rollback(ops->journal, scale);
    if (count < 0) {
        snprintf(out, cap, "ERR EMPTY id=%s", sid);
        return;
    }
    snprintf(out, cap, "OK ROLLBACK id=%s count=%d", sid, count);
}
