#include "common.h"

static int ops_commit(OperationEngine *engine, const Clip *clip) {
    if (!reg_put(&engine->registry, clip)) {
        return -1;
    }
    if (!jrn_commit(&engine->journal, &engine->registry)) {
        return -1;
    }
    return jrn_revision(&engine->journal);
}

void ops_init(OperationEngine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

void ops_free(OperationEngine *engine) {
    reg_free(&engine->registry);
    jrn_free(&engine->journal);
}

int ops_revision(const OperationEngine *engine) {
    return jrn_revision(&engine->journal);
}

int ops_register(OperationEngine *engine, const char *id, const char *source,
                 int64_t start_ms, int64_t end_ms, int priority,
                 int64_t score_bp, char (*lines)[VC_LINE_MAX], int line_cap) {
    Clip clip;
    const StatusCode status = dom_make_clip(
        id, source, start_ms, end_ms, priority, score_bp, &clip
    );
    if (status != ST_OK) {
        snprintf(lines[0], VC_LINE_MAX, "ERR %s", dom_status_code(status));
        return 1;
    }
    if (reg_has(&engine->registry, id)) {
        snprintf(lines[0], VC_LINE_MAX, "ERR EXISTS");
        return 1;
    }
    const int revision = ops_commit(engine, &clip);
    if (revision < 0) {
        snprintf(lines[0], VC_LINE_MAX, "ERR ARG");
        return 1;
    }
    snprintf(lines[0], VC_LINE_MAX,
             "OK REGISTER id=%s rev=%d len=%" PRId64,
             id, revision, dom_length_ms(&clip));
    if (dom_is_long(&clip) && line_cap >= 2) {
        snprintf(lines[1], VC_LINE_MAX,
                 "ALERT LONG_CLIP id=%s len=%" PRId64,
                 id, dom_length_ms(&clip));
        return 2;
    }
    return 1;
}

int ops_update(OperationEngine *engine, const char *id, int64_t start_ms,
               int64_t end_ms, int priority, int64_t score_bp,
               char (*lines)[VC_LINE_MAX], int line_cap) {
    const Clip *existing = reg_get(&engine->registry, id);
    char source[VC_WORD_BUF] = "";
    if (existing != NULL) {
        memcpy(source, existing->source, sizeof(source));
    }
    Clip clip;
    const StatusCode status = dom_make_clip(
        id, source, start_ms, end_ms, priority, score_bp, &clip
    );
    if (status != ST_OK) {
        snprintf(lines[0], VC_LINE_MAX, "ERR %s", dom_status_code(status));
        return 1;
    }
    if (existing == NULL) {
        snprintf(lines[0], VC_LINE_MAX, "ERR NOT_FOUND");
        return 1;
    }
    const int revision = ops_commit(engine, &clip);
    if (revision < 0) {
        snprintf(lines[0], VC_LINE_MAX, "ERR ARG");
        return 1;
    }
    snprintf(lines[0], VC_LINE_MAX,
             "OK UPDATE id=%s rev=%d len=%" PRId64,
             id, revision, dom_length_ms(&clip));
    if (dom_is_long(&clip) && line_cap >= 2) {
        snprintf(lines[1], VC_LINE_MAX,
                 "ALERT LONG_CLIP id=%s len=%" PRId64,
                 id, dom_length_ms(&clip));
        return 2;
    }
    return 1;
}

int ops_remove(OperationEngine *engine, const char *id,
               char (*lines)[VC_LINE_MAX], int line_cap) {
    (void)line_cap;
    if (!reg_remove(&engine->registry, id)) {
        snprintf(lines[0], VC_LINE_MAX, "ERR NOT_FOUND");
        return 1;
    }
    if (!jrn_commit(&engine->journal, &engine->registry)) {
        snprintf(lines[0], VC_LINE_MAX, "ERR ARG");
        return 1;
    }
    snprintf(lines[0], VC_LINE_MAX, "OK REMOVE id=%s rev=%d",
             id, jrn_revision(&engine->journal));
    return 1;
}

int ops_rollback(OperationEngine *engine, int64_t target,
                 char (*lines)[VC_LINE_MAX], int line_cap) {
    (void)line_cap;
    if (!jrn_restore(&engine->journal, target, &engine->registry)) {
        snprintf(lines[0], VC_LINE_MAX, "ERR RANGE");
        return 1;
    }
    snprintf(lines[0], VC_LINE_MAX,
             "OK ROLLBACK rev=%" PRId64 " count=%d",
             target, reg_size(&engine->registry));
    return 1;
}
