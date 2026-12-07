#include "app.h"

Summary summarize(State *state) {
    Summary summary;
    memset(&summary, 0, sizeof(summary));
    long long score_total = 0;
    for (int index = 0; index < state->count; index += 1) {
        const Exercise *record = &state->exercises[index];
        summary.planned += record->duration;
        summary.sessions += record->sessions;
        summary.reps += record->total_reps;
        score_total += record_score(record);
        if (record->sessions > 0) {
            summary.done += 1;
        }
    }
    summary.total = state->count;
    summary.avg = summary.total == 0 ? 0 : (int)(score_total / summary.total);
    summary.target = state->target;
    if (state->target > 0) {
        long long scaled = summary.planned * 10000LL / state->target;
        if (scaled > 10000LL) {
            scaled = 10000LL;
        }
        summary.progress = (int)scaled;
    }
    Exercise *best = best_record(state);
    if (best == NULL) {
        copy_text(summary.top, ID_MAX, "-");
    } else {
        copy_text(summary.top, ID_MAX, best->id);
    }
    return summary;
}

void format_stats(State *state, char *out) {
    Summary summary = summarize(state);
    snprintf(out, OUT_MAX,
             "STATS total=%d planned=%lld done=%d sessions=%d reps=%lld "
             "avg=%d target=%d progress=%d top=%s",
             summary.total, summary.planned, summary.done,
             summary.sessions, summary.reps, summary.avg,
             summary.target, summary.progress, summary.top);
}

int recovery_days(State *state) {
    int days = state->target >= 300 ? 2 : 1;
    if (strcmp(state->sport, "SWIM") == 0 ||
        strcmp(state->sport, "HIIT") == 0) {
        days += 1;
    }
    if (days > 3) {
        days = 3;
    }
    return days;
}

int format_tips(State *state, char lines[][OUT_MAX]) {
    int percent = 5;
    if (strcmp(state->goal, "BULK") == 0) {
        percent = 8;
    } else if (strcmp(state->goal, "ENDURANCE") == 0) {
        percent = 6;
    } else if (strcmp(state->goal, "RECOVERY") == 0) {
        percent = 3;
    }
    int days = recovery_days(state);
    snprintf(lines[0], OUT_MAX, "TIP warmup 10min mobility before %s",
             state->sport);
    snprintf(lines[1], OUT_MAX, "TIP load cap %d%% weekly increase", percent);
    snprintf(lines[2], OUT_MAX, "TIP recovery %d days per week", days);
    return 3;
}
