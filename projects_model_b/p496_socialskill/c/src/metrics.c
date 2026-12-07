#include "common.h"

void out_addf(Lines *lines, const char *format, ...) {
    va_list args;
    if (lines->count >= MAX_LINES) return;
    va_start(args, format);
    vsnprintf(lines->text[lines->count], LINE_SIZE, format, args);
    va_end(args);
    lines->count += 1;
}

static i64 met_average(const i64 *values, int count) {
    i64 total = 0;
    int i;
    if (count == 0) return 0;
    for (i = 0; i < count; ++i) total += values[i];
    return total / count;
}

static i64 met_median(i64 *values, int count) {
    int i;
    int middle;
    if (count == 0) return 0;
    for (i = 1; i < count; ++i) {
        i64 value = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > value) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = value;
    }
    middle = count / 2;
    if (count % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

static const char *met_advice(i64 pct) {
    if (pct < 2500) return "START_SMALL";
    if (pct < 5000) return "BUILD_ROUTINE";
    if (pct < 7500) return "SEEK_FEEDBACK";
    return "SHARE_EXPERIENCE";
}

StatusCode met_report(const Registry *registry, const char *uid, Lines *lines) {
    const User *user = reg_at(registry, uid, &(StatusCode){ST_OK});
    i64 total;
    i64 goal_total;
    i64 total_pct;
    i64 weak_pct;
    i64 gap;
    int weak;
    int i;
    i64 totals[MAX_USERS];
    if (user == NULL) return ST_NOUSER;
    total = dom_total_points(user);
    goal_total = dom_total_goal(user);
    total_pct = dom_skill_pct(total, goal_total);
    out_addf(lines, "USER %s %s focus=%s level=%s", user->uid, user->name,
             user->focus, dom_level(total));
    for (i = 0; i < SKILL_COUNT; ++i) {
        i64 pct = dom_skill_pct(user->points[i], user->goals[i]);
        out_addf(lines, "SKILL %s pts=%" PRId64 " goal=%" PRId64 " pct=%" PRId64,
                 SKILL_NAMES[i], user->points[i], user->goals[i], pct);
    }
    out_addf(lines, "TOTAL pts=%" PRId64 " goal=%" PRId64 " pct=%" PRId64,
             total, goal_total, total_pct);
    weak = dom_weakest_index(user, &weak_pct);
    gap = user->goals[weak] - user->points[weak];
    if (gap < 0) gap = 0;
    out_addf(lines, "FOCUS %s gap=%" PRId64 " pct=%" PRId64,
             SKILL_NAMES[weak], gap, weak_pct);
    out_addf(lines, "ADVICE %s %s", SKILL_NAMES[weak], met_advice(weak_pct));
    for (i = 0; i < registry->count; ++i) totals[i] = dom_total_points(&registry->users[i]);
    out_addf(lines, "COMMUNITY members=%d mean=%" PRId64 " median=%" PRId64,
             registry->count, met_average(totals, registry->count),
             met_median(totals, registry->count));
    return ST_OK;
}
