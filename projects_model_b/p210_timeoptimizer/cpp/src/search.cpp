#include "common.hpp"

namespace engine {

using namespace std;

namespace {

struct FilterSpec {
    string status = "any";
    int min_prio = 1;
    int max_due = DUE_MAX;
    int limit = LIMIT_MAX;
    string sort = "id";
};

FilterSpec parse_filter(const map<string, string> &values) {
    static const set<string> allowed = {"status", "min_prio", "max_due", "sort", "limit"};
    for (const auto &entry : values) {
        if (allowed.count(entry.first) == 0) throw DomainException{"ARG"};
    }
    FilterSpec spec;
    auto status = values.find("status");
    if (status != values.end()) spec.status = status->second;
    if (spec.status != "any" && spec.status != "pending" && spec.status != "done") {
        throw DomainException{"ARG"};
    }
    i64 number = 0;
    auto prio = values.find("min_prio");
    if (prio != values.end() && !lex_decode_int(prio->second, 1, 5, number)) {
        throw DomainException{"ARG"};
    }
    if (prio != values.end()) spec.min_prio = static_cast<int>(number);
    auto due = values.find("max_due");
    if (due != values.end() && !lex_decode_int(due->second, 0, DUE_MAX, number)) {
        throw DomainException{"ARG"};
    }
    if (due != values.end()) spec.max_due = static_cast<int>(number);
    auto limit = values.find("limit");
    if (limit != values.end() && !lex_decode_int(limit->second, 0, LIMIT_MAX, number)) {
        throw DomainException{"ARG"};
    }
    if (limit != values.end()) spec.limit = static_cast<int>(number);
    auto sort = values.find("sort");
    if (sort != values.end()) spec.sort = sort->second;
    if (spec.sort != "id" && spec.sort != "prio" && spec.sort != "due" && spec.sort != "dur") {
        throw DomainException{"ARG"};
    }
    return spec;
}

bool task_less(const Task &left, const Task &right, const string &mode) {
    if (mode == "prio" && left.prio != right.prio) return left.prio > right.prio;
    if (mode == "due" && left.due != right.due) return left.due < right.due;
    if (mode == "dur" && left.dur != right.dur) return left.dur < right.dur;
    if (mode == "prio" && left.due != right.due) return left.due < right.due;
    if (mode == "due" && left.prio != right.prio) return left.prio > right.prio;
    if (mode == "dur" && left.prio != right.prio) return left.prio > right.prio;
    if (mode == "prio" && left.dur != right.dur) return left.dur < right.dur;
    if (mode == "due" && left.dur != right.dur) return left.dur < right.dur;
    if (mode == "dur" && left.due != right.due) return left.due < right.due;
    return left.ident < right.ident;
}

}  // namespace

vector<string> srch_filter(const vector<Task> &tasks, const map<string, string> &values) {
    FilterSpec spec = parse_filter(values);
    vector<Task> selected;
    for (const Task &task : tasks) {
        if (spec.status == "pending" && task.done != 0) continue;
        if (spec.status == "done" && task.done == 0) continue;
        if (task.prio < spec.min_prio || task.due > spec.max_due) continue;
        selected.push_back(task);
    }
    sort(selected.begin(), selected.end(), [&spec](const Task &a, const Task &b) {
        return task_less(a, b, spec.sort);
    });
    if (static_cast<int>(selected.size()) > spec.limit) selected.resize(spec.limit);
    vector<string> ids;
    for (const Task &task : selected) ids.push_back(task.ident);
    return ids;
}

Plan srch_plan_pending(const vector<Task> &tasks) {
    set<string> done_ids;
    vector<Task> pending;
    for (const Task &task : tasks) {
        if (task.done != 0) done_ids.insert(task.ident);
        else pending.push_back(task);
    }
    set<string> scheduled;
    Plan plan;
    while (!pending.empty()) {
        vector<Task> ready;
        for (const Task &task : pending) {
            bool available = true;
            for (const string &dep : task.deps) {
                if (done_ids.count(dep) == 0 && scheduled.count(dep) == 0) {
                    available = false;
                    break;
                }
            }
            if (available) ready.push_back(task);
        }
        if (ready.empty()) throw DomainException{"ARG"};
        auto chosen = min_element(ready.begin(), ready.end(), [](const Task &a, const Task &b) {
            return task_less(a, b, "prio");
        });
        Task task = *chosen;
        auto it = find_if(pending.begin(), pending.end(), [&task](const Task &candidate) {
            return candidate.ident == task.ident;
        });
        pending.erase(it);
        scheduled.insert(task.ident);
        plan.order.push_back(task.ident);
        plan.makespan += task.dur;
        if (plan.makespan > task.due) {
            ++plan.late;
            plan.total_late += plan.makespan - task.due;
        }
    }
    plan.count = static_cast<int>(plan.order.size());
    return plan;
}

}  // namespace engine
