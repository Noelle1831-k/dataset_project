#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> kRegisterKeys = {"id", "day", "start", "dur", "pri"};
const vector<string> kUpdateKeys = {"id", "day", "start", "dur", "pri", "state"};
const vector<string> kFieldKeys = {"day", "start", "dur", "pri"};

vector<string> alert_lines(const Registry &registry, i64 day) {
    i64 load = registry.day_load(day);
    if (load <= kOverloadLimit) {
        return {};
    }
    return {string("ALERT day=") + to_string(day) + " load=" + to_string(load)
            + " limit=" + to_string(kOverloadLimit)};
}

}  // namespace

Ops::Ops(Registry &registry, Journal &journal) : registry_(registry), journal_(journal) {}

bool Ops::conflicts(const Task &candidate) const {
    for (const Task &other : registry_.day_tasks(candidate.day)) {
        if (other.tid != candidate.tid && overlaps(candidate, other)) {
            return true;
        }
    }
    return false;
}

std::vector<std::string> Ops::add_task(const ArgMap &args) const {
    if (reject_unknown(args, kRegisterKeys)) {
        return fail("ARG_SYNTAX");
    }
    for (const string &key : kRegisterKeys) {
        if (!has_arg(args, key)) {
            return fail("ARG_MISSING");
        }
    }
    string tid = args.at("id");
    if (!valid_id(tid)) {
        return fail("ARG_TYPE");
    }
    i64 values[4] = {0, 0, 0, 0};
    const string names[4] = {"day", "start", "dur", "pri"};
    for (int index = 0; index < 4; ++index) {
        if (!decode_int(args.at(names[index]), values[index])) {
            return fail("ARG_TYPE");
        }
    }
    for (int index = 0; index < 4; ++index) {
        if (!range_ok(names[index], values[index])) {
            return fail("RANGE");
        }
    }
    if (registry_.has(tid)) {
        return fail("DUP_ID");
    }
    Task task(tid, values[0], values[1], values[2], values[3]);
    if (conflicts(task)) {
        return fail("CONFLICT");
    }
    journal_.record("register", tid, false, task);
    registry_.insert(task);
    vector<string> lines;
    lines.push_back(string("OK REGISTER ") + tid + " day=" + to_string(task.day)
                    + " start=" + to_string(task.start) + " end=" + to_string(task_end(task))
                    + " pri=" + to_string(task.pri));
    for (const string &line : alert_lines(registry_, task.day)) {
        lines.push_back(line);
    }
    return lines;
}

std::vector<std::string> Ops::update(const ArgMap &args) const {
    if (reject_unknown(args, kUpdateKeys)) {
        return fail("ARG_SYNTAX");
    }
    if (!has_arg(args, "id")) {
        return fail("ARG_MISSING");
    }
    bool touched = false;
    for (const string &key : kUpdateKeys) {
        if (key != "id" && has_arg(args, key)) {
            touched = true;
        }
    }
    if (!touched) {
        return fail("ARG_MISSING");
    }
    string tid = args.at("id");
    if (!valid_id(tid)) {
        return fail("ARG_TYPE");
    }
    const Task *found = registry_.find(tid);
    if (found == nullptr) {
        return fail("NOT_FOUND");
    }
    Task candidate = *found;
    for (const string &key : kFieldKeys) {
        const string *text = find_arg(args, key);
        if (text == nullptr) {
            continue;
        }
        i64 value = 0;
        if (!decode_int(*text, value)) {
            return fail("ARG_TYPE");
        }
        if (!range_ok(key, value)) {
            return fail("RANGE");
        }
        if (key == "day") {
            candidate.day = value;
        } else if (key == "start") {
            candidate.start = value;
        } else if (key == "dur") {
            candidate.dur = value;
        } else {
            candidate.pri = value;
        }
    }
    if (has_arg(args, "state")) {
        TaskState parsed = TaskState::Pending;
        if (!parse_state(args.at("state"), parsed)) {
            return fail("ARG_TYPE");
        }
        candidate.state = parsed;
    }
    if (conflicts(candidate)) {
        return fail("CONFLICT");
    }
    journal_.record("update", tid, true, *found);
    registry_.replace(candidate);
    vector<string> lines;
    lines.push_back(string("OK UPDATE ") + tid + " day=" + to_string(candidate.day)
                    + " start=" + to_string(candidate.start) + " end=" + to_string(task_end(candidate))
                    + " dur=" + to_string(candidate.dur) + " pri=" + to_string(candidate.pri)
                    + " state=" + state_name(candidate.state));
    for (const string &line : alert_lines(registry_, candidate.day)) {
        lines.push_back(line);
    }
    return lines;
}

std::vector<std::string> Ops::remove(const ArgMap &args) const {
    const vector<string> allowed = {"id"};
    if (reject_unknown(args, allowed)) {
        return fail("ARG_SYNTAX");
    }
    if (!has_arg(args, "id")) {
        return fail("ARG_MISSING");
    }
    string tid = args.at("id");
    if (!valid_id(tid)) {
        return fail("ARG_TYPE");
    }
    const Task *found = registry_.find(tid);
    if (found == nullptr) {
        return fail("NOT_FOUND");
    }
    journal_.record("remove", tid, true, *found);
    registry_.remove(tid);
    return {string("OK REMOVE ") + tid};
}
