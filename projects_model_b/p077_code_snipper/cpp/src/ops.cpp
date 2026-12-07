#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Repository &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

string OperationEngine::register_snippet(const Fields &fields) {
    reject_unknown(fields, {"id", "lang", "title", "tags", "lines", "quality"});
    require_fields(fields, {"id", "lang", "title", "tags", "lines", "quality"});
    const i64 ident = get_int(fields, "id", 1, MAX_ID);
    if (registry_.contains(ident)) fail(Status::DupId);
    const Snippet snippet = build_snippet(fields, ident);
    journal_.record(ident, false, Snippet{});
    registry_.put(snippet);
    return "REGISTERED id=" + to_string(ident) + " quality=" + to_string(snippet.quality);
}

string OperationEngine::update_snippet(const Fields &fields) {
    require_fields(fields, {"id"});
    const i64 ident = get_int(fields, "id", 1, MAX_ID);
    const Snippet *found = registry_.get(ident);
    if (found == nullptr) fail(Status::NotFound);
    const Snippet old = *found;
    Fields changes;
    for (const auto &entry : fields.values) {
        if (entry.first != "id") changes.values[entry.first] = entry.second;
    }
    if (changes.values.empty()) fail(Status::BadArg);
    const Snippet fresh = apply_update(old, changes);
    journal_.record(ident, true, old);
    registry_.replace(old, fresh);
    return "UPDATED id=" + to_string(ident) + " quality=" + to_string(fresh.quality);
}

string OperationEngine::remove_snippet(const Fields &fields) {
    reject_unknown(fields, {"id"});
    require_fields(fields, {"id"});
    const i64 ident = get_int(fields, "id", 1, MAX_ID);
    const Snippet *found = registry_.get(ident);
    if (found == nullptr) fail(Status::NotFound);
    const Snippet old = *found;
    journal_.record(ident, true, old);
    registry_.remove(ident);
    return "REMOVED id=" + to_string(ident);
}

string OperationEngine::rollback(const Fields &fields) {
    reject_unknown(fields, {"steps"});
    require_fields(fields, {"steps"});
    const i64 steps = get_int(fields, "steps", 0, JOURNAL_MAX);
    vector<Snapshot> entries;
    if (!journal_.take(steps, entries)) fail(Status::Empty);
    for (const Snapshot &entry : entries) {
        registry_.restore(entry.ident, entry.existed, entry.snippet);
    }
    return "ROLLBACK restored=" + to_string(entries.size());
}
