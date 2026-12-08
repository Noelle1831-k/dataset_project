#include "common.hpp"

namespace engine {

using namespace std;

namespace {

const vector<string> &mutable_fields() {
    static const vector<string> fields = {"seed", "scale", "octaves", "contrast", "blend", "tiling"};
    return fields;
}

Status require_id(const map<string, string> &fields, string &tid) {
    auto entry = fields.find("id");
    if (entry == fields.end()) {
        return Status::Syntax;
    }
    if (!is_ident(entry->second)) {
        return Status::BadArg;
    }
    tid = entry->second;
    return Status::Ok;
}

}  // namespace

Status OperationEngine::define(const map<string, string> &fields) {
    string tid;
    Status status = require_id(fields, tid);
    if (status != Status::Ok) {
        return status;
    }
    if (registry.has(tid)) {
        return Status::Duplicate;
    }
    Texture tex;
    status = build_texture(tid, fields, tex);
    if (status != Status::Ok) {
        return status;
    }
    journal.push("DEFINE", registry.snapshot());
    registry.add(tex);
    registry.define_count += 1;
    define_calls += 1;
    return Status::Ok;
}

Status OperationEngine::update(const map<string, string> &fields) {
    string tid;
    Status status = require_id(fields, tid);
    if (status != Status::Ok) {
        return status;
    }
    size_t patched = 0;
    for (const string &key : mutable_fields()) {
        if (fields.find(key) != fields.end()) {
            patched += 1;
        }
    }
    if (patched == 0) {
        return Status::BadArg;
    }
    const Texture *current = registry.get(tid);
    if (current == nullptr) {
        return Status::NotFound;
    }
    Texture updated;
    status = apply_fields(*current, fields, updated);
    if (status != Status::Ok) {
        return status;
    }
    journal.push("UPDATE", registry.snapshot());
    registry.replace(updated);
    registry.update_count += 1;
    update_calls += 1;
    return Status::Ok;
}

Status OperationEngine::remove(const map<string, string> &fields) {
    string tid;
    Status status = require_id(fields, tid);
    if (status != Status::Ok) {
        return status;
    }
    if (registry.get(tid) == nullptr) {
        return Status::NotFound;
    }
    journal.push("REMOVE", registry.snapshot());
    registry.remove(tid);
    registry.remove_count += 1;
    remove_calls += 1;
    return Status::Ok;
}

Status OperationEngine::rollback(const map<string, string> &fields) {
    auto entry = fields.find("steps");
    if (entry == fields.end()) {
        return Status::Syntax;
    }
    i64 steps = 0;
    Status status = decode_int("steps", entry->second, steps);
    if (status != Status::Ok) {
        return status;
    }
    if (steps > journal.depth()) {
        return Status::Rollback;
    }
    Snapshot snap;
    if (!journal.rollback(steps, snap)) {
        return Status::Rollback;
    }
    registry.restore(snap);
    rollback_calls += 1;
    return Status::Ok;
}

}  // namespace engine
