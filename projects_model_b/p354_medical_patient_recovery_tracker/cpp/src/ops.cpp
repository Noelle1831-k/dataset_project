#include "common.hpp"

using namespace std;
using namespace engine;

std::string OperationEngine::register_patient(const std::string &pid, const std::string &name,
                                              const std::string &plan, i64 baseline) {
    if (registry.exists(pid)) {
        throw EngineError(Status::Duplicate);
    }
    Patient patient = dom_build_patient(pid, name, plan, baseline);
    journal.record(pid, "REGISTER", nullptr, -1);
    Patient &stored = registry.insert(patient);
    return "OK REGISTERED id=" + stored.pid + " score=" + to_string(stored.score())
        + " status=" + stored.status;
}

std::string OperationEngine::add_milestone(const std::string &pid, const std::string &kind,
                                           i64 points) {
    Patient &patient = registry.require_patient(pid);
    Patient snapshot = patient.clone();
    i64 slot = registry.index_of(pid);
    Milestone item = dom_add_milestone(patient, kind, points);
    journal.record(pid, "MILESTONE", &snapshot, slot);
    return "OK MILESTONE id=" + patient.pid + " seq=" + to_string(item.seq)
        + " score=" + to_string(patient.score())
        + " adherence_bps=" + to_string(patient.adherence_bps());
}

std::string OperationEngine::update_status(const std::string &pid, const std::string &status) {
    Patient &patient = registry.require_patient(pid);
    Patient snapshot = patient.clone();
    i64 slot = registry.index_of(pid);
    string old_status = patient.status;
    dom_change_status(patient, status);
    journal.record(pid, "UPDATE", &snapshot, slot);
    registry.mark_status(old_status, patient.status);
    return "OK UPDATED id=" + patient.pid + " status=" + patient.status;
}

std::string OperationEngine::report(const std::string &pid) {
    return met_report(registry.require_patient(pid));
}

void OperationEngine::replay(const std::vector<const Event *> &events) {
    for (size_t offset = events.size(); offset > 0; --offset) {
        const Event &event = *events[offset - 1];
        if (!event.has_prev) {
            registry.remove(event.pid);
        } else {
            registry.restore(event.prev);
        }
    }
}

std::string OperationEngine::rollback(const std::string *pid, i64 steps) {
    if (pid != nullptr && !registry.exists(*pid)) {
        throw EngineError(Status::NotFound);
    }
    if (journal.is_empty() || steps <= 0) {
        throw EngineError(Status::Empty);
    }
    vector<const Event *> events = pid == nullptr
        ? journal.last_global(steps)
        : journal.last_for(*pid, steps);
    if (events.empty()) {
        throw EngineError(Status::Empty);
    }
    replay(events);
    i64 removed = journal.drop(events);
    registry.retally();
    if (pid != nullptr) {
        Patient *restored = registry.get(*pid);
        i64 score = restored == nullptr ? 0 : restored->score();
        return "OK ROLLBACK id=" + *pid + " reverted=" + to_string(removed)
            + " score=" + to_string(score);
    }
    return "OK ROLLBACK scope=global reverted=" + to_string(removed)
        + " patients=" + to_string(registry.size());
}
