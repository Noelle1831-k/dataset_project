#include "common.h"

int64_t ops_leaderboard_top_max(void) {
    return 50;
}

static bool ops_linef(LineBuffer *output, const char *format, ...) {
    char line[FRAME_LINE_MAX];
    va_list args;
    va_start(args, format);
    int written = vsnprintf(line, sizeof(line), format, args);
    va_end(args);
    if (written < 0 || (size_t)written >= sizeof(line)) return false;
    return met_add_line(output, line);
}

StatusCode ops_register(OperationContext *context, const PairList *pairs,
                        LineBuffer *output) {
    Frame frame;
    StatusCode status = dom_build_frame(pairs, &frame);
    if (status != ST_OK) return status;
    if (reg_contains(&context->registry, frame.id)) return ST_CONFLICT;
    if (!reg_put(&context->registry, &frame)) return ST_BAD_ARG;
    int64_t version = 0;
    if (!jrn_record(&context->journal, &context->registry, "register", &version)) {
        return ST_BAD_ARG;
    }
    ops_linef(output, "OK REGISTERED id=%s version=%" PRId64 " total=%zu",
              frame.id, version, reg_count(&context->registry));
    return ST_OK;
}

StatusCode ops_update(OperationContext *context, const PairList *pairs,
                      LineBuffer *output) {
    const char *id = lex_pair_get(pairs, "id");
    if (id == NULL) return ST_BAD_ARG;
    Frame *current = reg_find(&context->registry, id);
    if (current == NULL) return ST_NOT_FOUND;
    Frame changed;
    StatusCode status = dom_apply_update(current, pairs, &changed);
    if (status != ST_OK) return status;
    if (!reg_put(&context->registry, &changed)) return ST_BAD_ARG;
    int64_t version = 0;
    if (!jrn_record(&context->journal, &context->registry, "update", &version)) {
        return ST_BAD_ARG;
    }
    ops_linef(output, "OK UPDATED id=%s version=%" PRId64, id, version);
    return ST_OK;
}

StatusCode ops_remove(OperationContext *context, const PairList *pairs,
                      LineBuffer *output) {
    const char *id = pairs->count == 1 ? lex_pair_get(pairs, "id") : NULL;
    if (id == NULL) return ST_BAD_ARG;
    if (reg_find(&context->registry, id) == NULL) return ST_NOT_FOUND;
    if (!reg_remove(&context->registry, id)) return ST_NOT_FOUND;
    int64_t version = 0;
    if (!jrn_record(&context->journal, &context->registry, "remove", &version)) {
        return ST_BAD_ARG;
    }
    ops_linef(output, "OK REMOVED id=%s version=%" PRId64 " total=%zu",
              id, version, reg_count(&context->registry));
    return ST_OK;
}

StatusCode ops_inspect(OperationContext *context, const PairList *pairs,
                       LineBuffer *output) {
    const char *id = pairs->count == 1 ? lex_pair_get(pairs, "id") : NULL;
    if (id == NULL) return ST_BAD_ARG;
    Frame *frame = reg_find(&context->registry, id);
    if (frame == NULL) return ST_NOT_FOUND;
    char record[FRAME_LINE_MAX];
    if (!dom_record(frame, record, sizeof(record))) return ST_BAD_ARG;
    return met_add_line(output, record) ? ST_OK : ST_BAD_ARG;
}

StatusCode ops_filter(OperationContext *context, const PairList *pairs,
                      LineBuffer *output) {
    FilterSpec spec;
    StatusCode status = srch_parse_filter(pairs, &spec);
    if (status != ST_OK) return status;
    size_t total = 0;
    Frame *ordered = reg_ordered(&context->registry, &total);
    if (total > 0 && ordered == NULL) return ST_BAD_ARG;
    Frame *selected = NULL;
    if (total > 0) {
        selected = (Frame *)malloc(total * sizeof(Frame));
        if (selected == NULL) {
            free(ordered);
            return ST_BAD_ARG;
        }
    }
    size_t count = srch_filter(ordered, total, &spec, selected, total);
    free(ordered);
    ops_linef(output, "RESULT count=%zu", count);
    for (size_t index = 0; index < count; ++index) {
        char record[FRAME_LINE_MAX];
        if (!dom_record(&selected[index], record, sizeof(record))) {
            free(selected);
            return ST_BAD_ARG;
        }
        met_add_line(output, record);
    }
    char stats[FRAME_LINE_MAX];
    if (!met_format_stats(selected, count, stats, sizeof(stats))) {
        free(selected);
        return ST_BAD_ARG;
    }
    met_add_line(output, stats);
    ops_linef(output, "END count=%zu", count);
    free(selected);
    return ST_OK;
}

StatusCode ops_leaderboard(OperationContext *context, const PairList *pairs,
                           LineBuffer *output) {
    char metric[8];
    int64_t top = 0;
    StatusCode status = srch_parse_leaderboard(pairs, metric, sizeof(metric), &top);
    if (status != ST_OK) return status;
    size_t total = 0;
    Frame *ordered = reg_ordered(&context->registry, &total);
    if (total > 0 && ordered == NULL) return ST_BAD_ARG;
    RankRow *rows = NULL;
    if (total > 0) {
        rows = (RankRow *)malloc(total * sizeof(RankRow));
        if (rows == NULL) {
            free(ordered);
            return ST_BAD_ARG;
        }
    }
    size_t count = srch_rank(ordered, total, metric, top, rows, total);
    free(ordered);
    for (size_t index = 0; index < count; ++index) {
        ops_linef(output, "RANK position=%" PRId64 " id=%s value=%" PRId64,
                  rows[index].position, rows[index].frame.id, rows[index].value);
    }
    free(rows);
    ops_linef(output, "END count=%zu", count);
    return ST_OK;
}

StatusCode ops_rollback(OperationContext *context, const PairList *pairs,
                        LineBuffer *output) {
    const char *raw = pairs->count == 1 ? lex_pair_get(pairs, "version") : NULL;
    if (raw == NULL) return ST_BAD_ARG;
    int64_t target = 0;
    if (srch_decode_version(raw, &target) != ST_OK) return ST_BAD_ARG;
    int64_t version = 0;
    if (!jrn_rollback(&context->journal, &context->registry, target, &version)) {
        return ST_NOT_FOUND;
    }
    ops_linef(output, "OK ROLLED_BACK to=%" PRId64 " version=%" PRId64
              " total=%zu", target, version, reg_count(&context->registry));
    return ST_OK;
}
