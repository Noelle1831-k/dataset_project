#include "common.h"

static const char *field_id(const FieldSet *fields) {
    const Field *field = fld_get_const(fields, "id");
    return field == NULL || field->value[0] == '\0' ? NULL : field->value;
}

void ops_register(OperationEngine *engine, const FieldSet *fields, char *out, size_t cap) {
    Book book;
    const char *error = dom_build_book(fields, &book);
    if (error != NULL) {
        snprintf(out, cap, "%s", error);
        return;
    }
    if (reg_contains(engine->registry, book.id)) {
        snprintf(out, cap, "ERR DUP_ID");
        return;
    }
    jrn_record(engine->journal, book.id, false, NULL);
    if (!reg_add(engine->registry, &book)) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    ++engine->mutations;
    snprintf(out, cap, "OK REGISTERED %s", book.id);
}

void ops_update(OperationEngine *engine, const FieldSet *fields, char *out, size_t cap) {
    const char *id = field_id(fields);
    Book snapshot;
    Book changed;
    Book *target;
    const char *error;
    if (id == NULL) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    target = reg_find(engine->registry, id);
    if (target == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND");
        return;
    }
    snapshot = *target;
    error = dom_build_update(&snapshot, fields, &changed);
    if (error != NULL) {
        snprintf(out, cap, "%s", error);
        return;
    }
    jrn_record(engine->journal, id, true, &snapshot);
    *target = changed;
    ++engine->mutations;
    snprintf(out, cap, "OK UPDATED %s", id);
}

void ops_remove(OperationEngine *engine, const FieldSet *fields, char *out, size_t cap) {
    const char *id = field_id(fields);
    Book *target;
    Book snapshot;
    if (id == NULL) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    target = reg_find(engine->registry, id);
    if (target == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND");
        return;
    }
    snapshot = *target;
    jrn_record(engine->journal, id, true, &snapshot);
    reg_remove(engine->registry, id);
    ++engine->mutations;
    snprintf(out, cap, "OK REMOVED %s", id);
}

Counters ops_counters(OperationEngine *engine) {
    Counters counters;
    counters.books = (int64_t)reg_count(engine->registry);
    counters.shelves = (int64_t)reg_distinct_shelves(engine->registry);
    counters.mutations = engine->mutations;
    counters.history = (int64_t)jrn_depth(engine->journal);
    return counters;
}

OperationEngine *ops_create(Registry *registry, Journal *journal) {
    OperationEngine *engine = (OperationEngine *)malloc(sizeof(OperationEngine));
    if (engine == NULL) return NULL;
    engine->registry = registry;
    engine->journal = journal;
    engine->mutations = 0;
    return engine;
}

void ops_free(OperationEngine *engine) {
    free(engine);
}
