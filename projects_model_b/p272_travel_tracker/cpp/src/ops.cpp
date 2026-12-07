#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

Registry &OperationEngine::registry() {
    return registry_;
}

Status OperationEngine::add(const map<string, string> &fields, vector<string> &lines) {
    Trip trip;
    Status error = buildTrip(fields, trip);
    if (error != Status::Ok) return error;
    error = registry_.add(trip);
    if (error != Status::Ok) return error;
    journal_.recordAdd(trip);
    lines.push_back("OK ADD id=" + trip.id);
    return Status::Ok;
}

Status OperationEngine::update(const map<string, string> &fields, vector<string> &lines) {
    auto found = fields.find("id");
    if (found == fields.end()) return Status::MissingArg;
    string tripId;
    Status error;
    if (!parseWord(found->second, 24, tripId, error)) return error;
    const Trip *current = registry_.get(tripId);
    if (current == nullptr) return Status::NotFound;
    map<string, string> changes;
    for (const auto &entry : fields) if (entry.first != "id") changes[entry.first] = entry.second;
    Trip updated;
    error = applyChanges(*current, changes, updated);
    if (error != Status::Ok) return error;
    journal_.recordUpdate(*current);
    registry_.replace(updated);
    lines.push_back("OK UPDATE id=" + tripId + " changed=" + to_string(changes.size()));
    return Status::Ok;
}

Status OperationEngine::remove(const map<string, string> &fields, vector<string> &lines) {
    if (fields.size() != 1 || fields.find("id") == fields.end()) {
        return fields.find("id") == fields.end() ? Status::MissingArg : Status::BadArg;
    }
    string tripId;
    Status error;
    if (!parseWord(fields.at("id"), 24, tripId, error)) return error;
    const Trip *current = registry_.get(tripId);
    if (current == nullptr) return Status::NotFound;
    journal_.recordRemove(*current);
    registry_.remove(tripId);
    lines.push_back("OK REMOVE id=" + tripId);
    return Status::Ok;
}

Status OperationEngine::rollback(const map<string, string> &fields, vector<string> &lines) {
    for (const auto &entry : fields) if (entry.first != "steps") return Status::BadArg;
    string raw = fields.count("steps") ? fields.at("steps") : "1";
    i64 steps = 0;
    Status error;
    if (!parseInt(raw, 1, 500, steps, error)) return error;
    if (static_cast<size_t>(steps) > journal_.depth()) return Status::Empty;
    error = journal_.rollback(registry_, static_cast<int>(steps));
    if (error != Status::Ok) return error;
    lines.push_back("OK ROLLBACK steps=" + to_string(steps));
    return Status::Ok;
}
