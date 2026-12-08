#include "common.h"

static bool fields_ok(const LexCommand *cmd, const char *const *required,
                      int required_count, const char *const *optional,
                      int optional_count)
{
    return lex_require(cmd, required, required_count, optional, optional_count);
}

StatusCode ops_init(Registry *registry, const LexCommand *cmd, char *out, size_t cap)
{
    static const char *const required[] = {"athlete", "sport", "equipment"};
    if (!fields_ok(cmd, required, 3, NULL, 0)) {
        return ST_BAD_ARG;
    }
    const char *id = lex_get(cmd, "athlete");
    const char *sport = lex_get(cmd, "sport");
    const char *equipment = lex_get(cmd, "equipment");
    if (!dom_valid_athlete_id(id) || !dom_is_sport(sport)
        || !dom_is_equipment(equipment)) {
        return ST_BAD_ARG;
    }
    if (reg_find_athlete(registry, id) != NULL) {
        return ST_DUP;
    }
    Athlete athlete;
    dom_build_athlete(&athlete, id, sport, equipment);
    if (!reg_add_athlete(registry, &athlete)) {
        return ST_CAP;
    }
    snprintf(out, cap, "OK INIT athlete=%s sport=%s equipment=%s",
             id, sport, equipment);
    return ST_OK;
}

StatusCode ops_plan(Registry *registry, const LexCommand *cmd, char *out, size_t cap)
{
    static const char *const required[] = {
        "athlete", "goal", "readiness", "minutes"
    };
    if (!fields_ok(cmd, required, 4, NULL, 0)) {
        return ST_BAD_ARG;
    }
    const char *athlete_id = lex_get(cmd, "athlete");
    Athlete *athlete = reg_find_athlete(registry, athlete_id);
    if (athlete == NULL) {
        return ST_NOT_FOUND;
    }
    const char *goal = lex_get(cmd, "goal");
    if (!dom_is_goal(goal)) {
        return ST_BAD_ARG;
    }
    int64_t readiness = 0;
    int64_t minutes = 0;
    if (!lex_decode_int(cmd, "readiness", 0, 100, &readiness)
        || !lex_decode_int(cmd, "minutes", 10, 240, &minutes)) {
        return ST_BAD_ARG;
    }
    char plan_id[PLAN_ID_CAP];
    if (!reg_issue_plan_id(registry, plan_id, sizeof(plan_id))) {
        return ST_CAP;
    }
    Plan plan;
    dom_build_plan(&plan, plan_id, athlete->id, goal, readiness, minutes,
                   athlete->equipment);
    if (!reg_add_plan(registry, &plan)) {
        return ST_CAP;
    }
    snprintf(out, cap,
             "OK PLAN id=%s athlete=%s goal=%s sets=%d reps=%d target=%lld",
             plan.id, plan.athlete_id, plan.goal, plan.sets, plan.reps,
             (long long)plan.target);
    return ST_OK;
}

StatusCode ops_complete(Registry *registry, Journal *journal,
                        const LexCommand *cmd, char *out, size_t cap)
{
    static const char *const required[] = {"athlete", "session", "effort"};
    if (!fields_ok(cmd, required, 3, NULL, 0)) {
        return ST_BAD_ARG;
    }
    const char *athlete_id = lex_get(cmd, "athlete");
    const char *session_id = lex_get(cmd, "session");
    Athlete *athlete = reg_find_athlete(registry, athlete_id);
    if (athlete == NULL) {
        return ST_NOT_FOUND;
    }
    Plan *plan = reg_find_plan(registry, session_id);
    if (plan == NULL || strcmp(plan->athlete_id, athlete->id) != 0) {
        return ST_NOT_FOUND;
    }
    if (plan->status != PLAN_PENDING) {
        return ST_STATE;
    }
    int64_t effort = 0;
    if (!lex_decode_int(cmd, "effort", 0, 100, &effort)) {
        return ST_BAD_ARG;
    }
    if (!jrn_record(journal, athlete, plan->id)) {
        return ST_CAP;
    }
    int64_t quality = 50 + effort / 2;
    int64_t score = (plan->target * quality) / 100
                    + ((int64_t)plan->sets * (int64_t)plan->reps) / 4;
    athlete->total += score;
    athlete->fatigue += 3 + (int)(effort / 20);
    if (athlete->fatigue > 100) {
        athlete->fatigue = 100;
    }
    athlete->completed++;
    plan->score = score;
    plan->status = PLAN_COMPLETED;
    snprintf(out, cap,
             "OK COMPLETE athlete=%s session=%s score=%lld total=%lld fatigue=%d",
             athlete->id, plan->id, (long long)score, (long long)athlete->total,
             athlete->fatigue);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal,
                        const LexCommand *cmd, char *out, size_t cap)
{
    static const char *const required[] = {"athlete", "steps"};
    if (!fields_ok(cmd, required, 2, NULL, 0)) {
        return ST_BAD_ARG;
    }
    const char *athlete_id = lex_get(cmd, "athlete");
    Athlete *athlete = reg_find_athlete(registry, athlete_id);
    if (athlete == NULL) {
        return ST_NOT_FOUND;
    }
    int64_t steps = 0;
    if (!lex_decode_int(cmd, "steps", 1, 10, &steps)) {
        return ST_BAD_ARG;
    }
    Snapshot snapshots[10];
    int restored = jrn_take_last(journal, athlete->id, (int)steps,
                                 snapshots, 10);
    if (restored == 0) {
        return ST_EMPTY;
    }
    jrn_replay(athlete, snapshots, restored, registry);
    snprintf(out, cap,
             "OK ROLLBACK athlete=%s restored=%d total=%lld fatigue=%d",
             athlete->id, restored, (long long)athlete->total, athlete->fatigue);
    return ST_OK;
}

StatusCode ops_inspect(Registry *registry, const LexCommand *cmd, char *out, size_t cap)
{
    static const char *const optional[] = {"athlete", "session"};
    if (!fields_ok(cmd, NULL, 0, optional, 2) || cmd->count != 1) {
        return ST_BAD_ARG;
    }
    const char *athlete_id = lex_get(cmd, "athlete");
    if (athlete_id != NULL) {
        Athlete *athlete = reg_find_athlete(registry, athlete_id);
        if (athlete == NULL) {
            return ST_NOT_FOUND;
        }
        int pending = reg_pending_count(registry, athlete->id);
        snprintf(out, cap,
                 "OK INSPECT athlete=%s sport=%s equipment=%s total=%lld "
                 "fatigue=%d completed=%d pending=%d",
                 athlete->id, athlete->sport, athlete->equipment,
                 (long long)athlete->total, athlete->fatigue,
                 athlete->completed, pending);
        return ST_OK;
    }
    const char *session_id = lex_get(cmd, "session");
    Plan *plan = reg_find_plan(registry, session_id);
    if (plan == NULL) {
        return ST_NOT_FOUND;
    }
    snprintf(out, cap,
             "OK INSPECT session=%s athlete=%s goal=%s status=%s score=%lld",
             plan->id, plan->athlete_id, plan->goal,
             plan->status == PLAN_COMPLETED ? "COMPLETED" : "PENDING",
             (long long)plan->score);
    return ST_OK;
}
