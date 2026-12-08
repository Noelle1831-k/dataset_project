#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

string OperationEngine::severity_arg(const Args &args) const {
    const string value = decode_name(args.at("severity"));
    if (!valid_severity(value)) throw ProtocolError(Status::BadArg, "ARG");
    return value;
}

OpsResult OperationEngine::register_error(const Args &args) {
    require_keys(args, {"id", "project", "module", "severity", "occurrences", "msg"},
                 {"id", "project", "module", "severity"});
    const string error_id = decode_name(args.at("id"), 16);
    const string project = decode_name(args.at("project"), 20);
    const string module = decode_name(args.at("module"), 20);
    const string severity = severity_arg(args);
    i64 occurrences = 1;
    if (args.count("occurrences") != 0) occurrences = decode_int(args.at("occurrences"), 1, 1000);
    const string message = args.count("msg") != 0 ? decode_message(args.at("msg")) : "UNSPECIFIED";
    if (registry_.has(error_id)) return OpsResult{false, {"ERR DUPLICATE"}};
    journal_.record(registry_.snapshot());
    const i64 current = registry_.bump_tick();
    const Record record = make_record(error_id, project, module, severity, occurrences, message, current);
    registry_.add(record);
    return OpsResult{true, {"OK REGISTERED id=" + error_id + " tick=" + to_string(current) +
                            " score=" + to_string(risk_score(record, current))}};
}

OpsResult OperationEngine::update_error(const Args &args) {
    require_keys(args, {"id", "severity", "occurrences", "msg"}, {"id"});
    if (args.count("severity") == 0 && args.count("occurrences") == 0 && args.count("msg") == 0) {
        throw ProtocolError(Status::BadArg, "ARG");
    }
    const string error_id = decode_name(args.at("id"), 16);
    Record *record = registry_.get(error_id);
    if (record == nullptr) return OpsResult{false, {"ERR NOT_FOUND"}};
    const string severity = args.count("severity") != 0 ? severity_arg(args) : record->severity;
    const i64 occurrences = args.count("occurrences") != 0
        ? decode_int(args.at("occurrences"), 1, 1000) : record->occurrences;
    const string message = args.count("msg") != 0 ? decode_message(args.at("msg")) : record->msg;
    journal_.record(registry_.snapshot());
    const i64 current = registry_.bump_tick();
    record->severity = severity;
    record->occurrences = occurrences;
    record->msg = message;
    record->updated = current;
    return OpsResult{true, {"OK UPDATED id=" + error_id + " tick=" + to_string(current) +
                            " score=" + to_string(risk_score(*record, current))}};
}

OpsResult OperationEngine::resolve_error(const Args &args) {
    require_keys(args, {"id"}, {"id"});
    const string error_id = decode_name(args.at("id"), 16);
    Record *record = registry_.get(error_id);
    if (record == nullptr) return OpsResult{false, {"ERR NOT_FOUND"}};
    if (record->status == "RESOLVED") return OpsResult{false, {"ERR STATE"}};
    journal_.record(registry_.snapshot());
    const i64 current = registry_.bump_tick();
    record->status = "RESOLVED";
    record->updated = current;
    return OpsResult{true, {"OK RESOLVED id=" + error_id + " tick=" + to_string(current)}};
}

OpsResult OperationEngine::rollback(const Args &args) {
    require_keys(args, {"steps"}, {"steps"});
    const i64 steps = decode_int(args.at("steps"), 1, 1000);
    if (journal_.empty()) return OpsResult{false, {"ERR EMPTY"}};
    Snapshot snapshot;
    if (!journal_.rewind(steps, snapshot)) return OpsResult{false, {"ERR RANGE"}};
    registry_.restore(snapshot);
    return OpsResult{true, {"OK ROLLBACK steps=" + to_string(steps) +
                            " tick=" + to_string(registry_.tick()) +
                            " records=" + to_string(registry_.count())}};
}

}  // namespace engine
