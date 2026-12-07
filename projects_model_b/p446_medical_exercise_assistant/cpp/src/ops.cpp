#include "common.hpp"
using namespace std;
using namespace engine;

string OperationEngine::define(const Args& args) {
    string bad = check_keys(args, {"ex", "condition", "level", "reps", "hold",
        "impact", "name"}, {"ex", "condition", "level", "reps", "hold",
        "impact"});
    if (!bad.empty()) return bad;
    TextArg ex = read_text(args, "ex", true);
    TextArg condition = read_text(args, "condition", true);
    if (!ex.ok || !condition.ok) return ex.ok ? condition.error : ex.error;
    IntArg level = read_int(args, "level", true, 0, 1, 5);
    IntArg reps = read_int(args, "reps", true, 0, 1, 50);
    IntArg hold = read_int(args, "hold", true, 0, 0, 60);
    IntArg impact = read_int(args, "impact", true, 0, 0, 100);
    if (!level.ok || !reps.ok || !hold.ok || !impact.ok) {
        if (!level.ok) return level.error;
        if (!reps.ok) return reps.error;
        if (!hold.ok) return hold.error;
        return impact.error;
    }
    TextArg name = read_text(args, "name", false);
    if (!name.ok) return name.error;
    if (registry_.get_exercise(ex.value) != nullptr) return "ERR DUPLICATE";
    Exercise item;
    if (!build_exercise(ex.value, name.present ? name.value : "", condition.value,
            level.value, reps.value, hold.value, impact.value, item)) {
        return "ERR ARG";
    }
    journal_.record(registry_);
    registry_.add_exercise(item);
    return "OK DEFINED ex=" + ex.value;
}

string OperationEngine::enroll(const Args& args) {
    string bad = check_keys(args, {"patient", "ex", "days", "goal"},
        {"patient", "ex", "days", "goal"});
    if (!bad.empty()) return bad;
    TextArg patient = read_text(args, "patient", true);
    TextArg ex = read_text(args, "ex", true);
    IntArg days = read_int(args, "days", true, 0, 1, 90);
    IntArg goal = read_int(args, "goal", true, 0, 1, 50);
    if (!patient.ok || !ex.ok || !days.ok || !goal.ok) {
        if (!patient.ok) return patient.error;
        if (!ex.ok) return ex.error;
        if (!days.ok) return days.error;
        return goal.error;
    }
    if (registry_.get_exercise(ex.value) == nullptr) return "ERR NOT_FOUND";
    if (registry_.get_plan(patient.value) != nullptr) return "ERR STATE";
    Enrollment plan;
    plan.patient = patient.value;
    plan.ex_id = ex.value;
    plan.days = days.value;
    plan.goal = goal.value;
    journal_.record(registry_);
    registry_.add_plan(plan);
    return "OK ENROLLED patient=" + patient.value + " ex=" + ex.value;
}

string OperationEngine::log_session(const Args& args) {
    string bad = check_keys(args, {"patient", "ex", "reps", "pain", "adherence"},
        {"patient", "ex", "reps", "pain", "adherence"});
    if (!bad.empty()) return bad;
    TextArg patient = read_text(args, "patient", true);
    TextArg ex = read_text(args, "ex", true);
    IntArg reps = read_int(args, "reps", true, 0, 0, 200);
    IntArg pain = read_int(args, "pain", true, 0, 0, 10);
    IntArg adherence = read_int(args, "adherence", true, 0, 0, 100);
    if (!patient.ok || !ex.ok || !reps.ok || !pain.ok || !adherence.ok) {
        if (!patient.ok) return patient.error;
        if (!ex.ok) return ex.error;
        if (!reps.ok) return reps.error;
        if (!pain.ok) return pain.error;
        return adherence.error;
    }
    const Enrollment* plan = registry_.get_plan(patient.value);
    if (plan == nullptr) return "ERR NOT_FOUND";
    if (plan->ex_id != ex.value) return "ERR STATE";
    Session item;
    item.patient = patient.value;
    item.ex_id = ex.value;
    item.reps = reps.value;
    item.pain = pain.value;
    item.adherence = adherence.value;
    journal_.record(registry_);
    registry_.add_session(item);
    i64 count = static_cast<i64>(registry_.sessions_for(patient.value).size());
    return "OK LOGGED patient=" + patient.value + " sessions=" + to_string(count);
}

vector<string> OperationEngine::alerts_for(const string& patient) const {
    Stats stats = summarize(registry_, patient);
    vector<string> codes;
    if (!stats.found || stats.empty) return codes;
    if (stats.pain_tenths >= 70) codes.push_back("PAIN");
    if (stats.adherence < 60) codes.push_back("ADHERENCE");
    if (stats.completion < 50) codes.push_back("COMPLETION");
    return codes;
}
