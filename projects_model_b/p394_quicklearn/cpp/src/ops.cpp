#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Outcome OperationEngine::register_entry(const Fields &fields) {
    Entry entry = make_entry(fields);
    if (!registry_.add(entry)) throw ProtocolError(Status::Conflict);
    journal_.record("REGISTER", nullopt, entry);
    string line = "OK REGISTER id=" + entry.id + " score="
        + to_string(quick_score(entry)) + " total=" + to_string(registry_.size());
    return Outcome{{line}, false};
}

Outcome OperationEngine::update_entry(const Fields &fields) {
    const string id = *parse_name(fields, "id", 24, true);
    const Entry *found = registry_.get(id);
    if (found == nullptr) throw ProtocolError(Status::NotFound);
    Entry before = *found;
    Entry after = merge_entry(before, fields);
    registry_.replace(after);
    journal_.record("UPDATE", before, after);
    string line = "OK UPDATE id=" + after.id + " score="
        + to_string(quick_score(after)) + " total=" + to_string(registry_.size());
    return Outcome{{line}, false};
}

Outcome OperationEngine::remove_entry(const Fields &fields) {
    const string id = *parse_name(fields, "id", 24, true);
    auto removed = registry_.remove(id);
    if (!removed.has_value()) throw ProtocolError(Status::NotFound);
    journal_.record("REMOVE", removed, nullopt);
    string line = "OK REMOVE id=" + id + " total=" + to_string(registry_.size());
    return Outcome{{line}, false};
}

Outcome OperationEngine::rollback(const Fields &fields) {
    int steps = parse_integer(fields, "steps", 1, 100).value_or(1);
    if (journal_.empty()) throw ProtocolError(Status::Empty);
    vector<string> reverted = journal_.undo(registry_, steps);
    string ids;
    for (size_t index = 0; index < reverted.size(); ++index) {
        if (index > 0) ids += ",";
        ids += reverted[index];
    }
    string line = "OK ROLLBACK steps=" + to_string(reverted.size())
        + " total=" + to_string(registry_.size()) + " ids=" + ids;
    return Outcome{{line}, false};
}
