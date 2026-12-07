#include "common.hpp"

using namespace std;
using namespace engine;

OpResult OperationEngine::register_condition(const string &id, const string &name,
                                             i64 severity, i64 duration) {
    OpResult result;
    if (registry_.contains(id)) {
        result.lines.push_back("ERR CONFLICT");
        return result;
    }
    if (!journal_.has_capacity()) {
        result.lines.push_back("ERR RANGE");
        return result;
    }
    Condition record;
    if (!build_condition(id, name, severity, duration, record)) {
        result.lines.push_back("ERR RANGE");
        return result;
    }
    if (!registry_.insert(record)) {
        result.lines.push_back("ERR CONFLICT");
        return result;
    }
    if (!journal_.record("REGISTER", id, nullptr)) {
        registry_.remove(id);
        result.lines.push_back("ERR RANGE");
        return result;
    }
    result.lines.push_back("OK REGISTERED id=" + record.id + " severity=" +
                           to_string(record.severity) + " duration=" +
                           to_string(record.duration) + " band=" + band_for(record.severity));
    if (record.severity >= 7) {
        result.lines.push_back("ALERT id=" + record.id + " band=HIGH severity=" +
                               to_string(record.severity));
    }
    result.ok = true;
    return result;
}

OpResult OperationEngine::update_condition(const string &id, i64 severity, i64 duration) {
    OpResult result;
    const Condition *current = registry_.find(id);
    if (current == nullptr) {
        result.lines.push_back("ERR NOT_FOUND");
        return result;
    }
    if (!journal_.has_capacity()) {
        result.lines.push_back("ERR RANGE");
        return result;
    }
    Condition updated = clone_condition(*current);
    updated.severity = severity;
    updated.duration = duration;
    updated.updates += 1;
    journal_.record("UPDATE", id, current);
    registry_.replace(updated);
    result.lines.push_back("OK UPDATED id=" + updated.id + " severity=" +
                           to_string(updated.severity) + " duration=" +
                           to_string(updated.duration) + " band=" + band_for(updated.severity));
    if (updated.severity >= 7) {
        result.lines.push_back("ALERT id=" + updated.id + " band=HIGH severity=" +
                               to_string(updated.severity));
    }
    result.ok = true;
    return result;
}

OpResult OperationEngine::log_symptom(const string &id, const string &symptom,
                                      i64 severity, i64 minutes) {
    OpResult result;
    const Condition *current = registry_.find(id);
    if (current == nullptr) {
        result.lines.push_back("ERR NOT_FOUND");
        return result;
    }
    if (static_cast<int>(current->symptoms.size()) >= kMaxSymptoms) {
        result.lines.push_back("ERR RANGE");
        return result;
    }
    if (!journal_.has_capacity()) {
        result.lines.push_back("ERR RANGE");
        return result;
    }
    Condition updated = clone_condition(*current);
    add_symptom(updated, symptom, severity, minutes);
    journal_.record("LOG", id, current);
    registry_.replace(updated);
    result.lines.push_back("OK LOGGED id=" + id + " symptom=" + symptom + " logs=" +
                           to_string(updated.symptoms.size()));
    result.ok = true;
    return result;
}

OpResult OperationEngine::remove_condition(const string &id) {
    OpResult result;
    const Condition *current = registry_.find(id);
    if (current == nullptr) {
        result.lines.push_back("ERR NOT_FOUND");
        return result;
    }
    if (!journal_.has_capacity()) {
        result.lines.push_back("ERR RANGE");
        return result;
    }
    journal_.record("REMOVE", id, current);
    registry_.remove(id);
    result.lines.push_back("OK REMOVED id=" + id);
    result.ok = true;
    return result;
}

OpResult OperationEngine::rollback(int steps) {
    OpResult result;
    Status status = journal_.rewind(registry_, steps);
    if (status == Status::BadArg) {
        result.lines.push_back("ERR ARG");
        return result;
    }
    if (status == Status::Empty) {
        result.lines.push_back("ERR EMPTY");
        return result;
    }
    result.lines.push_back("OK ROLLBACK steps=" + to_string(steps) + " remaining=" +
                           to_string(journal_.count()) + " active=" + to_string(registry_.count()));
    result.ok = true;
    return result;
}

Registry &OperationEngine::registry() {
    return registry_;
}

const Registry &OperationEngine::registry() const {
    return registry_;
}
