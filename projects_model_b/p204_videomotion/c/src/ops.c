#include "common.h"

static const char *const REQ_ADD[] = {"id", "frames", "duration_ms"};
static const char *const REQ_MARK[] = {"clip", "frame", "bps"};
static const char *const REQ_TRACK[] = {"clip", "start", "end"};
static const char *const REQ_FILTER[] = {"clip", "min_bps"};
static const char *const OPT_FILTER[] = {"start", "end"};
static const char *const REQ_LEADERBOARD[] = {"clip", "k"};
static const char *const REQ_REPORT[] = {"clip"};

static bool ops_require_clip(OpsEngine *engine, const Args *args, Clip **out, Error *err) {
    const char *raw = NULL;
    char id[DOM_MAX_ID_LEN + 8];
    if (!lex_arg_get(args, "clip", &raw)) {
        lex_set_error(err, "ARG", "clip");
        return false;
    }
    if (!lex_parse_id(raw, id, sizeof(id), err)) {
        return false;
    }
    Clip *clip = reg_find(engine->registry, id);
    if (clip == NULL) {
        lex_set_error(err, "NO_CLIP", id);
        return false;
    }
    *out = clip;
    return true;
}

static bool ops_window(const Clip *clip, const Args *args, int64_t *start, int64_t *end, Error *err) {
    const char *start_text = NULL;
    const char *end_text = NULL;
    char fallback[32];
    char detail[64];
    if (!lex_arg_get(args, "start", &start_text)) {
        start_text = "0";
    }
    if (!lex_arg_get(args, "end", &end_text)) {
        snprintf(fallback, sizeof(fallback), "%" PRId64, clip->frames - 1);
        end_text = fallback;
    }
    if (!lex_parse_int(start_text, 0, clip->frames - 1, start, err)) {
        return false;
    }
    if (!lex_parse_int(end_text, 0, clip->frames - 1, end, err)) {
        return false;
    }
    if (*start > *end) {
        snprintf(detail, sizeof(detail), "%" PRId64 ":%" PRId64, *start, *end);
        lex_set_error(err, "RANGE", detail);
        return false;
    }
    return true;
}

static bool ops_add(OpsEngine *engine, const Command *cmd, LineBuf *out, Error *err) {
    Args args;
    char id[DOM_MAX_ID_LEN + 8];
    char line[128];
    int64_t frames = 0;
    int64_t duration = 0;
    const char *text = NULL;
    if (!lex_decode_args(cmd, REQ_ADD, 3, NULL, 0, &args, err)) {
        return false;
    }
    if (!lex_arg_get(&args, "id", &text) || !lex_parse_id(text, id, sizeof(id), err)) {
        return false;
    }
    if (!lex_arg_get(&args, "frames", &text) ||
        !lex_parse_int(text, 1, DOM_MAX_FRAMES, &frames, err)) {
        return false;
    }
    if (!lex_arg_get(&args, "duration_ms", &text) ||
        !lex_parse_int(text, 0, DOM_MAX_DURATION_MS, &duration, err)) {
        return false;
    }
    if (reg_add(engine->registry, id, frames, duration, err) == NULL) {
        return false;
    }
    jrn_record_add(engine->journal, id);
    snprintf(line, sizeof(line), "OK ADD %s frames=%" PRId64, id, frames);
    return lb_push(out, line);
}

static bool ops_mark(OpsEngine *engine, const Command *cmd, LineBuf *out, Error *err) {
    Args args;
    Clip *clip = NULL;
    int64_t frame = 0;
    int64_t bps = 0;
    bool had_prev = false;
    int64_t prev = 0;
    char line[160];
    const char *text = NULL;
    if (!lex_decode_args(cmd, REQ_MARK, 3, NULL, 0, &args, err)) {
        return false;
    }
    if (!ops_require_clip(engine, &args, &clip, err)) {
        return false;
    }
    if (!lex_arg_get(&args, "frame", &text) ||
        !lex_parse_int(text, 0, clip->frames - 1, &frame, err)) {
        return false;
    }
    if (!lex_arg_get(&args, "bps", &text) || !lex_parse_int(text, 0, DOM_MAX_BPS, &bps, err)) {
        return false;
    }
    if (!dom_apply_mark(clip, frame, bps, &had_prev, &prev)) {
        lex_set_error(err, "MEM", "");
        return false;
    }
    jrn_record_mark(engine->journal, clip->id, frame, had_prev, prev);
    reg_note(engine->registry, "marks");
    snprintf(line, sizeof(line), "OK MARK %s frame=%" PRId64 " bps=%" PRId64, clip->id, frame, bps);
    return lb_push(out, line);
}

static bool ops_track(OpsEngine *engine, const Command *cmd, LineBuf *out, Error *err) {
    Args args;
    Clip *clip = NULL;
    int64_t start = 0;
    int64_t end = 0;
    TrackStats stats;
    char line[256];
    if (!lex_decode_args(cmd, REQ_TRACK, 3, NULL, 0, &args, err)) {
        return false;
    }
    if (!ops_require_clip(engine, &args, &clip, err) || !ops_window(clip, &args, &start, &end, err)) {
        return false;
    }
    stats = srch_track(clip, start, end);
    snprintf(line, sizeof(line),
             "OK TRACK %s start=%" PRId64 " end=%" PRId64 " count=%" PRId64 " mean=%" PRId64
             " peak=%" PRId64 " peak_bps=%" PRId64 " span=%" PRId64,
             clip->id, start, end, stats.count, stats.mean, stats.peak, stats.peak_bps, stats.span);
    return lb_push(out, line);
}

static bool ops_filter(OpsEngine *engine, const Command *cmd, LineBuf *out, Error *err) {
    Args args;
    Clip *clip = NULL;
    SampleList rows;
    int64_t start = 0;
    int64_t end = 0;
    int64_t threshold = 0;
    const char *text = NULL;
    if (!lex_decode_args(cmd, REQ_FILTER, 2, OPT_FILTER, 2, &args, err)) {
        return false;
    }
    if (!ops_require_clip(engine, &args, &clip, err) || !ops_window(clip, &args, &start, &end, err)) {
        return false;
    }
    if (!lex_arg_get(&args, "min_bps", &text) ||
        !lex_parse_int(text, 0, DOM_MAX_BPS, &threshold, err)) {
        return false;
    }
    if (!srch_filter(clip, threshold, start, end, &rows)) {
        lex_set_error(err, "MEM", "");
        return false;
    }
    if (!met_frame_lines(clip->id, &rows, out)) {
        sample_list_free(&rows);
        lex_set_error(err, "MEM", "");
        return false;
    }
    sample_list_free(&rows);
    return true;
}

static bool ops_leaderboard(OpsEngine *engine, const Command *cmd, LineBuf *out, Error *err) {
    Args args;
    Clip *clip = NULL;
    int64_t k = 0;
    const char *text = NULL;
    if (!lex_decode_args(cmd, REQ_LEADERBOARD, 2, NULL, 0, &args, err)) {
        return false;
    }
    if (!ops_require_clip(engine, &args, &clip, err)) {
        return false;
    }
    if (!lex_arg_get(&args, "k", &text) ||
        !lex_parse_int(text, 1, DOM_MAX_LEADERBOARD_K, &k, err)) {
        return false;
    }
    return srch_rank_lines(clip, k, out);
}

static bool ops_report(OpsEngine *engine, const Command *cmd, LineBuf *out, Error *err) {
    Args args;
    Clip *clip = NULL;
    if (!lex_decode_args(cmd, REQ_REPORT, 1, NULL, 0, &args, err)) {
        return false;
    }
    if (!ops_require_clip(engine, &args, &clip, err)) {
        return false;
    }
    return met_report_line(clip, out);
}

static bool ops_rollback(OpsEngine *engine, const Command *cmd, LineBuf *out, Error *err) {
    Args args;
    char line[64];
    if (!lex_decode_args(cmd, NULL, 0, NULL, 0, &args, err)) {
        return false;
    }
    if (jrn_empty(engine->journal)) {
        lex_set_error(err, "EMPTY_JOURNAL", "");
        return false;
    }
    jrn_replay_last(engine->journal, engine->registry);
    snprintf(line, sizeof(line), "OK ROLLBACK depth=%d", jrn_depth(engine->journal));
    return lb_push(out, line);
}

void ops_init(OpsEngine *engine, Registry *reg, Journal *journal) {
    engine->registry = reg;
    engine->journal = journal;
}

bool ops_dispatch(OpsEngine *engine, const Command *cmd, LineBuf *out, Error *err) {
    if (strcmp(cmd->verb, "ADD") == 0) {
        return ops_add(engine, cmd, out, err);
    }
    if (strcmp(cmd->verb, "MARK") == 0) {
        return ops_mark(engine, cmd, out, err);
    }
    if (strcmp(cmd->verb, "TRACK") == 0) {
        return ops_track(engine, cmd, out, err);
    }
    if (strcmp(cmd->verb, "FILTER") == 0) {
        return ops_filter(engine, cmd, out, err);
    }
    if (strcmp(cmd->verb, "LEADERBOARD") == 0) {
        return ops_leaderboard(engine, cmd, out, err);
    }
    if (strcmp(cmd->verb, "REPORT") == 0) {
        return ops_report(engine, cmd, out, err);
    }
    if (strcmp(cmd->verb, "ROLLBACK") == 0) {
        return ops_rollback(engine, cmd, out, err);
    }
    lex_set_error(err, "UNKNOWN_CMD", "");
    return false;
}
