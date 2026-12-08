#include "common.hpp"
using namespace std;
using namespace engine;

Snapshot State::snapshot() const {
    Snapshot snap = registry.snapshot(budget, capacity, initialized);
    return snap;
}

void State::restore(const Snapshot& snap) {
    registry.restore(snap);
    budget = snap.budget;
    capacity = snap.capacity;
    initialized = snap.initialized;
}

Result OperationEngine::fail(Status status) const { return Result{status, {}}; }
Result OperationEngine::ok(vector<string> lines) const { return Result{Status::Ok, std::move(lines)}; }

Result OperationEngine::initialize(i64 budget, i64 capacity) {
    state_ = State{};
    state_.budget = budget;
    state_.capacity = capacity;
    state_.initialized = true;
    journal_.clear();
    return ok({"OK INIT budget=" + to_string(budget) + " capacity=" + to_string(capacity)});
}

Result OperationEngine::hire(const string& eid, const string& role, i64 skill, i64 salary) {
    if (!state_.initialized) return fail(Status::State);
    if (state_.registry.contains(eid)) return fail(Status::Dup);
    if (state_.registry.count() >= static_cast<size_t>(state_.capacity)) return fail(Status::Capacity);
    i64 cost = salary * 2;
    if (cost > state_.budget) return fail(Status::Budget);
    auto employee = build_employee(eid, role, skill, salary);
    if (!employee) return fail(Status::BadArg);
    Snapshot saved = state_.snapshot();
    state_.budget -= cost;
    state_.registry.add(*employee);
    journal_.record(saved);
    vector<string> lines = {"OK HIRE id=" + eid + " role=" + role + " skill=" + to_string(skill) +
        " salary=" + to_string(salary) + " cost=" + to_string(cost) + " budget=" + to_string(state_.budget)};
    if (employee->satisfaction < 60) lines.push_back("ALERT id=" + eid + " code=LOW_SAT");
    return ok(lines);
}

Result OperationEngine::train(const string& eid, i64 points) {
    if (!state_.initialized) return fail(Status::State);
    Employee* employee = state_.registry.get(eid);
    if (employee == nullptr) return fail(Status::NotFound);
    i64 cost = points * 10;
    if (cost > state_.budget) return fail(Status::Budget);
    Snapshot saved = state_.snapshot();
    state_.budget -= cost;
    employee->skill = min<i64>(100, employee->skill + points);
    employee->satisfaction = min<i64>(100, employee->satisfaction + points / 2);
    employee->trained += points;
    journal_.record(saved);
    vector<string> lines = {"OK TRAIN id=" + eid + " skill=" + to_string(employee->skill) +
        " sat=" + to_string(employee->satisfaction) + " cost=" + to_string(cost) +
        " budget=" + to_string(state_.budget)};
    if (employee->skill == 100) lines.push_back("ALERT id=" + eid + " code=SKILL_MAX");
    return ok(lines);
}

Result OperationEngine::assign(const string& eid, const string& task, i64 load) {
    if (!state_.initialized) return fail(Status::State);
    Employee* employee = state_.registry.get(eid);
    if (employee == nullptr) return fail(Status::NotFound);
    Snapshot saved = state_.snapshot();
    employee->task = task;
    employee->load = load;
    employee->assignments += 1;
    journal_.record(saved);
    vector<string> lines = {"OK ASSIGN id=" + eid + " task=" + task + " load=" + to_string(load) +
        " perf=" + to_string(employee->performance()) + " status=" + employee->status()};
    if (load > 80) lines.push_back("ALERT id=" + eid + " code=OVERLOAD");
    return ok(lines);
}

Result OperationEngine::review(const string& eid, i64 rating) {
    if (!state_.initialized) return fail(Status::State);
    Employee* employee = state_.registry.get(eid);
    if (employee == nullptr) return fail(Status::NotFound);
    Snapshot saved = state_.snapshot();
    employee->rating = rating;
    employee->satisfaction = (employee->satisfaction + rating) / 2;
    journal_.record(saved);
    return ok({"OK REVIEW id=" + eid + " rating=" + to_string(rating) +
        " sat=" + to_string(employee->satisfaction) + " perf=" + to_string(employee->performance()) +
        " status=" + employee->status()});
}

Result OperationEngine::rollback(i64 steps) {
    Snapshot target;
    if (!journal_.rewind(steps, target)) return fail(Status::Journal);
    Snapshot before = state_.snapshot();
    state_.restore(target);
    journal_.record(before);
    return ok({"OK ROLLBACK steps=" + to_string(steps) + " count=" +
        to_string(state_.registry.count()) + " budget=" + to_string(state_.budget)});
}

Result OperationEngine::report_summary() const {
    if (!state_.initialized) return fail(Status::State);
    return ok(summary_lines(state_));
}

Result OperationEngine::report_employee(const string& eid) const {
    if (!state_.initialized) return fail(Status::State);
    const Employee* employee = state_.registry.get(eid);
    if (employee == nullptr) return fail(Status::NotFound);
    return ok(employee_lines(*employee));
}

Result OperationEngine::report_filter(const FilterSpec& spec) const {
    if (!state_.initialized) return fail(Status::State);
    return ok(filter_lines(filter_employees(state_.registry.all(), spec)));
}

Result OperationEngine::report_leader(const LeaderSpec& spec) const {
    if (!state_.initialized) return fail(Status::State);
    return ok(leader_lines(leaderboard(state_.registry.all(), spec), spec));
}

string engine::status_code(Status status) {
    switch (status) {
        case Status::Syntax: return "SYNTAX";
        case Status::BadArg: return "ARG";
        case Status::Range: return "RANGE";
        case Status::State: return "STATE";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Dup: return "DUP";
        case Status::Capacity: return "CAPACITY";
        case Status::Budget: return "BUDGET";
        case Status::Journal: return "JOURNAL";
        default: return "OK";
    }
}
