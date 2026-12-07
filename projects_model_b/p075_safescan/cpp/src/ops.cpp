#include "common.hpp"

using namespace std;

namespace engine {

namespace {

const vector<string> FIELDS = {"size", "risk", "path", "quarantine"};

}

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {
}

vector<string> OperationEngine::do_register(const vector<string> &args) {
    if (args.size() != 4) {
        return {error_line(Status::Syntax)};
    }
    string rid;
    string path;
    if (!parse_id(args[0], rid) || !parse_path(args[1], path)) {
        return {error_line(Status::BadArg)};
    }
    i64 size_kb = 0;
    i64 risk = 0;
    if (!parse_uint(args[2], 1, MAX_SIZE, size_kb) ||
        !parse_uint(args[3], 0, MAX_RISK, risk)) {
        return {error_line(Status::Bounds)};
    }
    if (registry_.has(rid)) {
        return {error_line(Status::Duplicate)};
    }
    if (registry_.size() >= MAX_FILES) {
        return {error_line(Status::Limit)};
    }
    journal_.record(registry_.snapshot());
    Record rec = make_record(rid, path, size_kb, risk);
    registry_.insert(rec);
    return {"OK REGISTER " + rid + " " + status_of(rec)};
}

vector<string> OperationEngine::do_remove(const vector<string> &args) {
    if (args.size() != 1) {
        return {error_line(Status::Syntax)};
    }
    string rid;
    if (!parse_id(args[0], rid)) {
        return {error_line(Status::BadArg)};
    }
    if (!registry_.has(rid)) {
        return {error_line(Status::NotFound)};
    }
    journal_.record(registry_.snapshot());
    registry_.erase(rid);
    return {"OK REMOVE " + rid};
}

vector<string> OperationEngine::do_update(const vector<string> &args) {
    if (args.size() != 3) {
        return {error_line(Status::Syntax)};
    }
    string rid;
    string field;
    if (!parse_id(args[0], rid) || !parse_mode(args[1], FIELDS, field)) {
        return {error_line(Status::BadArg)};
    }
    Record *rec = registry_.find_mut(rid);
    if (rec == nullptr) {
        return {error_line(Status::NotFound)};
    }
    i64 number = 0;
    string text;
    if (field == "path") {
        if (!parse_path(args[2], text)) {
            return {error_line(Status::BadArg)};
        }
    } else if (field == "size") {
        if (!parse_uint(args[2], 1, MAX_SIZE, number)) {
            return {error_line(Status::Bounds)};
        }
    } else if (field == "risk") {
        if (!parse_uint(args[2], 0, MAX_RISK, number)) {
            return {error_line(Status::Bounds)};
        }
    } else if (!parse_uint(args[2], 0, 1, number)) {
        return {error_line(Status::Bounds)};
    }
    if (field == "quarantine" && number == 1 &&
        base_status(rec->risk) != STATUS_INFECTED) {
        return {error_line(Status::Quarantine)};
    }
    bool same = false;
    if (field == "path") {
        same = rec->path == text;
    } else if (field == "size") {
        same = rec->size_kb == number;
    } else if (field == "risk") {
        same = rec->risk == number;
    } else {
        same = rec->quarantine == static_cast<int>(number);
    }
    if (same) {
        return {error_line(Status::NoChange)};
    }
    journal_.record(registry_.snapshot());
    if (field == "path") {
        rec->path = text;
    } else if (field == "size") {
        rec->size_kb = number;
    } else if (field == "risk") {
        rec->risk = number;
    } else {
        rec->quarantine = static_cast<int>(number);
    }
    string shown = field == "path" ? text : to_string(number);
    return {"OK UPDATE " + rid + " " + field + " " + shown + " " + status_of(*rec)};
}

vector<string> OperationEngine::do_rollback(const vector<string> &args) {
    if (args.size() != 1) {
        return {error_line(Status::Syntax)};
    }
    i64 steps = 0;
    if (!parse_uint(args[0], 1, static_cast<i64>(MAX_JOURNAL), steps)) {
        return {error_line(Status::Bounds)};
    }
    if (static_cast<size_t>(steps) > journal_.depth()) {
        return {error_line(Status::Journal)};
    }
    vector<Record> snap;
    journal_.rewind(static_cast<int>(steps), snap);
    registry_.restore(snap);
    return {"OK ROLLBACK " + to_string(steps) +
            " restored=" + to_string(registry_.size()) +
            " depth=" + to_string(journal_.depth())};
}

vector<string> OperationEngine::execute(const string &verb, const vector<string> &args) {
    if (verb == "REGISTER") {
        return do_register(args);
    }
    if (verb == "UPDATE") {
        return do_update(args);
    }
    if (verb == "REMOVE") {
        return do_remove(args);
    }
    if (verb == "ROLLBACK") {
        return do_rollback(args);
    }
    return {error_line(Status::Unknown)};
}

}
