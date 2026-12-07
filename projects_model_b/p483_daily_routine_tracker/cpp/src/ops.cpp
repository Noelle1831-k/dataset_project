#include "common.hpp"

using namespace std;

namespace engine {

static OpResult success(const string &id, i64 version) {
    OpResult result;
    result.ok = true;
    result.id = id;
    result.version = version;
    return result;
}

static OpResult failure(const string &code) {
    OpResult result;
    result.code = code;
    return result;
}

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {
}

OpResult OperationEngine::register_routine(const string &id, const string &name,
                                           i64 target, i64 priority, i64 days_mask) {
    if (registry_.contains(id)) {
        return failure("DUPLICATE_ID");
    }
    Routine routine = make_routine(id, name, target, priority, days_mask);
    journal_.record(registry_);
    registry_.add(routine);
    return success(id, registry_.bump_version());
}

OpResult OperationEngine::log_slot(const string &id, i64 slot, i64 minutes) {
    Routine *routine = registry_.find(id);
    if (routine == nullptr) {
        return failure("NOT_FOUND");
    }
    journal_.record(registry_);
    routine->logs[static_cast<size_t>(slot)] = minutes;
    return success(id, registry_.bump_version());
}

OpResult OperationEngine::update_routine(const string &id, bool has_target, i64 target,
                                         bool has_priority, i64 priority,
                                         bool has_days, i64 days_mask) {
    Routine *routine = registry_.find(id);
    if (routine == nullptr) {
        return failure("NOT_FOUND");
    }
    if (!has_target && !has_priority && !has_days) {
        return failure("MISSING_ARG");
    }
    journal_.record(registry_);
    if (has_target) {
        routine->target = target;
    }
    if (has_priority) {
        routine->priority = priority;
    }
    if (has_days) {
        routine->days_mask = days_mask;
    }
    return success(id, registry_.bump_version());
}

OpResult OperationEngine::remove_routine(const string &id) {
    if (!registry_.contains(id)) {
        return failure("NOT_FOUND");
    }
    journal_.record(registry_);
    registry_.remove(id);
    return success(id, registry_.bump_version());
}

OpResult OperationEngine::rollback() {
    i64 version = 0;
    if (!journal_.rollback(registry_, version)) {
        return failure("EMPTY_JOURNAL");
    }
    OpResult result;
    result.ok = true;
    result.version = version;
    return result;
}

} // namespace engine
