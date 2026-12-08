#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registryValue, JournalLog &journalValue)
    : registry_(registryValue), journal_(journalValue) {}

Registry &OperationEngine::registry() { return registry_; }

string OperationEngine::init(const unordered_map<string, string> &args) {
    requireKeys(args, {"budget"}, {"budget"});
    i64 budget = decodeInt(args.at("budget"));
    if (budget < 1 || budget > 10000) throw Fault("ARG");
    registry_.reset(budget);
    journal_.clear();
    return "OK INIT budget=" + to_string(budget);
}

string OperationEngine::add(const unordered_map<string, string> &args) {
    requireKeys(args, {"id", "name", "duration", "priority", "deadline"},
                {"id", "duration", "priority"});
    if (!registry_.initialized()) throw Fault("INIT");
    string tid = args.at("id");
    string name = getArg(args, "name", "task");
    i64 duration = decodeInt(args.at("duration"));
    i64 priority = decodeInt(args.at("priority"));
    i64 deadline = decodeInt(getArg(args, "deadline", "0"));
    if (registry_.find(tid) != nullptr) throw Fault("DUP");
    if (registry_.count() >= 1000) throw Fault("FULL");
    Totals totals = registry_.totals();
    if (totals.planned + duration > registry_.budget()) throw Fault("CAPACITY");
    Task task = makeTask(tid, name, duration, priority, deadline, registry_.seq());
    registry_.advanceSeq();
    registry_.add(task);
    journal_.recordAdd(tid);
    return "OK ADD id=" + tid;
}

string OperationEngine::progress(const unordered_map<string, string> &args) {
    requireKeys(args, {"id", "delta"}, {"id", "delta"});
    if (!registry_.initialized()) throw Fault("INIT");
    Task *task = registry_.find(args.at("id"));
    if (task == nullptr) throw Fault("NOT_FOUND");
    i64 delta = decodeInt(args.at("delta"));
    if (delta < 1 || delta > 600) throw Fault("ARG");
    if (task->status() == "done") throw Fault("DONE");
    Totals totals = registry_.totals();
    if (totals.used + delta > registry_.budget()) throw Fault("CAPACITY");
    i64 previous = task->progress;
    task->progress += delta;
    journal_.recordProgress(task->tid, previous);
    return "OK PROGRESS id=" + task->tid + " progress=" +
        to_string(task->progress) + " status=" + task->status();
}

string OperationEngine::remove(const unordered_map<string, string> &args) {
    requireKeys(args, {"id"}, {"id"});
    if (!registry_.initialized()) throw Fault("INIT");
    Task *task = registry_.find(args.at("id"));
    if (task == nullptr) throw Fault("NOT_FOUND");
    if (task->status() != "pending") throw Fault("STATE");
    Task snapshot = task->copy();
    int index = registry_.remove(task);
    journal_.recordRemove(snapshot, index);
    return "OK REMOVE id=" + snapshot.tid;
}

string OperationEngine::rollback(const unordered_map<string, string> &args) {
    requireKeys(args, {"steps"}, {"steps"});
    if (!registry_.initialized()) throw Fault("INIT");
    i64 steps = decodeInt(args.at("steps"));
    if (steps < 1 || steps > 200) throw Fault("ARG");
    if (static_cast<size_t>(steps) > journal_.length()) throw Fault("RANGE");
    journal_.rollback(registry_, steps);
    return "OK ROLLBACK steps=" + to_string(steps);
}
