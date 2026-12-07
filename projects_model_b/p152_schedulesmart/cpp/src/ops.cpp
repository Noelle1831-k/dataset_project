#include "common.hpp"

using namespace std;
using namespace engine;

static const set<string> REGISTER_KEYS = {"id", "name", "duration", "priority", "deadline"};
static const set<string> UPDATE_KEYS = {"id", "name", "duration", "priority", "deadline"};

vector<string> OperationEngine::create(const map<string, string> &args) {
    if (!only_keys(args, REGISTER_KEYS) || args.size() != 5) {
        return {"ERR BAD_ARG"};
    }
    i64 duration = 0;
    i64 priority = 0;
    i64 deadline = 0;
    if (!decode_int(args, "duration", true, 0, 1, 100000, duration) ||
        !decode_int(args, "priority", true, 0, 0, 100, priority) ||
        !decode_int(args, "deadline", true, 0, 0, 1000000, deadline)) {
        return {"ERR BAD_ARG"};
    }
    Task task;
    if (!make_task(args.at("id"), args.at("name"), duration, priority, deadline, task)) {
        return {"ERR BAD_ARG"};
    }
    if (!registry.add(task)) {
        return {"ERR EXISTS"};
    }
    journal.record(registry.all());
    return {"OK REGISTER id=" + task.id};
}

vector<string> OperationEngine::update(const map<string, string> &args) {
    if (!only_keys(args, UPDATE_KEYS) || args.count("id") == 0 || args.size() < 2) {
        return {"ERR BAD_ARG"};
    }
    const Task *found = registry.get(args.at("id"));
    if (found == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    Task revised = *found;
    if (args.count("name") != 0) {
        revised.name = args.at("name");
    }
    const char *numeric_keys[] = {"duration", "priority", "deadline"};
    const i64 lows[] = {1, 0, 0};
    const i64 highs[] = {100000, 100, 1000000};
    for (size_t index = 0; index < 3; ++index) {
        if (args.count(numeric_keys[index]) == 0) {
            continue;
        }
        i64 value = 0;
        if (!decode_int(args, numeric_keys[index], true, 0, lows[index], highs[index], value)) {
            return {"ERR BAD_ARG"};
        }
        if (index == 0) {
            revised.duration = value;
        } else if (index == 1) {
            revised.priority = value;
        } else {
            revised.deadline = value;
        }
    }
    Task validated;
    if (!make_task(revised.id, revised.name, revised.duration, revised.priority,
                   revised.deadline, validated)) {
        return {"ERR BAD_ARG"};
    }
    registry.replace(validated);
    journal.record(registry.all());
    return {"OK UPDATE id=" + validated.id};
}

vector<string> OperationEngine::remove(const map<string, string> &args) {
    if (!only_keys(args, {"id"}) || args.size() != 1) {
        return {"ERR BAD_ARG"};
    }
    if (!registry.remove(args.at("id"))) {
        return {"ERR NOT_FOUND"};
    }
    journal.record(registry.all());
    return {"OK REMOVE id=" + args.at("id")};
}

vector<string> OperationEngine::rollback(const map<string, string> &args) {
    if (!only_keys(args, {"steps"}) || args.size() != 1) {
        return {"ERR BAD_ARG"};
    }
    i64 steps = 0;
    if (!decode_int(args, "steps", true, 0, 1, 100000, steps)) {
        return {"ERR BAD_ARG"};
    }
    vector<Task> restored;
    if (!journal.rollback(steps, restored)) {
        return {"ERR EMPTY"};
    }
    size_t count = registry.restore(restored);
    ostringstream output;
    output << "OK ROLLBACK steps=" << steps << " restored=" << count;
    return {output.str()};
}
