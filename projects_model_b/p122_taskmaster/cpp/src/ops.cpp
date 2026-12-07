#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Repository &repository, Journal &log)
    : repo(repository), journal(log) {}

i64 OperationEngine::record(const string &event) {
    return journal.record(repo.encodeState(), event);
}

string OperationEngine::add(const unordered_map<string, string> &args) {
    requireKeys(args, {"title", "pri", "dur", "slot", "tag"}, 4);
    if (repo.size() >= 256) throw EngineError(Status::Limit);
    Task task = buildTask(repo.nextId, args);
    repo.insert(task);
    repo.nextId += 1;
    i64 rev = record("ADD " + to_string(task.taskId));
    return "OK ADD id=" + to_string(task.taskId) + " rev=" + to_string(rev);
}

string OperationEngine::update(const unordered_map<string, string> &args) {
    vector<string> allowed = {"id", "title", "pri", "dur", "slot", "tag", "status"};
    requireKeys(args, allowed, 2);
    i64 taskId = parseUint(args.at("id"), 1, 999999);
    Task &task = repo.get(taskId);
    unordered_map<string, string> fields = args;
    fields.erase("id");
    if (fields.empty()) throw EngineError(Status::BadArg);
    size_t changed = applyUpdate(task, fields);
    i64 rev = record("UPDATE " + to_string(taskId) + " fields=" + to_string(changed));
    return "OK UPDATE id=" + to_string(taskId) + " rev=" + to_string(rev);
}

string OperationEngine::remove(const unordered_map<string, string> &args) {
    requireKeys(args, {"id"}, 1);
    i64 taskId = parseUint(args.at("id"), 1, 999999);
    repo.remove(taskId);
    i64 rev = record("REMOVE " + to_string(taskId));
    return "OK REMOVE id=" + to_string(taskId) + " rev=" + to_string(rev);
}

string OperationEngine::rollback(const unordered_map<string, string> &args) {
    requireKeys(args, {"steps"}, 1);
    i64 steps = parseUint(args.at("steps"), 1, 999999);
    pair<string, i64> restored = journal.rollback(steps);
    repo.restoreState(restored.first);
    return "OK ROLLBACK steps=" + to_string(steps) + " rev=" + to_string(restored.second);
}
