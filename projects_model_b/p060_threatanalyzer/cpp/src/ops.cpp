#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
const vector<string> allowed = {"id", "severity", "confidence", "source", "category", "status"};
bool permitted(const string &key) { return find(allowed.begin(), allowed.end(), key) != allowed.end(); }
}

vector<string> OperationEngine::add(const map<string, string> &fields) {
    for (const auto &entry : fields) if (!permitted(entry.first)) fail("syntax");
    Threat threat = make_threat(fields);
    registry.add(threat);
    journal.record("add", nullptr, &threat);
    return {"OK register id=" + threat.id + " risk=" + to_string(threat.risk())};
}

vector<string> OperationEngine::update(const map<string, string> &fields) {
    if (!fields.count("id")) fail("arg");
    const Threat *current = registry.get(fields.at("id"));
    if (current == nullptr) fail("not_found");
    if (current->status == "closed") fail("locked");
    bool has_change = false;
    for (const auto &entry : fields) if (entry.first != "id") has_change = true;
    if (!has_change) fail("arg");
    Threat updated = *current;
    for (const auto &entry : fields) {
        if (entry.first != "id") apply_field(updated, entry.first, entry.second);
    }
    if (!same_threat(updated, *current)) journal.record("update", current, &updated);
    registry.put(updated);
    return {"OK update id=" + updated.id + " risk=" + to_string(updated.risk())};
}

vector<string> OperationEngine::remove(const map<string, string> &fields) {
    if (fields.size() != 1 || !fields.count("id")) fail("arg");
    const Threat *current = registry.get(fields.at("id"));
    if (current == nullptr) fail("not_found");
    const Threat snapshot = *current;
    journal.record("remove", &snapshot, nullptr);
    registry.remove(snapshot.id);
    return {"OK remove id=" + snapshot.id};
}

vector<string> OperationEngine::rollback(const map<string, string> &fields) {
    if (fields.size() != 1 || !fields.count("steps")) fail("arg");
    const i64 steps = parse_int(fields.at("steps"), 1, 100000);
    if (journal.count() == 0) fail("empty");
    if (static_cast<size_t>(steps) > journal.count()) fail("range");
    for (const JournalEntry &entry : journal.rewind(static_cast<size_t>(steps))) {
        if (entry.kind == "add") registry.remove(entry.after->id);
        else registry.put(entry.before.value());
    }
    return {"OK rollback undone=" + to_string(steps) + " threats=" + to_string(registry.count()) +
            " journal=" + to_string(journal.count())};
}
