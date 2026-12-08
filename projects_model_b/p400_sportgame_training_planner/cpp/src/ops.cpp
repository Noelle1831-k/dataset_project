#include "common.hpp"

namespace engine {
using namespace std;

static Status validate_fields(const LexCommand &cmd,
                              initializer_list<const char *> required,
                              initializer_list<const char *> optional = {}) {
    return lex_require(cmd.fields, required, optional) ? Status::Ok : Status::BadArg;
}

Status ops_init(Registry &registry, const LexCommand &cmd, string &line) {
    if (validate_fields(cmd, {"athlete", "sport", "equipment"}) != Status::Ok) {
        return Status::BadArg;
    }
    const string *id = lex_get(cmd.fields, "athlete");
    const string *sport = lex_get(cmd.fields, "sport");
    const string *equipment = lex_get(cmd.fields, "equipment");
    if (!dom_valid_athlete_id(*id) || !dom_is_sport(*sport)
        || !dom_is_equipment(*equipment)) {
        return Status::BadArg;
    }
    if (reg_find_athlete(registry, *id) != nullptr) {
        return Status::Dup;
    }
    reg_add_athlete(registry, dom_build_athlete(*id, *sport, *equipment));
    char buffer[160];
    snprintf(buffer, sizeof(buffer),
             "OK INIT athlete=%s sport=%s equipment=%s",
             id->c_str(), sport->c_str(), equipment->c_str());
    line = buffer;
    return Status::Ok;
}

Status ops_plan(Registry &registry, const LexCommand &cmd, string &line) {
    if (validate_fields(cmd, {"athlete", "goal", "readiness", "minutes"})
        != Status::Ok) {
        return Status::BadArg;
    }
    const string *athleteId = lex_get(cmd.fields, "athlete");
    Athlete *athlete = reg_find_athlete(registry, *athleteId);
    if (athlete == nullptr) {
        return Status::NotFound;
    }
    const string *goal = lex_get(cmd.fields, "goal");
    if (!dom_is_goal(*goal)) {
        return Status::BadArg;
    }
    i64 readiness = 0;
    i64 minutes = 0;
    if (!lex_decode_int(cmd.fields, "readiness", 0, 100, readiness)
        || !lex_decode_int(cmd.fields, "minutes", 10, 240, minutes)) {
        return Status::BadArg;
    }
    string planId = reg_issue_plan_id(registry);
    if (planId.empty()) {
        return Status::Cap;
    }
    Plan plan = dom_build_plan(planId, athlete->id, *goal, readiness,
                               minutes, athlete->equipment);
    reg_add_plan(registry, plan);
    char buffer[256];
    snprintf(buffer, sizeof(buffer),
             "OK PLAN id=%s athlete=%s goal=%s sets=%d reps=%d target=%lld",
             planId.c_str(), athlete->id.c_str(), goal->c_str(), plan.sets,
             plan.reps, static_cast<long long>(plan.target));
    line = buffer;
    return Status::Ok;
}

Status ops_complete(Registry &registry, Journal &journal, const LexCommand &cmd,
                    string &line) {
    if (validate_fields(cmd, {"athlete", "session", "effort"}) != Status::Ok) {
        return Status::BadArg;
    }
    const string *athleteId = lex_get(cmd.fields, "athlete");
    const string *sessionId = lex_get(cmd.fields, "session");
    Athlete *athlete = reg_find_athlete(registry, *athleteId);
    if (athlete == nullptr) {
        return Status::NotFound;
    }
    Plan *plan = reg_find_plan(registry, *sessionId);
    if (plan == nullptr || plan->athleteId != athlete->id) {
        return Status::NotFound;
    }
    if (plan->status != "PENDING") {
        return Status::State;
    }
    i64 effort = 0;
    if (!lex_decode_int(cmd.fields, "effort", 0, 100, effort)) {
        return Status::BadArg;
    }
    if (!jrn_record(journal, *athlete, plan->id)) {
        return Status::Cap;
    }
    i64 quality = 50 + effort / 2;
    i64 score = (plan->target * quality) / 100
                + static_cast<i64>(plan->sets * plan->reps) / 4;
    athlete->total += score;
    int fatigue = athlete->fatigue + 3 + static_cast<int>(effort / 20);
    athlete->fatigue = fatigue > 100 ? 100 : fatigue;
    athlete->completed += 1;
    plan->score = score;
    plan->status = "COMPLETED";
    char buffer[256];
    snprintf(buffer, sizeof(buffer),
             "OK COMPLETE athlete=%s session=%s score=%lld total=%lld fatigue=%d",
             athlete->id.c_str(), plan->id.c_str(),
             static_cast<long long>(score),
             static_cast<long long>(athlete->total), athlete->fatigue);
    line = buffer;
    return Status::Ok;
}

Status ops_rollback(Registry &registry, Journal &journal, const LexCommand &cmd,
                    string &line) {
    if (validate_fields(cmd, {"athlete", "steps"}) != Status::Ok) {
        return Status::BadArg;
    }
    const string *athleteId = lex_get(cmd.fields, "athlete");
    Athlete *athlete = reg_find_athlete(registry, *athleteId);
    if (athlete == nullptr) {
        return Status::NotFound;
    }
    i64 steps = 0;
    if (!lex_decode_int(cmd.fields, "steps", 1, 10, steps)) {
        return Status::BadArg;
    }
    vector<Snapshot> snapshots = jrn_take_last(journal, athlete->id,
                                               static_cast<int>(steps));
    if (snapshots.empty()) {
        return Status::Empty;
    }
    jrn_replay(*athlete, snapshots, registry);
    char buffer[200];
    snprintf(buffer, sizeof(buffer),
             "OK ROLLBACK athlete=%s restored=%zu total=%lld fatigue=%d",
             athlete->id.c_str(), snapshots.size(),
             static_cast<long long>(athlete->total), athlete->fatigue);
    line = buffer;
    return Status::Ok;
}

Status ops_inspect(Registry &registry, const LexCommand &cmd, string &line) {
    if (validate_fields(cmd, {}, {"athlete", "session"}) != Status::Ok) {
        return Status::BadArg;
    }
    if (cmd.fields.size() != 1u) {
        return Status::BadArg;
    }
    if (cmd.fields.count("athlete") != 0) {
        const string *athleteId = lex_get(cmd.fields, "athlete");
        Athlete *athlete = reg_find_athlete(registry, *athleteId);
        if (athlete == nullptr) {
            return Status::NotFound;
        }
        int pending = reg_pending_count(registry, athlete->id);
        char buffer[256];
        snprintf(buffer, sizeof(buffer),
                 "OK INSPECT athlete=%s sport=%s equipment=%s total=%lld "
                 "fatigue=%d completed=%d pending=%d",
                 athlete->id.c_str(), athlete->sport.c_str(),
                 athlete->equipment.c_str(),
                 static_cast<long long>(athlete->total), athlete->fatigue,
                 athlete->completed, pending);
        line = buffer;
        return Status::Ok;
    }
    const string *sessionId = lex_get(cmd.fields, "session");
    Plan *plan = reg_find_plan(registry, *sessionId);
    if (plan == nullptr) {
        return Status::NotFound;
    }
    char buffer[200];
    snprintf(buffer, sizeof(buffer),
             "OK INSPECT session=%s athlete=%s goal=%s status=%s score=%lld",
             plan->id.c_str(), plan->athleteId.c_str(), plan->goal.c_str(),
             plan->status.c_str(), static_cast<long long>(plan->score));
    line = buffer;
    return Status::Ok;
}
}
