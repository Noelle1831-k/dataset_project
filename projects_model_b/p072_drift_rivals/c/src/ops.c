#include "common.h"

static const char *const ID_KEY[] = {"id"};
static const char *const ROLLBACK_KEYS[] = {"n"};

static bool snapshot(Registry *registry, Registry *before) {
    return reg_clone(registry, before) == ST_OK;
}

StatusCode ops_register(Registry *registry, Journal *journal, const ParsedLine *line,
                        char *out, size_t cap) {
    Rival rival;
    Registry before;
    StatusCode status = dom_make_rival(line, &rival);
    if (status != ST_OK) {
        return status;
    }
    if (!snapshot(registry, &before)) {
        return ST_BAD_ARG;
    }
    status = reg_add(registry, &rival);
    if (status != ST_OK) {
        reg_free(&before);
        return status;
    }
    status = jrn_record(journal, &before, "REGISTER");
    reg_free(&before);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, cap, "OK REGISTER id=%s car=%s power=%" PRId64 " control=%" PRId64,
             rival.id, rival.car, rival.power, rival.control);
    return ST_OK;
}

StatusCode ops_run(Registry *registry, Journal *journal, const ParsedLine *line,
                   char *out, size_t cap) {
    RunArgs args;
    Rival *rival;
    Registry before;
    int64_t score;
    StatusCode status = dom_parse_run(line, &args);
    if (status != ST_OK) {
        return status;
    }
    rival = reg_find(registry, args.id);
    if (rival == NULL) {
        return ST_NOT_FOUND;
    }
    if (!snapshot(registry, &before)) {
        return ST_BAD_ARG;
    }
    score = dom_note_run(rival, args.points, args.combo, args.clean);
    status = jrn_record(journal, &before, "RUN");
    reg_free(&before);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, cap, "OK RUN id=%s score=%" PRId64 " total=%" PRId64
             " best=%" PRId64 " runs=%" PRId64, rival->id, score, rival->total,
             rival->best, rival->runs);
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal, const ParsedLine *line,
                      char *out, size_t cap) {
    UpdateArgs args;
    Rival *rival;
    Registry before;
    StatusCode status = dom_parse_update(line, &args);
    if (status != ST_OK) {
        return status;
    }
    rival = reg_find(registry, args.id);
    if (rival == NULL) {
        return ST_NOT_FOUND;
    }
    if (!snapshot(registry, &before)) {
        return ST_BAD_ARG;
    }
    if (strcmp(args.field, "power") == 0) {
        rival->power = args.value;
    } else {
        rival->control = args.value;
    }
    status = jrn_record(journal, &before, "UPDATE");
    reg_free(&before);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, cap, "OK UPDATE id=%s field=%s value=%" PRId64,
             args.id, args.field, args.value);
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, Journal *journal, const ParsedLine *line,
                      char *out, size_t cap) {
    const char *id;
    Registry before;
    StatusCode status = lex_require_exact(line, ID_KEY, 1);
    if (status != ST_OK) {
        return status;
    }
    id = lex_value(line, "id");
    if (reg_find_const(registry, id) == NULL) {
        return ST_NOT_FOUND;
    }
    if (!snapshot(registry, &before)) {
        return ST_BAD_ARG;
    }
    status = reg_remove(registry, id);
    if (status != ST_OK) {
        reg_free(&before);
        return status;
    }
    status = jrn_record(journal, &before, "REMOVE");
    reg_free(&before);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, cap, "OK REMOVE id=%s", id);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal, const ParsedLine *line,
                        char *out, size_t cap) {
    int64_t steps;
    StatusCode status = lex_require_exact(line, ROLLBACK_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_i64(lex_value(line, "n"), 1, 100000, &steps);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_rewind(journal, steps, registry);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, cap, "OK ROLLBACK steps=%" PRId64 " rivals=%" PRId64,
             steps, (int64_t)reg_size(registry));
    return ST_OK;
}
