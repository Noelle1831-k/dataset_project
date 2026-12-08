#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(TaskRegistry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::register_task(const string& id, const string& title,
                                               int priority, i64 estimate) {
    auto image = registry_.snapshot();
    Task task;
    task.id = id;
    task.title = title;
    task.priority = priority;
    task.estimate = estimate;
    if (!registry_.add(task)) throw CommandError("EXISTS");
    journal_.record(image, "REGISTER");
    return {"OK REGISTER id=" + id + " status=" + task.status() +
            " progress_bps=" + to_string(task.progress_bps()) +
            " remaining=" + to_string(task.remaining())};
}

vector<string> OperationEngine::update(const string& id, int priority, i64 estimate) {
    Task* task = registry_.get(id);
    if (task == nullptr) throw CommandError("NOT_FOUND");
    auto image = registry_.snapshot();
    task->priority = priority;
    task->estimate = estimate;
    journal_.record(image, "UPDATE");
    return {"OK UPDATE id=" + id + " priority=" + to_string(priority) +
            " estimate=" + to_string(estimate) +
            " progress_bps=" + to_string(task->progress_bps()) +
            " status=" + task->status()};
}

vector<string> OperationEngine::progress(const string& id, i64 minutes) {
    Task* task = registry_.get(id);
    if (task == nullptr) throw CommandError("NOT_FOUND");
    auto image = registry_.snapshot();
    task->spent += minutes;
    journal_.record(image, "PROGRESS");
    return {"OK PROGRESS id=" + id + " status=" + task->status() +
            " progress_bps=" + to_string(task->progress_bps()) +
            " remaining=" + to_string(task->remaining())};
}

vector<string> OperationEngine::remove(const string& id) {
    if (registry_.get(id) == nullptr) throw CommandError("NOT_FOUND");
    auto image = registry_.snapshot();
    registry_.remove(id);
    journal_.record(image, "REMOVE");
    return {"OK REMOVE id=" + id};
}

vector<string> OperationEngine::rollback(int amount) {
    auto result = journal_.rollback(amount, registry_);
    return {"OK ROLLBACK n=" + to_string(result.first) +
            " remaining_history=" + to_string(result.second)};
}
