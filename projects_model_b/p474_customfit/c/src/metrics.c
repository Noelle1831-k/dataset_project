#include "common.h"

void linebuf_add(LineSink *sink, const char *format, ...) {
    if (sink == NULL || sink->count >= MAX_OUTPUT) return;
    va_list args;
    va_start(args, format);
    vsnprintf(sink->lines[sink->count], MAX_LINE, format, args);
    va_end(args);
    sink->count++;
}

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

void met_report(Registry *registry, const ParsedLine *line, LineSink *sink) {
    for (int i = 0; i < line->n_args; ++i) {
        if (strcmp(line->args[i].key, "user") != 0) {
            linebuf_add(sink, "ERR FIELD");
            return;
        }
    }
    const char *id = lex_arg(line, "user");
    if (!lex_valid_id(id)) {
        linebuf_add(sink, "ERR VALUE");
        return;
    }
    User *user = reg_get(registry, id);
    if (user == NULL) {
        linebuf_add(sink, "ERR NOT_FOUND");
        return;
    }
    int64_t loads[MAX_SESSIONS];
    int n_loads = 0;
    char plan_id[8] = "none";
    const char *state = "NONE";
    if (user->plan.exists) {
        for (int i = 0; i < user->plan.n_sessions; ++i) {
            loads[n_loads++] = user->plan.sessions[i].load;
        }
        snprintf(plan_id, sizeof(plan_id), "%s", user->plan.plan_id);
        state = user->plan.revision == user->revision ? "ACTIVE" : "STALE";
    }
    int64_t mean = 0, median = 0, p90 = 0, low = 0, high = 0;
    if (n_loads > 0) {
        qsort(loads, (size_t)n_loads, sizeof(int64_t), compare_i64);
        int64_t total = 0;
        for (int i = 0; i < n_loads; ++i) total += loads[i];
        mean = total / n_loads;
        if (n_loads % 2 == 1) median = loads[n_loads / 2];
        else median = (loads[n_loads / 2 - 1] + loads[n_loads / 2]) / 2;
        int rank = (90 * n_loads + 99) / 100 - 1;
        p90 = loads[rank];
        low = loads[0];
        high = loads[n_loads - 1];
    }
    int64_t total_load = user->plan.exists ? user->plan.total_load : 0;
    int64_t score = total_load * user->adherence / 100;
    linebuf_add(sink, "OK REPORT %s", user->id);
    linebuf_add(sink, "PROFILE id=%s level=%d goal=%s days=%d minutes=%d equipment=%s adherence=%d",
                user->id, user->level, user->goal, user->days, user->minutes,
                user->equipment, user->adherence);
    linebuf_add(sink, "PLAN %s sessions=%d rest=%d weekly=%d load=%" PRId64 " state=%s",
                plan_id, n_loads, 7 - user->days,
                user->plan.exists ? user->plan.weekly_minutes : 0, total_load, state);
    linebuf_add(sink, "LOAD mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64
                " min=%" PRId64 " max=%" PRId64,
                mean, median, p90, low, high);
    linebuf_add(sink, "SCORE value=%" PRId64, score);
    linebuf_add(sink, "PROGRESS user=%d plan=%d", user->revision,
                user->plan.exists ? user->plan.revision : 0);
    if (!user->plan.exists) linebuf_add(sink, "ALERT NO_PLAN");
    else if (strcmp(state, "STALE") == 0) linebuf_add(sink, "ALERT PLAN_STALE");
    if (user->adherence < 40) linebuf_add(sink, "ALERT LOW_ADHERENCE");
    if (total_load >= 150) linebuf_add(sink, "ALERT HIGH_LOAD");
}
