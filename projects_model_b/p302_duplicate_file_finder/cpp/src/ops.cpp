#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> OperationEngine::apply(const string &command, const Fields &fields) {
    if (command == "INDEX") return index(fields);
    if (command == "UPDATE") return update(fields);
    if (command == "REMOVE") return remove(fields);
    if (command == "ROLLBACK") return rollback(fields);
    throw ProtocolError(Status::Syntax);
}

vector<string> OperationEngine::index(const Fields &fields) {
    requireOnly(fields, {"id", "name", "size", "hash", "path"});
    FileRecord record = createRecord(fields);
    if (repo.contains(record.id)) throw ProtocolError(Status::Duplicate);
    if (repo.size() >= static_cast<size_t>(MAX_ACTIVE)) throw ProtocolError(Status::Range);
    journal.record("INDEX", repo.snapshot());
    repo.add(record);
    return {"OK INDEX id=" + record.id + " active=" + to_string(repo.size())};
}

vector<string> OperationEngine::update(const Fields &fields) {
    requireOnly(fields, {"id", "name", "size", "hash", "path"});
    if (!fields.count("id")) throw ProtocolError(Status::BadArg);
    validateId(fields.at("id"));
    string id = fields.at("id");
    if (!fields.count("name") && !fields.count("size") && !fields.count("hash") && !fields.count("path"))
        throw ProtocolError(Status::BadArg);
    const FileRecord *current = repo.get(id);
    if (current == nullptr) throw ProtocolError(Status::NotFound);
    FileRecord replacement = updateRecord(*current, fields);
    journal.record("UPDATE", repo.snapshot());
    repo.replace(replacement);
    return {"OK UPDATE id=" + id + " active=" + to_string(repo.size())};
}

vector<string> OperationEngine::remove(const Fields &fields) {
    requireOnly(fields, {"id"});
    if (!fields.count("id")) throw ProtocolError(Status::BadArg);
    validateId(fields.at("id"));
    string id = fields.at("id");
    if (!repo.contains(id)) throw ProtocolError(Status::NotFound);
    journal.record("REMOVE", repo.snapshot());
    repo.remove(id);
    return {"OK REMOVE id=" + id + " active=" + to_string(repo.size())};
}

vector<string> OperationEngine::rollback(const Fields &fields) {
    requireOnly(fields, {"steps"});
    if (!fields.count("steps")) throw ProtocolError(Status::BadArg);
    size_t steps = static_cast<size_t>(parseUint(fields.at("steps"), 0, MAX_ROLLBACK));
    if (steps > 0 && journal.empty()) throw ProtocolError(Status::Empty);
    size_t applied = journal.rollback(steps, [this](const Snapshot &snapshot) { repo.restore(snapshot); });
    return {"OK ROLLBACK applied=" + to_string(applied) + " active=" + to_string(repo.size()) + " history=" + to_string(journal.size())};
}
