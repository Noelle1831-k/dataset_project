#include "common.hpp"

using namespace std;
using namespace engine;

void OperationEngine::capture() {
    journal.capture(registry.snapshot());
}

vector<string> OperationEngine::handle_register(
        const map<string, string> &args) {
    require_keys(args, {"id", "name", "kind", "score", "verdict"},
                 {"id", "name", "kind", "score"});
    const string &id = args.at("id");
    if (!valid_id(id)) throw EngineError("ID");
    const string kind = normalize_enum(args.at("kind"), kind_values(), "KIND");
    const i64 score = optional_int(args, "score", 0);
    if (score < 0 || score > 10000) throw EngineError("SCORE");
    string verdict = "CLEAN";
    const auto found = args.find("verdict");
    if (found != args.end()) {
        verdict = normalize_enum(found->second, verdict_values(), "VERDICT");
    }
    const ThreatRecord record = build_record(id, args.at("name"), kind, score, verdict);
    if (registry.contains(record.id)) throw EngineError("DUPLICATE");
    if (registry.size() >= 1000) throw EngineError("CAPACITY");
    capture();
    const Status status = registry.insert(record);
    if (status != Status::Ok) throw EngineError("CAPACITY");
    ostringstream line;
    line << "OK REGISTERED id=" << record.id << " kind=" << record.kind
         << " score=" << record.score << " verdict=" << record.verdict
         << " band=" << risk_band(record.score)
         << " action=" << action_for(record.verdict);
    return {line.str()};
}

vector<string> OperationEngine::handle_update(
        const map<string, string> &args) {
    require_keys(args, {"id", "score", "verdict"}, {"id"});
    if (args.count("score") == 0 && args.count("verdict") == 0) {
        throw EngineError("ARGS");
    }
    const string &id = args.at("id");
    if (!valid_id(id)) throw EngineError("ID");
    const ThreatRecord *current = registry.get(id);
    if (current == nullptr) throw EngineError("NOT_FOUND");
    ThreatRecord record = *current;
    record.score = optional_int(args, "score", record.score);
    if (record.score < 0 || record.score > 10000) throw EngineError("SCORE");
    const auto found = args.find("verdict");
    if (found != args.end()) {
        record.verdict = normalize_enum(found->second, verdict_values(), "VERDICT");
    }
    capture();
    const Status status = registry.replace(record);
    if (status != Status::Ok) throw EngineError("NOT_FOUND");
    ostringstream line;
    line << "OK UPDATED id=" << record.id << " score=" << record.score
         << " verdict=" << record.verdict << " band=" << risk_band(record.score)
         << " action=" << action_for(record.verdict);
    return {line.str()};
}

vector<string> OperationEngine::handle_remove(
        const map<string, string> &args) {
    require_keys(args, {"id"}, {"id"});
    const string &id = args.at("id");
    if (!valid_id(id)) throw EngineError("ID");
    const ThreatRecord *current = registry.get(id);
    if (current == nullptr) throw EngineError("NOT_FOUND");
    const string removed_id = current->id;
    capture();
    const Status status = registry.remove(id);
    if (status != Status::Ok) throw EngineError("NOT_FOUND");
    return {"OK REMOVED id=" + removed_id};
}

vector<string> OperationEngine::handle_rollback(
        const map<string, string> &args) {
    require_keys(args, {"n"}, {});
    const i64 steps = optional_int(args, "n", 1);
    if (steps < 1 || steps > 100) throw EngineError("RANGE");
    const Status status = journal.rollback(registry, steps);
    if (status != Status::Ok) throw EngineError("RANGE");
    ostringstream line;
    line << "OK ROLLBACK steps=" << steps << " restored=" << steps;
    return {line.str()};
}
