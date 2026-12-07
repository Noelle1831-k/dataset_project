#include "common.hpp"

using namespace std;

namespace engine {

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

Registry &OperationEngine::registry() {
    return registry_;
}

Status OperationEngine::enforceKeys(const Pairs &pairs,
                                    const vector<string> &required,
                                    const vector<string> &optional) const {
    for (const auto &pair : pairs.values) {
        if (!contains(required, pair.first) && !contains(optional, pair.first)) {
            return Status::Syntax;
        }
    }
    if (missingKeys(pairs, required)) return Status::BadArg;
    return Status::Ok;
}

Status OperationEngine::registerEntry(const Pairs &pairs, string &line) {
    Status code = enforceKeys(pairs, REQUIRED, OPTIONAL);
    if (code != Status::Ok) return code;
    const string &entryId = pairs.at("id");
    if (!validId(entryId) || !validName(pairs.at("name"))) return Status::Syntax;
    Entry candidate;
    candidate.entryId = entryId;
    candidate.kind = pairs.at("kind");
    candidate.name = pairs.at("name");
    candidate.cycle = pairs.at("cycle");
    candidate.month = 0;
    candidate.status = STATUS_ACTIVE;
    for (const string &key : {"amount", "day"}) {
        i64 value = 0;
        code = decodeInt(pairs.at(key), value);
        if (code != Status::Ok) return code;
        if (key == "amount") candidate.amount = value;
        else candidate.day = static_cast<int>(value);
    }
    if (pairs.has("month")) {
        i64 value = 0;
        code = decodeInt(pairs.at("month"), value);
        if (code != Status::Ok) return code;
        candidate.month = static_cast<int>(value);
    }
    if (pairs.has("status")) candidate.status = pairs.at("status");
    Entry built;
    code = buildEntry(candidate, built);
    if (code != Status::Ok) return code;
    auto snapshot = registry_.snapshot();
    code = registry_.add(built);
    if (code != Status::Ok) return code;
    journal_.record(snapshot, "REGISTER", entryId);
    line = "OK REGISTER id=" + entryId + " total=" + to_string(registry_.count());
    return Status::Ok;
}

Status OperationEngine::updateEntry(const Pairs &pairs, string &line) {
    Status code = enforceKeys(pairs, {"id", "field", "value"}, {});
    if (code != Status::Ok) return code;
    const string &entryId = pairs.at("id");
    if (!validId(entryId)) return Status::Syntax;
    const Entry *entry = registry_.get(entryId);
    if (entry == nullptr) return Status::NotFound;
    const string &field = pairs.at("field");
    if (!contains(FIELDS, field)) return Status::BadArg;
    Entry patched;
    code = applyPatch(*entry, field, pairs.at("value"), patched);
    if (code != Status::Ok) return code;
    auto snapshot = registry_.snapshot();
    registry_.replace(patched);
    journal_.record(snapshot, "UPDATE", entryId);
    line = "OK UPDATE id=" + entryId + " field=" + field + " value=" + pairs.at("value");
    return Status::Ok;
}

Status OperationEngine::removeEntry(const Pairs &pairs, string &line) {
    Status code = enforceKeys(pairs, {"id"}, {});
    if (code != Status::Ok) return code;
    const string &entryId = pairs.at("id");
    if (!validId(entryId)) return Status::Syntax;
    if (!registry_.containsId(entryId)) return Status::NotFound;
    auto snapshot = registry_.snapshot();
    registry_.remove(entryId);
    journal_.record(snapshot, "REMOVE", entryId);
    line = "OK REMOVE id=" + entryId + " total=" + to_string(registry_.count());
    return Status::Ok;
}

Status OperationEngine::rollback(const Pairs &pairs, string &line) {
    Status code = enforceKeys(pairs, {"n"}, {});
    if (code != Status::Ok) return code;
    i64 steps = 0;
    code = decodeInt(pairs.at("n"), steps);
    if (code != Status::Ok) return code;
    if (steps < 1) return Status::Range;
    if (journal_.depth() == 0) return Status::Empty;
    map<string, Entry> snapshot;
    if (!journal_.target(steps, snapshot)) return Status::Range;
    registry_.restore(snapshot);
    line = "OK ROLLBACK steps=" + to_string(steps) + " total=" + to_string(registry_.count());
    return Status::Ok;
}

} // namespace engine
