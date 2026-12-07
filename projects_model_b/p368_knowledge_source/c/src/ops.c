#include "common.h"

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

static StatusCode ops_record(OperationEngine *engine, Snapshot *snapshot) {
    StatusCode status = reg_snapshot(engine->registry, snapshot);
    if (status != ST_OK) {
        snap_free(snapshot);
        return status;
    }
    status = jrn_record(engine->journal, snapshot);
    if (status != ST_OK) {
        snap_free(snapshot);
        return status;
    }
    return ST_OK;
}

StatusCode ops_register(OperationEngine *engine, const char *id, const char *title,
                        const char *category, int64_t pages, int64_t quality, int64_t *version) {
    DomSource source;
    Snapshot snapshot;
    StatusCode status = ST_OK;
    if (reg_find(engine->registry, id) != NULL) {
        return ST_DUPLICATE;
    }
    status = dom_make_source(id, title, category, pages, quality, &source);
    if (status != ST_OK) {
        return status;
    }
    status = ops_record(engine, &snapshot);
    if (status != ST_OK) {
        dom_source_free(&source);
        return status;
    }
    status = reg_add(engine->registry, &source);
    dom_source_free(&source);
    if (status != ST_OK) {
        return status;
    }
    *version = reg_bump(engine->registry);
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const char *id, const char *field, const char *raw,
                      int64_t *version) {
    DomSource *source = reg_find(engine->registry, id);
    DomSource candidate;
    Snapshot snapshot;
    StatusCode status = ST_OK;
    if (source == NULL) {
        return ST_NOT_FOUND;
    }
    status = dom_clone_source(source, &candidate);
    if (status != ST_OK) {
        return status;
    }
    status = dom_apply_update(&candidate, field, raw);
    if (status != ST_OK) {
        dom_source_free(&candidate);
        return status;
    }
    status = ops_record(engine, &snapshot);
    if (status != ST_OK) {
        dom_source_free(&candidate);
        return status;
    }
    status = reg_replace(engine->registry, &candidate);
    dom_source_free(&candidate);
    if (status != ST_OK) {
        return status;
    }
    *version = reg_bump(engine->registry);
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const char *id, int64_t *version) {
    Snapshot snapshot;
    StatusCode status = ST_OK;
    if (reg_find(engine->registry, id) == NULL) {
        return ST_NOT_FOUND;
    }
    status = ops_record(engine, &snapshot);
    if (status != ST_OK) {
        return status;
    }
    if (!reg_remove(engine->registry, id)) {
        return ST_NOT_FOUND;
    }
    *version = reg_bump(engine->registry);
    return ST_OK;
}

StatusCode ops_highlight(OperationEngine *engine, const char *id, int64_t start, int64_t end,
                         HighlightResult *out) {
    DomSource *source = reg_find(engine->registry, id);
    DomSource candidate;
    Snapshot snapshot;
    StatusCode status = ST_OK;
    if (source == NULL) {
        return ST_NOT_FOUND;
    }
    if (start < 0 || end > source->pages || start >= end) {
        return ST_DOMAIN;
    }
    status = dom_clone_source(source, &candidate);
    if (status != ST_OK) {
        return status;
    }
    status = dom_merge_span(&candidate, start, end);
    if (status != ST_OK) {
        dom_source_free(&candidate);
        return status;
    }
    status = ops_record(engine, &snapshot);
    if (status != ST_OK) {
        dom_source_free(&candidate);
        return status;
    }
    status = reg_replace(engine->registry, &candidate);
    if (status == ST_OK) {
        out->span_count = candidate.span_count;
        out->coverage_bp = dom_coverage_bp(&candidate);
    }
    dom_source_free(&candidate);
    if (status != ST_OK) {
        return status;
    }
    reg_bump(engine->registry);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, int64_t steps, RollbackResult *out) {
    Snapshot target;
    if (!jrn_restore(engine->journal, steps, &target)) {
        return ST_ROLLBACK_RANGE;
    }
    reg_restore(engine->registry, &target);
    snap_free(&target);
    out->version = engine->registry->version;
    out->count = engine->registry->count;
    return ST_OK;
}
