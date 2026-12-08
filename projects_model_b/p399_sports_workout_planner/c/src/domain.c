#include "common.h"

const char *const DOM_SPORTS[4] = {"RUN", "SWIM", "CYCLE", "LIFT"};
const char *const DOM_GOALS[3] = {"ENDURANCE", "POWER", "RECOVERY"};
const char *const DOM_METRICS[3] = {"VOLUME", "STRAIN", "SESSIONS"};

static void dom_copy(char *target, const char *source, size_t capacity)
{
    size_t length = strlen(source);
    if (length >= capacity) {
        length = capacity - 1;
    }
    memcpy(target, source, length);
    target[length] = '\0';
}

void dom_plan_init(Plan *plan, const char *id, const char *sport,
                   const char *goal, int weeks, int weekly)
{
    memset(plan, 0, sizeof(*plan));
    dom_copy(plan->id, id, ID_CAP);
    dom_copy(plan->sport, sport, WORD_CAP);
    dom_copy(plan->goal, goal, WORD_CAP);
    plan->weeks = weeks;
    plan->weekly = weekly;
    plan->session_count = 0;
}

void dom_make_session(int seq, int sets, int reps, int load, int rpe,
                      Session *out)
{
    out->seq = seq;
    out->sets = sets;
    out->reps = reps;
    out->load = load;
    out->rpe = rpe;
    out->volume = (i64)sets * reps * load;
    out->strain = out->volume * rpe;
}

i64 dom_capacity(const Plan *plan)
{
    return (i64)plan->weeks * plan->weekly;
}

const char *dom_status(const Plan *plan)
{
    i64 total = 0;
    i64 average;
    int index;
    if (plan->session_count == 0) {
        return "BASE";
    }
    for (index = 0; index < plan->session_count; ++index) {
        total += plan->sessions[index].strain;
    }
    average = total / plan->session_count;
    if (average >= 3000) {
        return "PEAK";
    }
    if (average >= 1200) {
        return "BUILD";
    }
    return "RECOVERY";
}

const char *dom_tip(const Plan *plan)
{
    const char *status = dom_status(plan);
    if (strcmp(status, "PEAK") == 0) {
        return "DELOAD_AND_MOBILITY";
    }
    if (strcmp(status, "BUILD") == 0) {
        return "PROGRESSIVE_OVERLOAD";
    }
    if (strcmp(status, "RECOVERY") == 0) {
        return "TECHNIQUE_FIRST";
    }
    return "FOUNDATION_CONSISTENCY";
}
