#include "common.hpp"

namespace engine {

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

std::string OperationEngine::register_task(const Args &args) {
    require_keys(args, {"id", "priority", "effort", "deadline", "category"},
                 {"id", "priority", "effort", "deadline", "category"});
    if (registry_.contains(args.at("id"))) {
        throw ProtocolError(Status::Conflict);
    }
    Task task = task_from_args(args);
    journal_.record(registry_.snapshot());
    registry_.insert(task);
    registry_.advance();
    return "OK REGISTER id=" + task.task_id + " score=" + std::to_string(task_score(task));
}

std::string OperationEngine::update(const Args &args) {
    require_keys(args, {"id", "priority", "effort", "deadline", "category"}, {"id"});
    if (args.size() == 1) {
        throw ProtocolError(Status::Arg);
    }
    const Task *found = registry_.get(args.at("id"));
    if (found == nullptr) {
        throw ProtocolError(Status::NotFound);
    }
    Task revised = changed_task(*found, args);
    journal_.record(registry_.snapshot());
    registry_.replace(revised);
    registry_.advance();
    return "OK UPDATE id=" + revised.task_id + " score=" +
           std::to_string(task_score(revised));
}

std::string OperationEngine::remove(const Args &args) {
    require_keys(args, {"id"}, {"id"});
    const Task *found = registry_.get(args.at("id"));
    if (found == nullptr) {
        throw ProtocolError(Status::NotFound);
    }
    std::string task_id = found->task_id;
    journal_.record(registry_.snapshot());
    registry_.remove(task_id);
    registry_.advance();
    return "OK REMOVE id=" + task_id;
}

std::string OperationEngine::rollback(const Args &args) {
    require_keys(args, {"steps"}, {});
    i64 steps = args.find("steps") == args.end()
        ? 1 : decode_int(args, "steps").value();
    Snapshot saved = journal_.rewind(steps);
    registry_.restore(saved);
    return "OK ROLLBACK steps=" + std::to_string(steps) +
           " version=" + std::to_string(saved.version) +
           " count=" + std::to_string(saved.tasks.size());
}

std::vector<Task> OperationEngine::all_tasks() const {
    return registry_.all_tasks();
}

} // namespace engine
