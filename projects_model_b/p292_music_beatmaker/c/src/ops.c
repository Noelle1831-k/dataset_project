#include "common.h"

static const char *sound_choices[] = {"kick", "snare", "hat", "clap", "tom"};

void ops_init(OperationEngine *engine, Registry *repo, Config *config, Journal *journal) {
    engine->repo = repo;
    engine->config = config;
    engine->journal = journal;
}

static StatusCode record(OperationEngine *engine, const char *label) {
    return jrn_record(engine->journal, engine->repo, engine->config, label);
}

StatusCode ops_define(OperationEngine *engine, const Fields *fields, Lines *out) {
    const char *ident = NULL;
    const char *sound = NULL;
    bool present = false;
    int steps = 0;
    int velocity = 100;
    lines_reset(out);
    StatusCode status = lex_word(fields, "id", true, &ident, &present);
    if (status != ST_OK) return status;
    status = lex_choice(fields, "sound", sound_choices, 5, NULL, &sound);
    if (status != ST_OK) return status;
    status = lex_int(fields, "steps", 8, 64, true, &steps, &present);
    if (status != ST_OK) return status;
    status = lex_int(fields, "velocity", 1, 127, false, &velocity, &present);
    if (status != ST_OK) return status;
    if (!present) velocity = 100;
    Pattern pattern;
    status = dom_build_pattern(&pattern, ident, sound, steps, velocity);
    if (status != ST_OK) return status;
    status = reg_add(engine->repo, &pattern);
    if (status != ST_OK) return status;
    reg_record_change(engine->repo);
    status = record(engine, "DEFINE");
    if (status != ST_OK) return status;
    lines_add(out, "OK DEFINE id=%s sound=%s steps=%d", ident, sound, steps);
    return ST_OK;
}

StatusCode ops_place(OperationEngine *engine, const Fields *fields, Lines *out) {
    const char *ident = NULL;
    bool present = false;
    int step = 0;
    int velocity = 100;
    lines_reset(out);
    StatusCode status = lex_word(fields, "id", true, &ident, &present);
    if (status != ST_OK) return status;
    Pattern *pattern = reg_get(engine->repo, ident);
    if (pattern == NULL) return ST_NOT_FOUND;
    status = lex_int(fields, "step", 0, pattern->steps - 1, true, &step, &present);
    if (status != ST_OK) return status;
    status = dom_validated_step(pattern, step);
    if (status != ST_OK) return status;
    status = lex_int(fields, "velocity", 1, 127, false, &velocity, &present);
    if (status != ST_OK) return status;
    if (!present) velocity = pattern->default_velocity;
    int before = dom_hits(pattern);
    dom_place(pattern, step, velocity);
    int threshold = (pattern->steps + 1) / 2;
    reg_record_change(engine->repo);
    reg_record_placement(engine->repo);
    status = record(engine, "PLACE");
    if (status != ST_OK) return status;
    lines_add(out, "OK PLACE id=%s step=%d velocity=%d hits=%d", ident, step, velocity,
              dom_hits(pattern));
    if (before < threshold && threshold <= dom_hits(pattern)) {
        lines_add(out, "ALERT DENSE id=%s hits=%d threshold=%d", ident, dom_hits(pattern),
                  threshold);
    }
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const Fields *fields, Lines *out) {
    const char *ident = NULL;
    bool present = false;
    int step = 0;
    lines_reset(out);
    StatusCode status = lex_word(fields, "id", true, &ident, &present);
    if (status != ST_OK) return status;
    Pattern *pattern = reg_get(engine->repo, ident);
    if (pattern == NULL) return ST_NOT_FOUND;
    status = lex_int(fields, "step", 0, pattern->steps - 1, true, &step, &present);
    if (status != ST_OK) return status;
    status = dom_validated_step(pattern, step);
    if (status != ST_OK) return status;
    status = dom_clear(pattern, step);
    if (status != ST_OK) return status;
    reg_record_change(engine->repo);
    status = record(engine, "REMOVE");
    if (status != ST_OK) return status;
    lines_add(out, "OK REMOVE id=%s step=%d hits=%d", ident, step, dom_hits(pattern));
    return ST_OK;
}

StatusCode ops_config(OperationEngine *engine, const Fields *fields, Lines *out) {
    bool present = false;
    Config next = *engine->config;
    lines_reset(out);
    StatusCode status = lex_int(fields, "bpm", 40, 240, true, &next.bpm, &present);
    if (status != ST_OK) return status;
    status = lex_int(fields, "swing", 0, 100, true, &next.swing, &present);
    if (status != ST_OK) return status;
    status = lex_int(fields, "quantize", 0, 8, true, &next.quantize, &present);
    if (status != ST_OK) return status;
    if (next.quantize != 0 && next.quantize != 1 && next.quantize != 2 &&
        next.quantize != 4 && next.quantize != 8) return ST_BAD_CHOICE;
    *engine->config = next;
    reg_record_change(engine->repo);
    status = record(engine, "CONFIG");
    if (status != ST_OK) return status;
    lines_add(out, "OK CONFIG bpm=%d swing=%d quantize=%d", next.bpm, next.swing,
              next.quantize);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const Fields *fields, Lines *out) {
    int count = 0;
    bool present = false;
    bool changed = false;
    lines_reset(out);
    StatusCode status = lex_int(fields, "count", 0, 100000, true, &count, &present);
    if (status != ST_OK) return status;
    status = jrn_rollback(engine->journal, count, engine->repo, engine->config, &changed);
    if (status != ST_OK) return status;
    lines_add(out, "OK ROLLBACK count=%d history=%d", count, jrn_depth(engine->journal));
    return ST_OK;
}
