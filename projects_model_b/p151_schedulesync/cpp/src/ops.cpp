#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
string mutationLine(const string &verb, const string &id, const Registry &reg) {
    return "OK " + verb + " id=" + id + " rev=" + to_string(reg.revision) +
           " count=" + to_string(reg.tasks.size());
}
}  // namespace

vector<string> Engine::handle(const string &command, const Pairs &pairs) {
    if (command == "REGISTER") {
        const TaskOutcome built = buildTask(pairs);
        if (!built.error.empty()) {
            return {"ERR " + built.error};
        }
        const Task &task = *built.task;
        if (findTask(registry, task.id) != nullptr) {
            return {"ERR EXISTS"};
        }
        if (findConflict(registry, task, "") != nullptr) {
            return {"ERR CONFLICT"};
        }
        captureSnapshot(journal, registry);
        registerTask(registry, task);
        return {mutationLine("REGISTER", task.id, registry)};
    }
    if (command == "UPDATE") {
        const string *id = pairs.find("id");
        if (id == nullptr || !validToken(*id, 20)) {
            return {"ERR ARG"};
        }
        Pairs changes;
        for (const auto &item : pairs.items) {
            if (item.first != "id") {
                changes.items.push_back(item);
            }
        }
        Task *current = findTask(registry, *id);
        if (current == nullptr) {
            return {"ERR NOT_FOUND"};
        }
        const TaskOutcome changed = updateTask(*current, changes);
        if (!changed.error.empty()) {
            return {"ERR " + changed.error};
        }
        if (findConflict(registry, *changed.task, *id) != nullptr) {
            return {"ERR CONFLICT"};
        }
        captureSnapshot(journal, registry);
        replaceTask(registry, *changed.task);
        return {mutationLine("UPDATE", changed.task->id, registry)};
    }
    if (command == "REMOVE") {
        if (pairs.size() != 1 || !pairs.has("id")) {
            return {"ERR ARG"};
        }
        const string *id = pairs.find("id");
        if (id == nullptr || !validToken(*id, 20)) {
            return {"ERR ARG"};
        }
        if (findTask(registry, *id) == nullptr) {
            return {"ERR NOT_FOUND"};
        }
        captureSnapshot(journal, registry);
        deleteTask(registry, *id);
        return {mutationLine("REMOVE", *id, registry)};
    }
    if (command == "ROLLBACK") {
        for (const auto &item : pairs.items) {
            if (item.first != "steps") {
                return {"ERR ARG"};
            }
        }
        i64 steps = 1;
        const string *text = pairs.find("steps");
        if (text != nullptr) {
            if (!parseUint(*text, steps)) {
                return {"ERR FORMAT"};
            }
            if (steps < 1 || steps > 100000) {
                return {"ERR RANGE"};
            }
        }
        if (!replayRollback(journal, registry, steps)) {
            return {"ERR EMPTY"};
        }
        return {"OK ROLLBACK steps=" + to_string(steps) +
                " rev=" + to_string(registry.revision) +
                " count=" + to_string(registry.tasks.size())};
    }
    if (command == "FILTER") {
        return runFilter(allTasks(registry), pairs);
    }
    if (command == "REPORT") {
        return runReport(allTasks(registry), pairs);
    }
    return {"ERR UNKNOWN_CMD"};
}
