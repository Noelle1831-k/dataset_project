#include "common.hpp"

namespace engine {

using namespace std;

namespace {

void require_fields(const map<string, string> &values, const set<string> &allowed) {
    for (const auto &entry : values) {
        if (allowed.count(entry.first) == 0) throw DomainException{"ARG"};
    }
    if (values.count("id") == 0) throw DomainException{"ARG"};
}

string find_value(const map<string, string> &values, const string &key) {
    auto it = values.find(key);
    return it == values.end() ? string() : it->second;
}

}  // namespace

Task dom_clone(const Task &task) {
    Task copy = task;
    copy.deps = task.deps;
    return copy;
}

Task dom_build_task(const map<string, string> &values) {
    static const set<string> allowed = {"id", "dur", "prio", "due", "deps", "done"};
    require_fields(values, allowed);
    Task task;
    i64 dur = 0, prio = 0, due = 0;
    if (!lex_decode_id(find_value(values, "id"), task.ident) ||
        !lex_decode_int(find_value(values, "dur"), DUR_MIN, DUR_MAX, dur) ||
        !lex_decode_int(find_value(values, "prio"), PRI_MIN, PRI_MAX, prio) ||
        !lex_decode_int(find_value(values, "due"), 0, DUE_MAX, due)) {
        throw DomainException{"ARG"};
    }
    task.dur = static_cast<int>(dur);
    task.prio = static_cast<int>(prio);
    task.due = static_cast<int>(due);
    if (values.count("deps") > 0 && !lex_decode_deps(find_value(values, "deps"), task.deps)) {
        throw DomainException{"ARG"};
    }
    if (values.count("done") > 0) {
        task.done = lex_decode_flag(find_value(values, "done"));
        if (task.done < 0) throw DomainException{"ARG"};
    }
    return task;
}

Task dom_apply_update(const Task &task, const map<string, string> &values) {
    static const set<string> allowed = {"id", "dur", "prio", "due", "deps", "done"};
    require_fields(values, allowed);
    Task result = dom_clone(task);
    bool changed = false;
    i64 number = 0;
    for (const auto &entry : values) {
        if (entry.first == "id") continue;
        changed = true;
        if (entry.first == "dur") {
            if (!lex_decode_int(entry.second, DUR_MIN, DUR_MAX, number)) throw DomainException{"ARG"};
            result.dur = static_cast<int>(number);
        } else if (entry.first == "prio") {
            if (!lex_decode_int(entry.second, PRI_MIN, PRI_MAX, number)) throw DomainException{"ARG"};
            result.prio = static_cast<int>(number);
        } else if (entry.first == "due") {
            if (!lex_decode_int(entry.second, 0, DUE_MAX, number)) throw DomainException{"ARG"};
            result.due = static_cast<int>(number);
        } else if (entry.first == "done") {
            int flag = lex_decode_flag(entry.second);
            if (flag < 0) throw DomainException{"ARG"};
            result.done = flag;
        } else if (entry.first == "deps") {
            if (!lex_decode_deps(entry.second, result.deps)) throw DomainException{"ARG"};
        }
    }
    if (!changed) throw DomainException{"ARG"};
    if (static_cast<int>(result.deps.size()) > MAX_DEPS) throw DomainException{"ARG"};
    if (find(result.deps.begin(), result.deps.end(), result.ident) != result.deps.end()) {
        throw DomainException{"ARG"};
    }
    return result;
}

}  // namespace engine
