#include "common.hpp"

using namespace std;
using namespace engine;

void engine::check_schema(const Args &args, const vector<string> &required,
                          const vector<string> &optional) {
    for (const auto &entry : args) {
        bool accepted = false;
        for (const string &key : required) {
            accepted = accepted || entry.first == key;
        }
        for (const string &key : optional) {
            accepted = accepted || entry.first == key;
        }
        if (!accepted) {
            throw ProtocolError(Status::BadArg, "unknown-field");
        }
    }
    for (const string &key : required) {
        if (!has_arg(args, key)) {
            throw ProtocolError(Status::BadArg, "missing-field");
        }
    }
}

vector<string> OperationEngine::register_record(const Args &args) {
    check_schema(args,
                 {"id", "title", "dept", "date", "duration", "attendees"},
                 {"owner", "actions", "decisions"});
    string record_id = valid_name(*find_arg(args, "id"), 16);
    if (registry.contains(record_id)) {
        throw ProtocolError(Status::Duplicate, "existing-id");
    }
    Record record = build_record(args);
    journal.record(record.id, nullptr);
    registry.put(record);
    return {"OK REGISTER id=" + record.id + " version=" + to_string(record.version)};
}

vector<string> OperationEngine::update_record(const Args &args) {
    const vector<string> mutable_fields = {
        "title", "dept", "owner", "date", "duration", "attendees",
        "actions", "decisions", "status"
    };
    check_schema(args, {"id"}, mutable_fields);
    string record_id = valid_name(*find_arg(args, "id"), 16);
    const Record *found = registry.find(record_id);
    if (found == nullptr) {
        throw ProtocolError(Status::NotFound, "missing-id");
    }
    Record before = *found;
    Args payload;
    for (const auto &entry : args) {
        if (entry.first != "id") {
            payload.push_back(entry);
        }
    }
    Record amended = apply_update(before, payload);
    journal.record(before.id, &before);
    registry.put(amended);
    return {"OK UPDATE id=" + amended.id + " version=" + to_string(amended.version)};
}

vector<string> OperationEngine::remove_record(const Args &args) {
    check_schema(args, {"id"}, {});
    string record_id = valid_name(*find_arg(args, "id"), 16);
    const Record *found = registry.find(record_id);
    if (found == nullptr) {
        throw ProtocolError(Status::NotFound, "missing-id");
    }
    Record before = *found;
    journal.record(before.id, &before);
    registry.erase(before.id);
    return {"OK REMOVE id=" + before.id};
}

vector<string> OperationEngine::rollback_record(const Args &args) {
    check_schema(args, {"id"}, {"steps"});
    string record_id = valid_name(*find_arg(args, "id"), 16);
    i64 steps = 1;
    if (const string *value = find_arg(args, "steps")) {
        steps = parse_int(*value, 1, 10);
    }
    if (static_cast<size_t>(steps) > journal.depth(record_id)) {
        throw ProtocolError(Status::Empty, "no-snapshots");
    }
    vector<optional<Record>> snapshots = journal.consume(record_id, steps);
    if (snapshots.empty()) {
        throw ProtocolError(Status::Empty, "no-snapshots");
    }
    bool exists = false;
    i64 version = 0;
    for (const optional<Record> &snapshot : snapshots) {
        if (snapshot.has_value()) {
            registry.put(*snapshot);
            exists = true;
            version = snapshot->version;
        } else {
            registry.erase(record_id);
            exists = false;
            version = 0;
        }
    }
    if (!exists) {
        return {"OK ROLLBACK id=" + record_id + " state=absent version=0"};
    }
    return {"OK ROLLBACK id=" + record_id + " version=" + to_string(version)};
}

vector<string> OperationEngine::inspect_record(const Args &args) {
    check_schema(args, {"id"}, {});
    string record_id = valid_name(*find_arg(args, "id"), 16);
    const Record *found = registry.find(record_id);
    if (found == nullptr) {
        throw ProtocolError(Status::NotFound, "missing-id");
    }
    return {"OK INSPECT " + found->detail() + " journal=" + to_string(journal.depth(record_id))};
}
