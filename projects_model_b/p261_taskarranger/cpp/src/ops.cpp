#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Repository &repository, Journal &journal)
    : repository_(repository), journal_(journal) {}

Repository &OperationEngine::repository() {
    return repository_;
}

vector<string> OperationEngine::registerTask(const Fields &fields) {
    Task task = buildTask(fields);
    if (repository_.get(task.id) != nullptr) {
        throw CliError("DUPLICATE");
    }
    journal_.capture(repository_);
    repository_.add(task);
    return {"OK REGISTER id=" + to_string(task.id) + " total=" +
            to_string(repository_.count())};
}

vector<string> OperationEngine::update(const Fields &fields) {
    i64 taskId = parseInt(fields.at("id"), 1, 999999);
    const string &key = fields.at("key");
    const string &value = fields.at("value");
    Task *task = repository_.get(taskId);
    if (task == nullptr) {
        throw CliError("NOT_FOUND");
    }
    UpdateValue decoded = decodeUpdate(key, value);
    journal_.capture(repository_);
    assignField(*task, key, decoded);
    return {"OK UPDATE id=" + to_string(taskId) + " key=" + key +
            " total=" + to_string(repository_.count())};
}

vector<string> OperationEngine::remove(const Fields &fields) {
    i64 taskId = parseInt(fields.at("id"), 1, 999999);
    if (repository_.get(taskId) == nullptr) {
        throw CliError("NOT_FOUND");
    }
    journal_.capture(repository_);
    repository_.remove(taskId);
    return {"OK REMOVE id=" + to_string(taskId) + " total=" +
            to_string(repository_.count())};
}

vector<string> OperationEngine::schedule(const Fields &fields) {
    i64 capacity = parseInt(fields.at("capacity"), 1, 10080);
    bool hasCategory = fields.count("category") != 0;
    string category = hasCategory ? parseCategory(fields.at("category")) : string();
    vector<Task *> candidates;
    for (Task *task : repository_.tasks()) {
        if (task->status != "PENDING") {
            continue;
        }
        if (hasCategory && task->category != category) {
            continue;
        }
        candidates.push_back(task);
    }
    sort(candidates.begin(), candidates.end(), [](Task *left, Task *right) {
        if (left->priority != right->priority) {
            return left->priority > right->priority;
        }
        if (left->deadline != right->deadline) {
            return left->deadline < right->deadline;
        }
        if (left->duration != right->duration) {
            return left->duration < right->duration;
        }
        return left->id < right->id;
    });
    struct Pick {
        Task *task;
        i64 start;
    };
    vector<Pick> chosen;
    i64 cursor = 0;
    for (Task *task : candidates) {
        if (task->duration > capacity - cursor) {
            continue;
        }
        chosen.push_back({task, cursor});
        cursor += task->duration;
    }
    if (!chosen.empty()) {
        journal_.capture(repository_);
        for (const Pick &pick : chosen) {
            pick.task->status = "PLANNED";
            pick.task->start = pick.start;
        }
    }
    vector<string> lines;
    lines.push_back("OK SCHEDULE count=" + to_string(chosen.size()) +
                    " used=" + to_string(cursor) +
                    " remaining=" + to_string(capacity - cursor));
    for (const Pick &pick : chosen) {
        lines.push_back("PLAN id=" + to_string(pick.task->id) +
                        " start=" + to_string(pick.start) +
                        " end=" + to_string(pick.start + pick.task->duration) +
                        " priority=" + to_string(pick.task->priority));
    }
    return lines;
}

vector<string> OperationEngine::rollback(const Fields &fields) {
    i64 steps = parseInt(fields.at("steps"), 1, 64);
    i64 total = journal_.rollback(repository_, steps);
    return {"OK ROLLBACK steps=" + to_string(steps) + " total=" + to_string(total)};
}
