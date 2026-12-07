#include "common.hpp"
using namespace std;
using namespace engine;

static const vector<string> REGISTER_KEYS = {"id", "zone", "threat", "stealth", "bounty"};
static const vector<string> UPDATE_KEYS = {"id", "threat", "stealth", "bounty", "status"};
static const vector<string> STATUSES = {"ACTIVE", "NEUTRALIZED", "EVADED"};

vector<string> OperationEngine::register_target(const TokenMap& tokens) {
    validate_keys(tokens, REGISTER_KEYS, REGISTER_KEYS);
    string id = parse_id(tokens.at("id"));
    if (registry.has(id)) throw EngineError{"EXISTS"};
    Target target = make_target(id, parse_zone(tokens.at("zone")),
        parse_uint(tokens.at("threat"), 0, 1000), parse_uint(tokens.at("stealth"), 0, 1000),
        parse_uint(tokens.at("bounty"), 1, 999999));
    registry.add(target);
    journal.record(id, "REGISTER", nullptr, &target);
    return {"OK REGISTER id=" + id + " count=" + to_string(registry.count())};
}

vector<string> OperationEngine::update(const TokenMap& tokens) {
    validate_keys(tokens, {"id"}, UPDATE_KEYS);
    string id = parse_id(tokens.at("id"));
    const Target* found = registry.get(id);
    if (found == nullptr) throw EngineError{"NOTFOUND"};
    if (tokens.count("threat") + tokens.count("stealth") + tokens.count("bounty") + tokens.count("status") == 0)
        throw EngineError{"ARG"};
    Target before = *found;
    i64 dt = tokens.count("threat") ? parse_signed(tokens.at("threat"), -1000, 1000) : 0;
    i64 ds = tokens.count("stealth") ? parse_signed(tokens.at("stealth"), -1000, 1000) : 0;
    i64 db = tokens.count("bounty") ? parse_signed(tokens.at("bounty"), -999998, 999998) : 0;
    string status;
    bool has_status = tokens.count("status") != 0;
    if (has_status) status = parse_choice(tokens.at("status"), STATUSES);
    Target after = apply_patch(before, dt, ds, db, has_status ? &status : nullptr);
    registry.put(after);
    journal.record(id, "UPDATE", &before, &after);
    vector<string> lines = {"OK UPDATE id=" + id + " threat=" + to_string(after.threat) +
        " stealth=" + to_string(after.stealth) + " bounty=" + to_string(after.bounty) +
        " status=" + after.status};
    if (after.threat >= 800) lines.push_back("ALERT HIGH_THREAT id=" + id + " threat=" + to_string(after.threat));
    if (after.stealth >= 900) lines.push_back("ALERT GHOST_PROTOCOL id=" + id + " stealth=" + to_string(after.stealth));
    return lines;
}

vector<string> OperationEngine::remove_target(const TokenMap& tokens) {
    validate_keys(tokens, {"id"}, {"id"});
    string id = parse_id(tokens.at("id"));
    bool found = false;
    Target before = registry.remove(id, found);
    if (!found) throw EngineError{"NOTFOUND"};
    journal.record(id, "REMOVE", &before, nullptr);
    return {"OK REMOVE id=" + id + " count=" + to_string(registry.count())};
}

vector<string> OperationEngine::rollback(const TokenMap& tokens) {
    validate_keys(tokens, {"steps"}, {"steps"});
    size_t steps = static_cast<size_t>(parse_uint(tokens.at("steps"), 1, 100));
    if (journal.depth() == 0) throw EngineError{"EMPTY"};
    if (steps > journal.depth()) throw EngineError{"RANGE"};
    vector<JournalEntry> batch = journal.take(steps);
    for (auto item = batch.rbegin(); item != batch.rend(); ++item) {
        if (!item->has_before) {
            bool ignored = false;
            registry.remove(item->ident, ignored);
        } else {
            registry.put(item->before);
        }
    }
    return {"OK ROLLBACK steps=" + to_string(steps) + " undone=" + to_string(batch.size()) +
        " count=" + to_string(registry.count()) + " journal=" + to_string(journal.depth())};
}
