#include "common.h"

static const char *const metric_skills[4] = {
    "COMMUNICATION", "EMPATHY", "LISTENING", "RESILIENCE"
};

void res_push(Result *result, const char *line) {
    if (result->count >= RESULT_MAX) return;
    snprintf(result->lines[result->count], OUT_LINE_MAX, "%s", line);
    result->count += 1;
}

static int compare_scores(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

static int64_t metric_median(const Member *member) {
    int64_t ordered[4];
    memcpy(ordered, member->skills, sizeof(ordered));
    qsort(ordered, 4, sizeof(int64_t), compare_scores);
    return (ordered[1] + ordered[2]) / 2;
}

static void metric_extremes(const Member *member, const char **strongest, const char **weakest) {
    int strong = 0;
    int weak = 0;
    for (int index = 1; index < 4; ++index) {
        if (member->skills[index] > member->skills[strong]) strong = index;
        if (member->skills[index] < member->skills[weak]) weak = index;
    }
    *strongest = metric_skills[strong];
    *weakest = metric_skills[weak];
}

void met_report_lines(const Member *member, Result *result) {
    const char *strongest = NULL;
    const char *weakest = NULL;
    metric_extremes(member, &strongest, &weakest);
    char line[OUT_LINE_MAX];
    snprintf(line, sizeof(line),
             "REPORT id=%s name=%s track=%s sessions=%" PRId64 " total=%" PRId64
             " mean_bp=%" PRId64 " median=%" PRId64 " strongest=%s weakest=%s",
             member->id, member->name, member->track, member->sessions, dom_total(member),
             dom_total(member) * 2500, metric_median(member), strongest, weakest);
    res_push(result, line);
    for (int index = 0; index < 4; ++index) {
        snprintf(line, sizeof(line), "SKILL name=%s score=%" PRId64 " goal=%" PRId64 " achieved=%d",
                 metric_skills[index], member->skills[index], member->goals[index],
                 dom_goal_achieved(member, index) ? 1 : 0);
        res_push(result, line);
    }
}
