#include "common.h"

static bool ops_fail(char *out, size_t cap, const char *code) {
    snprintf(out, cap, "ERR %s", code);
    return false;
}

void ops_init(Engine *engine) {
    memset(engine, 0, sizeof(Engine));
    jrn_init(&engine->journal, &engine->registry);
}

void ops_free(Engine *engine) {
    jrn_free(&engine->journal);
    reg_free(&engine->registry);
}

bool ops_load(Engine *engine, const NewTrack *spec, char *out, size_t cap) {
    if (reg_exists(&engine->registry, spec->id)) {
        return ops_fail(out, cap, "EXISTS");
    }
    Track track;
    dom_build(&track, spec->id, spec->key, spec->style_index,
              spec->level, spec->notes, spec->note_count);
    if (!reg_add(&engine->registry, &track)) {
        return ops_fail(out, cap, "STATE");
    }
    const int64_t version = jrn_record(&engine->journal, &engine->registry);
    if (version < 0) {
        return ops_fail(out, cap, "STATE");
    }
    snprintf(out, cap, "OK LOAD id=%s version=%" PRId64 " score=%" PRId64
             " harmony=%d", track.id, version, track.score, track.harmony_count);
    return true;
}

bool ops_harmonize(Engine *engine, const char *id, bool has_level, int64_t level,
                   bool has_style, int style_index, char *out, size_t cap) {
    Track *track = reg_get(&engine->registry, id);
    if (track == NULL) {
        return ops_fail(out, cap, "NOT_FOUND");
    }
    const int64_t next_level = has_level ? level : track->level;
    const int next_style = has_style ? style_index : track->style_index;
    Track updated;
    dom_build(&updated, id, track->key, next_style, next_level,
              track->notes, track->note_count);
    if (!reg_add(&engine->registry, &updated)) {
        return ops_fail(out, cap, "STATE");
    }
    const int64_t version = jrn_record(&engine->journal, &engine->registry);
    snprintf(out, cap, "OK HARMONIZE id=%s version=%" PRId64 " score=%" PRId64
             " harmony=%d", id, version, updated.score, updated.harmony_count);
    return true;
}

bool ops_update(Engine *engine, const char *id, const UpdateSpec *spec,
                char *out, size_t cap) {
    Track *track = reg_get(&engine->registry, id);
    if (track == NULL) {
        return ops_fail(out, cap, "NOT_FOUND");
    }
    const int64_t key = spec->has_key ? spec->key : track->key;
    const int style = spec->has_style ? spec->style_index : track->style_index;
    const int64_t level = spec->has_level ? spec->level : track->level;
    const int64_t *notes = spec->has_notes ? spec->notes : track->notes;
    const int note_count = spec->has_notes ? spec->note_count : track->note_count;
    Track updated;
    dom_build(&updated, id, key, style, level, notes, note_count);
    if (!reg_add(&engine->registry, &updated)) {
        return ops_fail(out, cap, "STATE");
    }
    const int64_t version = jrn_record(&engine->journal, &engine->registry);
    snprintf(out, cap, "OK UPDATE id=%s version=%" PRId64 " score=%" PRId64
             " harmony=%d", id, version, updated.score, updated.harmony_count);
    return true;
}

bool ops_remove(Engine *engine, const char *id, char *out, size_t cap) {
    if (!reg_remove(&engine->registry, id)) {
        return ops_fail(out, cap, "NOT_FOUND");
    }
    const int64_t version = jrn_record(&engine->journal, &engine->registry);
    snprintf(out, cap, "OK REMOVE id=%s version=%" PRId64 " tracks=%zu",
             id, version, engine->registry.count);
    return true;
}

bool ops_rollback(Engine *engine, int64_t version, char *out, size_t cap) {
    if (!jrn_restore(&engine->journal, version, &engine->registry)) {
        return ops_fail(out, cap, "RANGE");
    }
    snprintf(out, cap, "OK ROLLBACK version=%" PRId64 " tracks=%zu",
             version, engine->registry.count);
    return true;
}
