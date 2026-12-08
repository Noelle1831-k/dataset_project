#include "common.h"
#include <stdarg.h>

void met_add(Response *out, const char *format, ...) {
    if (out->count >= REPLY_LINES) { return; }
    va_list args;
    va_start(args, format);
    vsnprintf(out->lines[out->count], REPLY_WIDTH, format, args);
    va_end(args);
    out->count++;
}

static void state_line(const Expedition *state, Response *out) {
    met_add(out, "STATE turn=%" PRId64 " status=%s site=%s depth=%" PRId64
            " oxygen=%" PRId64 " capacity=%" PRId64 " cargo_count=%" PRId64
            " cargo_weight=%" PRId64 " cargo_value=%" PRId64 " finds=%d runs=%d",
            state->turn, state->status, state->site, state->depth, state->oxygen,
            state->capacity, state->cargo_count, state->cargo_weight, state->cargo_value,
            state->find_count, state->run_count);
}

static void summary_line(const Expedition *state, Response *out) {
    int64_t total = 0, maximum = 0, best = 0;
    for (int i = 0; i < state->find_count; i++) {
        int64_t value = state->finds[i].value;
        total += value;
        if (value > maximum) { maximum = value; }
    }
    for (int i = 0; i < state->run_count; i++) {
        if (state->runs[i].score > best) { best = state->runs[i].score; }
    }
    int64_t mean = state->find_count > 0 ? total / state->find_count : 0;
    met_add(out, "METRICS finds=%d collected=%" PRId64 " mean_value=%" PRId64
            " max_value=%" PRId64 " runs=%d best=%" PRId64,
            state->find_count, srch_collected_count(state), mean, maximum,
            state->run_count, best);
}

void met_report(Operations *ops, char tokens[][TOKEN_MAX], int count, Response *out) {
    if (!ops->state.initialized) { met_add(out, "ERR INIT"); return; }
    Parsed parsed = lex_parse_fields(tokens, 0, count);
    if (!parsed.ok) { met_add(out, "ERR ARG %s", parsed.bad); return; }
    static const char *allowed[] = {"min_value", "top"};
    const char *extra = lex_extra(&parsed, allowed, 2);
    if (extra != NULL) { met_add(out, "ERR ARG %s", extra); return; }
    int64_t min_value = 0, limit = 0;
    if (!lex_field_int(&parsed, "min_value", 0, 0, 1000000000, &min_value) ||
        !lex_field_int(&parsed, "top", 3, 1, 10, &limit)) {
        met_add(out, "ERR ARG report"); return;
    }
    state_line(&ops->state, out);
    summary_line(&ops->state, out);
    Artifact artifacts[10];
    RunRecord runs[10];
    int artifact_count = srch_top_artifacts(&ops->state, min_value, limit, artifacts, 10);
    int run_count = srch_top_runs(&ops->state, limit, runs, 10);
    for (int i = 0; i < artifact_count; i++) {
        met_add(out, "ARTIFACT id=%d type=%s site=%s weight=%" PRId64 " value=%" PRId64
                " collected=%d", artifacts[i].id, artifacts[i].kind, artifacts[i].site,
                artifacts[i].weight, artifacts[i].value, artifacts[i].collected);
    }
    for (int i = 0; i < run_count; i++) {
        met_add(out, "RANK rank=%d run=%d score=%" PRId64,
                i + 1, runs[i].run, runs[i].score);
    }
    met_add(out, "END");
}
