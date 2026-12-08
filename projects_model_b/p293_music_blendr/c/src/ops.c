#include "common.h"

static void fail(StatusCode status) {
    printf("ERR %s\n", met_status_name(status));
}

static bool metric_known(const char *metric) {
    return strcmp(metric, "bpm") == 0 || strcmp(metric, "gain") == 0 ||
           strcmp(metric, "beats") == 0 || strcmp(metric, "energy") == 0;
}

void ops_load(OperationEngine *engine, const ParsedLine *line) {
    const char *id = lex_arg(line, "id");
    int64_t bpm = 0;
    int64_t gain = 0;
    int64_t beats = 0;
    if (!lex_valid_id(id) || !lex_int_arg(line, "bpm", 40, 300, &bpm) ||
        !lex_int_arg(line, "gain", 0, 2000, &gain) ||
        !lex_int_arg(line, "beats", 1, 512, &beats)) {
        fail(ST_BAD_ARG);
        return;
    }
    if (reg_contains(&engine->registry, id)) {
        fail(ST_EXISTS);
        return;
    }
    if (reg_count(&engine->registry) >= MAX_TRACKS) {
        fail(ST_BAD_ARG);
        return;
    }
    jrn_checkpoint(&engine->journal, &engine->registry);
    Track track = dom_make_track(id, bpm, gain, beats);
    reg_put(&engine->registry, &track);
    met_print_action("LOAD", &track);
}

void ops_update(OperationEngine *engine, const ParsedLine *line) {
    const char *id = lex_arg(line, "id");
    int64_t bpm = 0;
    int64_t gain = 0;
    if (!lex_valid_id(id) || !lex_int_arg(line, "bpm", 40, 300, &bpm) ||
        !lex_int_arg(line, "gain", 0, 2000, &gain)) {
        fail(ST_BAD_ARG);
        return;
    }
    Track *old = reg_find(&engine->registry, id);
    if (old == NULL) {
        fail(ST_NOT_FOUND);
        return;
    }
    Track track = dom_make_track(id, bpm, gain, old->beats);
    jrn_checkpoint(&engine->journal, &engine->registry);
    reg_put(&engine->registry, &track);
    met_print_action("UPDATE", &track);
}

void ops_remove(OperationEngine *engine, const ParsedLine *line) {
    const char *id = lex_arg(line, "id");
    if (!lex_valid_id(id)) {
        fail(ST_BAD_ARG);
        return;
    }
    if (!reg_contains(&engine->registry, id)) {
        fail(ST_NOT_FOUND);
        return;
    }
    jrn_checkpoint(&engine->journal, &engine->registry);
    reg_remove(&engine->registry, id);
    printf("OK REMOVE id=%s\n", id);
}

void ops_blend(OperationEngine *engine, const ParsedLine *line) {
    const char *out = lex_arg(line, "out");
    const char *left_id = lex_arg(line, "a");
    const char *right_id = lex_arg(line, "b");
    int64_t fade = 0;
    int64_t shift = 0;
    if (!lex_valid_id(out) || !lex_valid_id(left_id) || !lex_valid_id(right_id) ||
        !lex_int_arg(line, "fade", 0, 1000, &fade) ||
        !lex_int_arg(line, "shift", -12, 12, &shift)) {
        fail(ST_BAD_ARG);
        return;
    }
    Track *left = reg_find(&engine->registry, left_id);
    Track *right = reg_find(&engine->registry, right_id);
    if (left == NULL || right == NULL) {
        fail(ST_NOT_FOUND);
        return;
    }
    if (reg_contains(&engine->registry, out)) {
        fail(ST_EXISTS);
        return;
    }
    Track track = dom_blend_track(out, left, right, fade, shift);
    jrn_checkpoint(&engine->journal, &engine->registry);
    reg_put(&engine->registry, &track);
    met_print_action("BLEND", &track);
}

void ops_rollback(OperationEngine *engine, const ParsedLine *line) {
    int64_t steps = 0;
    if (!lex_int_arg(line, "steps", 1, 100, &steps)) {
        fail(ST_BAD_ARG);
        return;
    }
    int undone = jrn_rollback(&engine->journal, &engine->registry, (int)steps);
    if (undone == 0) {
        fail(ST_EMPTY);
        return;
    }
    printf("OK ROLLBACK undone=%d active=%d\n", undone, reg_count(&engine->registry));
}

void ops_inspect(OperationEngine *engine, const ParsedLine *line) {
    const char *id = lex_arg(line, "id");
    if (!lex_valid_id(id)) {
        fail(ST_BAD_ARG);
        return;
    }
    Track *track = reg_find(&engine->registry, id);
    if (track == NULL) {
        fail(ST_NOT_FOUND);
        return;
    }
    met_print_track(track);
}

void ops_leaderboard(OperationEngine *engine, const ParsedLine *line) {
    const char *metric = lex_arg(line, "metric");
    int64_t limit = 0;
    if (!metric_known(metric) || !lex_int_arg(line, "n", 1, 20, &limit)) {
        fail(ST_BAD_ARG);
        return;
    }
    if (reg_count(&engine->registry) == 0) {
        fail(ST_EMPTY);
        return;
    }
    RankRow rows[MAX_TRACKS];
    int count = srch_rank(engine->registry.items, engine->registry.count, metric,
                          (int)limit, rows, MAX_TRACKS);
    for (int i = 0; i < count; ++i) met_print_rank(&rows[i]);
    met_print_summary(&engine->registry);
}
