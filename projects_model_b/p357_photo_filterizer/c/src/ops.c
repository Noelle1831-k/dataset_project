#include "common.h"

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

bool ops_load(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap, Status *status) {
    const char *required[] = {"id", "pixels"};
    if (!lex_require_keys(line, required, 2, NULL, 0, status)) {
        return false;
    }
    const char *photo_id = lex_field(line, "id");
    if (!lex_decode_id(photo_id, status)) {
        return false;
    }
    int64_t pixels = 0;
    if (!lex_decode_int(lex_field(line, "pixels"), 1, 1000000, &pixels, status)) {
        return false;
    }
    Photo photo;
    if (!dom_build_photo(&photo, photo_id, pixels, status)) {
        return false;
    }
    if (!reg_add(engine->registry, &photo, status)) {
        return false;
    }
    snprintf(out, cap, "OK LOAD id=%s pixels=%" PRId64 " filter=none intensity=0", photo_id, pixels);
    return true;
}

bool ops_apply(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap, Status *status) {
    const char *required[] = {"id", "filter", "intensity"};
    if (!lex_require_keys(line, required, 3, NULL, 0, status)) {
        return false;
    }
    if (!lex_decode_id(lex_field(line, "id"), status)) {
        return false;
    }
    Photo *photo = reg_require(engine->registry, lex_field(line, "id"), status);
    if (photo == NULL) {
        return false;
    }
    const char *filter_name = lex_field(line, "filter");
    if (!dom_decode_filter(filter_name, status)) {
        return false;
    }
    int64_t intensity = 0;
    if (!lex_decode_int(lex_field(line, "intensity"), 0, 100, &intensity, status)) {
        return false;
    }
    if (!dom_validate_apply(photo, filter_name, intensity, status)) {
        return false;
    }
    Snapshot snapshot = dom_snapshot(photo);
    if (!jrn_push(engine->journal, photo->photo_id, &snapshot, status)) {
        return false;
    }
    bool alert = dom_apply_edit(photo, filter_name, intensity);
    reg_mark_edit(engine->registry);
    snprintf(out, cap, "OK APPLY id=%s filter=%s intensity=%" PRId64 " revision=%" PRId64 "%s",
             photo->photo_id, filter_name, intensity, photo->revisions,
             alert ? " alert=high" : "");
    return true;
}

bool ops_update(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap, Status *status) {
    const char *required[] = {"id", "intensity"};
    if (!lex_require_keys(line, required, 2, NULL, 0, status)) {
        return false;
    }
    if (!lex_decode_id(lex_field(line, "id"), status)) {
        return false;
    }
    Photo *photo = reg_require(engine->registry, lex_field(line, "id"), status);
    if (photo == NULL) {
        return false;
    }
    int64_t intensity = 0;
    if (!lex_decode_int(lex_field(line, "intensity"), 0, 100, &intensity, status)) {
        return false;
    }
    if (!dom_validate_update(photo, intensity, status)) {
        return false;
    }
    Snapshot snapshot = dom_snapshot(photo);
    if (!jrn_push(engine->journal, photo->photo_id, &snapshot, status)) {
        return false;
    }
    bool alert = dom_apply_edit(photo, photo->filter_name, intensity);
    reg_mark_edit(engine->registry);
    snprintf(out, cap, "OK UPDATE id=%s filter=%s intensity=%" PRId64 " revision=%" PRId64 "%s",
             photo->photo_id, photo->filter_name, intensity, photo->revisions,
             alert ? " alert=high" : "");
    return true;
}

bool ops_rollback(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap, Status *status) {
    const char *required[] = {"id"};
    if (!lex_require_keys(line, required, 1, NULL, 0, status)) {
        return false;
    }
    if (!lex_decode_id(lex_field(line, "id"), status)) {
        return false;
    }
    Photo *photo = reg_require(engine->registry, lex_field(line, "id"), status);
    if (photo == NULL) {
        return false;
    }
    Snapshot snapshot;
    if (!jrn_pop(engine->journal, photo->photo_id, &snapshot)) {
        st_set(status, ST_NOT_FOUND, "NO_HISTORY");
        return false;
    }
    dom_restore(photo, &snapshot);
    reg_mark_rollback(engine->registry);
    snprintf(out, cap, "OK ROLLBACK id=%s filter=%s intensity=%" PRId64 " revision=%" PRId64,
             photo->photo_id, photo->filter_name, photo->intensity, photo->revisions);
    return true;
}

bool ops_inspect(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap, Status *status) {
    const char *required[] = {"id"};
    if (!lex_require_keys(line, required, 1, NULL, 0, status)) {
        return false;
    }
    if (!lex_decode_id(lex_field(line, "id"), status)) {
        return false;
    }
    Photo *photo = reg_require(engine->registry, lex_field(line, "id"), status);
    if (photo == NULL) {
        return false;
    }
    snprintf(out, cap, "INSPECT id=%s pixels=%" PRId64 " filter=%s intensity=%" PRId64
             " revisions=%" PRId64 " score=%" PRId64,
             photo->photo_id, photo->pixels, photo->filter_name, photo->intensity,
             photo->revisions, dom_score(photo));
    return true;
}
