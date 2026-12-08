#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &repository, JournalLog &journal)
    : repository_(repository), journal_(journal) {}

Status OperationEngine::decode_measurements(const string &total_text,
                                            const string &covered_text,
                                            i64 &total, i64 &covered) const {
    auto parsed_total = parse_uint(total_text, 1, MAX_TOTAL);
    auto parsed_covered = parse_uint(covered_text, 0, MAX_TOTAL);
    if (!parsed_total.has_value() || !parsed_covered.has_value()) {
        return Status::Range;
    }
    total = *parsed_total;
    covered = *parsed_covered;
    if (covered > total) {
        return Status::Range;
    }
    return Status::Ok;
}

vector<string> OperationEngine::success_lines(const string &command,
                                               const FileRecord &record) const {
    vector<string> lines;
    lines.push_back("OK " + command + " " + record.file_id + " " +
                    to_string(record.bps) + " " + record.heat);
    if (record.bps < CRITICAL_BELOW) {
        lines.push_back("ALERT " + record.file_id);
    }
    return lines;
}

vector<string> OperationEngine::register_file(const vector<string> &args) {
    if (args.size() != 4) {
        return {"ERR SYNTAX"};
    }
    if (!valid_identifier(args[0]) || !valid_path(args[1])) {
        return {"ERR ARG"};
    }
    i64 total = 0;
    i64 covered = 0;
    if (decode_measurements(args[2], args[3], total, covered) != Status::Ok) {
        return {"ERR RANGE"};
    }
    if (repository_.find(args[0]).has_value()) {
        return {"ERR EXISTS"};
    }
    auto record = build_record(args[0], args[1], total, covered);
    if (!record.has_value()) {
        return {"ERR RANGE"};
    }
    repository_.add(*record);
    journal_.record("REGISTER", args[0], nullopt);
    return success_lines("REGISTER", *record);
}

vector<string> OperationEngine::update_file(const vector<string> &args) {
    if (args.size() != 3) {
        return {"ERR SYNTAX"};
    }
    if (!valid_identifier(args[0])) {
        return {"ERR ARG"};
    }
    auto before = repository_.find(args[0]);
    if (!before.has_value()) {
        return {"ERR NOTFOUND"};
    }
    i64 total = 0;
    i64 covered = 0;
    if (decode_measurements(args[1], args[2], total, covered) != Status::Ok) {
        return {"ERR RANGE"};
    }
    auto after = replace_measurements(*before, total, covered);
    if (!after.has_value()) {
        return {"ERR RANGE"};
    }
    repository_.update(*after);
    journal_.record("UPDATE", args[0], *before);
    return success_lines("UPDATE", *after);
}

vector<string> OperationEngine::remove_file(const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    if (!valid_identifier(args[0])) {
        return {"ERR ARG"};
    }
    auto before = repository_.find(args[0]);
    if (!before.has_value()) {
        return {"ERR NOTFOUND"};
    }
    repository_.remove(args[0]);
    journal_.record("REMOVE", args[0], *before);
    return {"OK REMOVE " + args[0]};
}

vector<string> OperationEngine::rollback(const vector<string> &args) {
    if (args.size() > 1) {
        return {"ERR SYNTAX"};
    }
    size_t count = 1;
    if (args.size() == 1) {
        auto parsed = parse_uint(args[0], 1, 1000);
        if (!parsed.has_value()) {
            return {"ERR RANGE"};
        }
        count = static_cast<size_t>(*parsed);
    }
    if (journal_.depth() < count) {
        return {"ERR EMPTY"};
    }
    size_t reverted = journal_.undo(repository_, count);
    return {"OK ROLLBACK " + to_string(reverted) + " " + to_string(repository_.count())};
}
