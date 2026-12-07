#include "common.hpp"

namespace engine {

OperationEngine::OperationEngine(Registry &registryRef, JournalLog &journalRef)
    : registry(registryRef), journal(journalRef) {}

Operation OperationEngine::registerTask(const std::map<std::string, std::string> &values) {
    std::vector<std::string> fields = {"id", "owner", "priority", "effort", "due"};
    if (requireKeys(values, fields, fields) != Status::Ok) return {Status::BadArg, ""};
    std::string taskId;
    std::string owner;
    i64 priority = 0;
    i64 effort = 0;
    i64 due = 0;
    bool good = parseId(values.at("id"), 16, taskId) &&
                parseOwner(values.at("owner"), owner) &&
                parseInteger(values.at("priority"), 1, 5, priority) &&
                parseInteger(values.at("effort"), 15, 480, effort) &&
                parseInteger(values.at("due"), 1, 365, due);
    if (!good) return {Status::Range, ""};
    if (registry.find(taskId) != nullptr) return {Status::Duplicate, ""};
    journal.record("REGISTER", registry);
    Task task = makeTask(taskId, owner, static_cast<int>(priority),
                         static_cast<int>(effort), static_cast<int>(due));
    registry.add(task);
    return {Status::Ok, "OK REGISTER id=" + taskId + " status=PENDING"};
}

Operation OperationEngine::updateTask(const std::map<std::string, std::string> &values) {
    std::vector<std::string> allowed = {"id", "priority", "effort", "due", "progress"};
    if (requireKeys(values, {"id"}, allowed) != Status::Ok) return {Status::BadArg, ""};
    std::string taskId;
    if (!parseId(values.at("id"), 16, taskId)) return {Status::Range, ""};
    std::map<std::string, i64> changes;
    bool anyPresent = false;
    bool allParsed = true;
    struct FieldSpec { const char *name; i64 low; i64 high; };
    const FieldSpec specs[] = {{"priority", 1, 5}, {"effort", 15, 480},
                               {"due", 1, 365}, {"progress", 0, 100}};
    for (const FieldSpec &spec : specs) {
        if (!values.count(spec.name)) continue;
        anyPresent = true;
        i64 parsed = 0;
        if (!parseInteger(values.at(spec.name), spec.low, spec.high, parsed)) {
            allParsed = false;
        }
        changes[spec.name] = parsed;
    }
    if (!anyPresent) return {Status::BadArg, ""};
    if (!allParsed) return {Status::Range, ""};
    Task *task = registry.find(taskId);
    if (task == nullptr) return {Status::NotFound, ""};
    journal.record("UPDATE", registry);
    Task updated;
    updateFields(*task, changes, updated);
    registry.tasks[taskId] = updated;
    return {Status::Ok, "OK UPDATE id=" + taskId + " status=" + updated.statusName() +
                " progress=" + std::to_string(updated.progress)};
}

Operation OperationEngine::assignTask(const std::map<std::string, std::string> &values) {
    std::vector<std::string> fields = {"id", "owner"};
    if (requireKeys(values, fields, fields) != Status::Ok) return {Status::BadArg, ""};
    std::string taskId;
    std::string owner;
    if (!parseId(values.at("id"), 16, taskId) || !parseOwner(values.at("owner"), owner)) {
        return {Status::Range, ""};
    }
    Task *task = registry.find(taskId);
    if (task == nullptr) return {Status::NotFound, ""};
    journal.record("ASSIGN", registry);
    const std::string oldOwner = task->owner;
    task->owner = owner;
    registry.reindex(taskId, oldOwner);
    return {Status::Ok, "OK ASSIGN id=" + taskId + " owner=" + owner};
}

Operation OperationEngine::advance(const std::map<std::string, std::string> &values) {
    std::vector<std::string> fields = {"id", "delta"};
    if (requireKeys(values, fields, fields) != Status::Ok) return {Status::BadArg, ""};
    std::string taskId;
    i64 delta = 0;
    if (!parseId(values.at("id"), 16, taskId) ||
        !parseInteger(values.at("delta"), -100, 100, delta)) {
        return {Status::Range, ""};
    }
    Task *task = registry.find(taskId);
    if (task == nullptr) return {Status::NotFound, ""};
    journal.record("PROGRESS", registry);
    const int oldProgress = task->progress;
    const int candidate = oldProgress + static_cast<int>(delta);
    task->progress = std::max(0, std::min(100, candidate));
    const int applied = task->progress - oldProgress;
    return {Status::Ok, "OK PROGRESS id=" + taskId +
                " progress=" + std::to_string(task->progress) +
                " status=" + task->statusName() +
                " applied=" + std::to_string(applied)};
}

}  // namespace engine
