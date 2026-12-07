#include "common.h"

void ops_init(Engine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

void ops_add(Engine *engine, const ArgList *args, Outcome *out) {
    Event event;
    if (dom_build(args, &event) != ST_OK) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    if (reg_contains(&engine->registry, event.id)) {
        out_error(out, ST_EXISTS);
        return;
    }
    jrn_record(&engine->journal, &engine->registry);
    if (!reg_add(&engine->registry, &event)) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    char fields[LINE_CAP];
    dom_fields(&event, fields, sizeof fields);
    char line[LINE_CAP];
    snprintf(line, sizeof line, "OK ADD %s", fields);
    out_ok(out);
    out_line(out, line);
}

void ops_update(Engine *engine, const ArgList *args, Outcome *out) {
    if (!lex_has(args, "id")) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    int64_t event_id = 0;
    if (dom_number("id", lex_get(args, "id"), &event_id) != ST_OK) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    Event base;
    if (!reg_get(&engine->registry, event_id, &base)) {
        out_error(out, ST_NOT_FOUND);
        return;
    }
    ArgList patch;
    memset(&patch, 0, sizeof patch);
    for (int i = 0; i < args->count; ++i) {
        if (strcmp(args->items[i].key, "id") != 0) {
            patch.items[patch.count++] = args->items[i];
        }
    }
    Event changed;
    if (dom_patch(&base, &patch, &changed) != ST_OK) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    jrn_record(&engine->journal, &engine->registry);
    reg_replace(&engine->registry, &changed);
    char fields[LINE_CAP];
    dom_fields(&changed, fields, sizeof fields);
    char line[LINE_CAP];
    snprintf(line, sizeof line, "OK UPDATE %s", fields);
    out_ok(out);
    out_line(out, line);
}

void ops_remove(Engine *engine, const ArgList *args, Outcome *out) {
    if (args->count != 1 || !lex_has(args, "id")) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    int64_t event_id = 0;
    if (dom_number("id", lex_get(args, "id"), &event_id) != ST_OK) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    if (!reg_contains(&engine->registry, event_id)) {
        out_error(out, ST_NOT_FOUND);
        return;
    }
    jrn_record(&engine->journal, &engine->registry);
    reg_remove(&engine->registry, event_id);
    char line[LINE_CAP];
    snprintf(line, sizeof line, "OK REMOVE id=%" PRId64 " count=%d",
             event_id, reg_count(&engine->registry));
    out_ok(out);
    out_line(out, line);
}

void ops_inspect(Engine *engine, const ArgList *args, Outcome *out) {
    if (args->count != 1 || !lex_has(args, "id")) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    int64_t event_id = 0;
    if (dom_number("id", lex_get(args, "id"), &event_id) != ST_OK) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    Event event;
    if (!reg_get(&engine->registry, event_id, &event)) {
        out_error(out, ST_NOT_FOUND);
        return;
    }
    char line[LINE_CAP];
    dom_render(&event, line, sizeof line);
    out_ok(out);
    out_line(out, line);
}

void ops_rollback(Engine *engine, const ArgList *args, Outcome *out) {
    if (args->count != 1 || !lex_has(args, "steps")) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    int64_t steps = 0;
    if (!lex_parse_int(lex_get(args, "steps"), 1, 64, &steps)) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    jrn_rollback(&engine->registry, &engine->journal, steps, out);
}
