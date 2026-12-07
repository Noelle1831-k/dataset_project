#include "common.h"

void out_init(Output *output) {
    output->count = 0;
}

void out_add(Output *output, const char *text) {
    if (output->count >= MAX_OUTPUT_LINES) {
        return;
    }
    snprintf(output->lines[output->count], MAX_LINE, "%s", text);
    output->count += 1;
}

static int64_t met_median(const Profile *profile) {
    if (profile->sessions == 0) {
        return 0;
    }
    int64_t target = (profile->sessions - 1) / 2;
    int64_t seen = 0;
    for (int effort = 1; effort <= 5; ++effort) {
        seen += profile->effort_hist[effort];
        if (seen > target) {
            return effort;
        }
    }
    return 0;
}

static const char *met_leading_muscle(const Profile *profile) {
    static const char *const order[5] = {"cardio", "core", "full", "lower", "upper"};
    static char best[16];
    int64_t best_value = -1;
    snprintf(best, sizeof(best), "%s", "none");
    for (int index = 0; index < 5; ++index) {
        int muscle = dom_muscle_index(order[index]);
        int64_t value = profile->muscle_points[muscle];
        if (value > best_value) {
            snprintf(best, sizeof(best), "%s", order[index]);
            best_value = value;
        }
    }
    return best_value > 0 ? best : "none";
}

void met_report(Output *output, const Profile *profile) {
    int64_t average = 0;
    if (profile->sessions > 0) {
        average = profile->total_effort * 10 / profile->sessions;
    }
    char text[MAX_LINE];
    snprintf(text, sizeof(text),
             "REPORT user=%s sessions=%lld points=%lld minutes=%lld reps=%lld "
             "avg_effort_x10=%lld median_effort=%lld top_muscle=%s",
             profile->user, (long long)profile->sessions, (long long)profile->points,
             (long long)profile->total_minutes, (long long)profile->total_reps,
             (long long)average, (long long)met_median(profile),
             met_leading_muscle(profile));
    out_add(output, text);
}

void met_leaderboard(Output *output, const char *metric, const RankRow *rows, int count) {
    char text[MAX_LINE];
    snprintf(text, sizeof(text), "LEADERBOARD metric=%s count=%d", metric, count);
    out_add(output, text);
    for (int index = 0; index < count; ++index) {
        snprintf(text, sizeof(text), "RANK pos=%d user=%s value=%lld",
                 rows[index].position, rows[index].profile.user,
                 (long long)rows[index].value);
        out_add(output, text);
    }
}
