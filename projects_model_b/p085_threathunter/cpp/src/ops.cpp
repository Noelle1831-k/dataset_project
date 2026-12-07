#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

OperationEngine::OperationEngine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {
}

string OperationEngine::register_command(const vector<string>& tokens) {
    static const KeySet allowed = {
        "id", "severity", "confidence", "status", "source", "host",
    };
    Args args = parse_args(tokens);
    ensure_known(args, allowed);
    Record record = make_record(args);
    if (!registry_.add(record)) {
        fail(Status::Duplicate);
    }
    journal_.push(record.id, nullptr);
    return "OK REGISTER id=" + record.id + " risk=" + to_string(risk_score(record)) +
           " status=" + record.status + " total=" + to_string(registry_.size());
}

string OperationEngine::update_command(const vector<string>& tokens) {
    static const KeySet allowed = {
        "id", "severity", "confidence", "status", "source", "host",
    };
    Args args = parse_args(tokens);
    ensure_known(args, allowed);
    string id = decode_id(require_arg(args, "id"));
    const Record* record = registry_.find(id);
    if (record == nullptr) {
        fail(Status::NotFound);
    }
    Args changes = args;
    changes.erase("id");
    if (changes.empty()) {
        fail(Status::BadArg);
    }
    Record updated = apply_update(*record, changes);
    journal_.push(id, record);
    registry_.put(updated);
    return "OK UPDATE id=" + id + " risk=" + to_string(risk_score(updated)) +
           " status=" + updated.status + " total=" + to_string(registry_.size());
}

string OperationEngine::remove_command(const vector<string>& tokens) {
    static const KeySet allowed = {"id"};
    Args args = parse_args(tokens);
    ensure_known(args, allowed);
    string id = decode_id(require_arg(args, "id"));
    const Record* record = registry_.find(id);
    if (record == nullptr) {
        fail(Status::NotFound);
    }
    journal_.push(id, record);
    registry_.erase(id);
    return "OK REMOVE id=" + id + " total=" + to_string(registry_.size());
}

string OperationEngine::rollback_command(const vector<string>& tokens) {
    static const KeySet allowed = {"steps"};
    Args args = parse_args(tokens);
    ensure_known(args, allowed);
    auto found = args.find("steps");
    i64 raw = decode_int(found == args.end() ? "1" : found->second);
    i64 steps = bounded(raw, 1, 100);
    if (journal_.empty() || steps > journal_.size()) {
        fail(Status::Empty);
    }
    journal_.rollback(registry_, static_cast<int>(steps));
    return "OK ROLLBACK steps=" + to_string(steps) +
           " total=" + to_string(registry_.size());
}

}  // namespace engine
