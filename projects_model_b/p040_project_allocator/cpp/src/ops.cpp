#include "common.hpp"

using namespace std;

namespace engine {
namespace {
bool optional_int(const map<string, string> &args, const string &key,
                  i64 low, i64 high, i64 &value) {
    auto found = args.find(key);
    if (found == args.end()) {
        value = low;
        return true;
    }
    return lex_parse_int(found->second, low, high, value);
}

bool parse_optional_step(const map<string, string> &args, i64 &steps) {
    auto found = args.find("steps");
    if (found == args.end()) {
        steps = 1;
        return true;
    }
    return lex_parse_int(found->second, 1, 1000, steps);
}
} // namespace

vector<string> OperationEngine::init(const vector<string> &tokens) {
    map<string, string> args;
    if (!lex_collect_args(tokens, {"budget", "deadline"}, args) ||
        !lex_require(args, {"budget", "deadline"})) {
        return {"ERR INIT ARG"};
    }
    i64 budget = 0;
    i64 deadline = 0;
    if (!lex_parse_int(args["budget"], 1, 1000000000LL, budget) ||
        !lex_parse_int(args["deadline"], 1, 1000, deadline)) {
        return {"ERR INIT ARG"};
    }
    if (registry.has_project()) {
        return {"ERR INIT EXISTS"};
    }
    journal.capture(registry.state);
    registry.reset(dom_project(budget, deadline));
    ostringstream out;
    out << "OK INIT budget=" << budget << " deadline=" << deadline;
    return {out.str()};
}

vector<string> OperationEngine::role(const vector<string> &tokens) {
    map<string, string> args;
    if (!lex_collect_args(tokens, {"name", "skill", "rate"}, args) ||
        !lex_require(args, {"name", "skill", "rate"})) {
        return {"ERR ROLE ARG"};
    }
    i64 skill = 0;
    i64 rate = 0;
    if (!lex_valid_name(args["name"]) ||
        !lex_parse_int(args["skill"], 1, 20, skill) ||
        !lex_parse_int(args["rate"], 0, 100, rate)) {
        return {"ERR ROLE ARG"};
    }
    if (!registry.has_project()) {
        return {"ERR ROLE INIT"};
    }
    if (registry.role(args["name"]) != nullptr) {
        return {"ERR ROLE EXISTS"};
    }
    journal.capture(registry.state);
    registry.add_role(dom_role(args["name"], skill, rate));
    ostringstream out;
    out << "OK ROLE name=" << args["name"] << " skill=" << skill
        << " rate=" << rate;
    return {out.str()};
}

vector<string> OperationEngine::assign(const vector<string> &tokens) {
    map<string, string> args;
    if (!lex_collect_args(tokens, {"id", "role", "effort", "priority", "dep"},
                          args) ||
        !lex_require(args, {"id", "role", "effort", "priority"})) {
        return {"ERR ASSIGN ARG"};
    }
    i64 effort = 0;
    i64 priority = 0;
    string dep = args.count("dep") ? args["dep"] : "-";
    if (!lex_valid_name(args["id"]) || !lex_valid_name(args["role"]) ||
        !lex_parse_int(args["effort"], 1, 1000, effort) ||
        !lex_parse_int(args["priority"], 1, 5, priority)) {
        return {"ERR ASSIGN ARG"};
    }
    if (!registry.has_project()) {
        return {"ERR ASSIGN INIT"};
    }
    if (registry.task(args["id"]) != nullptr) {
        return {"ERR ASSIGN ID"};
    }
    if (registry.role(args["role"]) == nullptr) {
        return {"ERR ASSIGN ROLE"};
    }
    if (dep != "-") {
        if (!lex_valid_name(dep) || dep == args["id"] ||
            registry.task(dep) == nullptr) {
            return {"ERR ASSIGN DEP"};
        }
    } else {
        dep.clear();
    }
    journal.capture(registry.state);
    registry.add_task(dom_task(args["id"], args["role"], effort, priority, dep));
    ostringstream out;
    out << "OK ASSIGN id=" << args["id"] << " role=" << args["role"]
        << " effort=" << effort << " priority=" << priority
        << " dep=" << (dep.empty() ? "-" : dep);
    return {out.str()};
}

void OperationEngine::run_tick(State &state, i64 tick_number) {
    map<string, i64> used;
    for (const auto &entry : state.roles) {
        used[entry.first] = 0;
    }
    vector<Task *> eligible;
    for (auto &entry : state.tasks) {
        Task &task = entry.second;
        if (!task.done && dom_dependency_ready(task, state.tasks)) {
            eligible.push_back(&task);
        }
    }
    sort(eligible.begin(), eligible.end(), [](const Task *left, const Task *right) {
        if (left->priority != right->priority) {
            return left->priority > right->priority;
        }
        return left->tid < right->tid;
    });
    for (Task *task : eligible) {
        Role &role_entity = state.roles[task->role];
        i64 available = role_entity.skill - used[role_entity.name];
        if (available <= 0) {
            continue;
        }
        i64 affordable = task->remaining;
        if (role_entity.rate > 0) {
            affordable = (state.project.budget - state.project.spent) /
                         role_entity.rate;
        }
        i64 units = min(available, min(task->remaining, max<i64>(0, affordable)));
        if (units <= 0) {
            continue;
        }
        task->remaining -= units;
        used[role_entity.name] += units;
        role_entity.worked += units;
        state.project.spent += units * role_entity.rate;
        if (task->remaining == 0) {
            task->done = true;
            task->done_at = tick_number;
        }
    }
}

vector<string> OperationEngine::advance(const vector<string> &tokens) {
    map<string, string> args;
    if (!lex_collect_args(tokens, {"ticks"}, args) ||
        !lex_require(args, {"ticks"})) {
        return {"ERR ADVANCE ARG"};
    }
    i64 ticks = 0;
    if (!lex_parse_int(args["ticks"], 1, 100, ticks)) {
        return {"ERR ADVANCE ARG"};
    }
    if (!registry.has_project()) {
        return {"ERR ADVANCE INIT"};
    }
    journal.capture(registry.state);
    State &state = registry.state;
    for (i64 offset = 0; offset < ticks; ++offset) {
        run_tick(state, state.project.elapsed + 1);
        state.project.elapsed += 1;
    }
    Counts counts = registry.counts();
    ostringstream out;
    out << "OK ADVANCE elapsed=" << state.project.elapsed << "/"
        << state.project.deadline << " spent=" << state.project.spent << "/"
        << state.project.budget << " done=" << counts.done << "/"
        << counts.total;
    return {out.str()};
}

vector<string> OperationEngine::undo(const vector<string> &tokens) {
    map<string, string> args;
    if (!lex_collect_args(tokens, {"steps"}, args)) {
        return {"ERR UNDO ARG"};
    }
    i64 steps = 1;
    if (!parse_optional_step(args, steps)) {
        return {"ERR UNDO ARG"};
    }
    if (journal.depth() == 0) {
        return {"ERR UNDO EMPTY"};
    }
    if (!journal.can_restore(steps)) {
        return {"ERR UNDO RANGE"};
    }
    State restored = journal.restore(steps);
    registry.replace(restored);
    i64 elapsed = restored.has_project ? restored.project.elapsed : 0;
    ostringstream out;
    out << "OK UNDO steps=" << steps << " elapsed=" << elapsed;
    return {out.str()};
}

vector<string> OperationEngine::filter(const vector<string> &tokens) {
    map<string, string> args;
    if (!lex_collect_args(tokens, {"status", "role", "id", "min_priority",
                                   "effort_min", "effort_max", "sort"}, args)) {
        return {"ERR FILTER ARG"};
    }
    string status = args.count("status") ? args["status"] : "all";
    if (!dom_valid_status(status)) {
        return {"ERR FILTER ARG"};
    }
    string role_name = args.count("role") ? args["role"] : "";
    string tid = args.count("id") ? args["id"] : "";
    i64 min_priority = 1;
    i64 effort_min = 0;
    i64 effort_max = 1000;
    if (!optional_int(args, "min_priority", 1, 5, min_priority) ||
        !optional_int(args, "effort_min", 0, 1000, effort_min) ||
        !optional_int(args, "effort_max", 0, 1000, effort_max) ||
        effort_min > effort_max) {
        return {"ERR FILTER ARG"};
    }
    if ((!role_name.empty() && !lex_valid_name(role_name)) ||
        (!tid.empty() && !lex_valid_name(tid))) {
        return {"ERR FILTER ARG"};
    }
    if (!registry.has_project()) {
        return {"ERR FILTER INIT"};
    }
    string sort_key = args.count("sort") ? args["sort"] : "priority";
    if (sort_key != "priority" && sort_key != "id" &&
        sort_key != "remaining" && sort_key != "status") {
        return {"ERR FILTER ARG"};
    }
    vector<Task> found = srch_filter(registry.state, status, role_name, tid,
                                     min_priority, effort_min, effort_max,
                                     sort_key);
    vector<string> lines;
    ostringstream head;
    head << "OK FILTER count=" << found.size();
    lines.push_back(head.str());
    for (const Task &task : found) {
        lines.push_back(srch_render(registry.state, task));
    }
    lines.push_back("END");
    return lines;
}

vector<string> OperationEngine::report(const vector<string> &tokens) {
    map<string, string> args;
    if (!lex_collect_args(tokens, {}, args)) {
        return {"ERR REPORT ARG"};
    }
    if (!registry.has_project()) {
        return {"ERR REPORT INIT"};
    }
    return met_report(registry.state);
}

} // namespace engine
