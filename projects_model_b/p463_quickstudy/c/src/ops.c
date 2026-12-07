#include "common.h"

StatusCode ops_add(OperationEngine *engine, const Summary *summary)
{
    if (reg_contains(&engine->registry, summary->sid)) {
        return ST_DUP;
    }
    if (!jrn_push(&engine->journal, "ADD", summary)) {
        return ST_FULL;
    }
    if (!reg_insert(&engine->registry, summary)) {
        return ST_FULL;
    }
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const char *sid,
                      const UpdateSpec *spec)
{
    const Summary *current = reg_find(&engine->registry, sid);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    Summary previous;
    dom_copy_summary(&previous, current);
    if (!jrn_push(&engine->journal, "UPDATE", &previous)) {
        return ST_FULL;
    }
    Summary updated = previous;
    if (spec->has_title) {
        snprintf(updated.title, sizeof(updated.title), "%s", spec->title);
    }
    if (spec->has_category) {
        snprintf(updated.category, sizeof(updated.category), "%s", spec->category);
    }
    if (spec->has_pages) {
        updated.pages = spec->pages;
    }
    if (spec->has_rating) {
        updated.rating = spec->rating;
    }
    if (spec->has_minutes) {
        updated.minutes = spec->minutes;
    }
    reg_insert(&engine->registry, &updated);
    engine->registry.updates++;
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const char *sid)
{
    const Summary *current = reg_find(&engine->registry, sid);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    Summary snapshot;
    dom_copy_summary(&snapshot, current);
    if (!jrn_push(&engine->journal, "REMOVE", &snapshot)) {
        return ST_FULL;
    }
    reg_remove(&engine->registry, sid);
    return ST_OK;
}

RollbackResult ops_rollback(OperationEngine *engine)
{
    RollbackResult result;
    JournalEntry entry;
    memset(&result, 0, sizeof(result));
    if (!jrn_pop(&engine->journal, &entry)) {
        result.status = ST_EMPTY;
        return result;
    }
    snprintf(result.sid, sizeof(result.sid), "%s", entry.snapshot.sid);
    snprintf(result.op, sizeof(result.op), "%s", entry.op);
    result.status = ST_OK;
    if (strcmp(entry.op, "ADD") == 0) {
        if (!reg_remove(&engine->registry, result.sid)) {
            result.status = ST_NOT_FOUND;
        }
    } else if (strcmp(entry.op, "UPDATE") == 0) {
        if (reg_find(&engine->registry, result.sid) == NULL) {
            result.status = ST_NOT_FOUND;
        } else {
            reg_insert(&engine->registry, &entry.snapshot);
        }
    } else {
        if (reg_contains(&engine->registry, result.sid)) {
            result.status = ST_DUP;
        } else {
            reg_insert(&engine->registry, &entry.snapshot);
        }
    }
    return result;
}
