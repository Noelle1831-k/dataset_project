#include "common.hpp"
using namespace std;
using namespace engine;

string engine::ops_tier(i64 score) {
    if (score >= kLandmarkThreshold) {
        return "landmark";
    }
    if (score >= kFeaturedThreshold) {
        return "featured";
    }
    return "emerging";
}

engine::Engine::Engine() {
    journal.seed(registry.snapshot());
}

Status engine::Engine::reg(const Fields& fields, string& message) {
    Item item;
    Status status = dom_build(fields, item);
    if (status != Status::Ok) {
        return status;
    }
    if (reg_find(registry, item.ident) != nullptr) {
        return Status::Conflict;
    }
    if (!reg_add(registry, item)) {
        return Status::Conflict;
    }
    int version = jrn_record(journal, registry.snapshot());
    ostringstream out;
    out << "OK REGISTER id=" << item.ident << " version=" << version
        << " tier=" << ops_tier(item.score);
    message = out.str();
    return Status::Ok;
}

Status engine::Engine::update(const Fields& fields, string& message) {
    if (fields.count("id") == 0) {
        return Status::BadArg;
    }
    string ident;
    if (!lex_slug(fields.at("id"), 16, ident)) {
        return Status::BadArg;
    }
    const Item* old = reg_find(registry, ident);
    if (old == nullptr) {
        return Status::NotFound;
    }
    Item item;
    Status status = dom_revise(*old, fields, item);
    if (status != Status::Ok) {
        return status;
    }
    if (!reg_replace(registry, item)) {
        return Status::NotFound;
    }
    int version = jrn_record(journal, registry.snapshot());
    ostringstream out;
    out << "OK UPDATE id=" << item.ident << " version=" << version
        << " tier=" << ops_tier(item.score);
    message = out.str();
    return Status::Ok;
}

Status engine::Engine::remove(const Fields& fields, string& message) {
    if (fields.size() != 1 || fields.count("id") == 0) {
        return Status::BadArg;
    }
    string ident;
    if (!lex_slug(fields.at("id"), 16, ident)) {
        return Status::BadArg;
    }
    if (!reg_remove(registry, ident)) {
        return Status::NotFound;
    }
    int version = jrn_record(journal, registry.snapshot());
    ostringstream out;
    out << "OK REMOVE id=" << ident << " version=" << version;
    message = out.str();
    return Status::Ok;
}

Status engine::Engine::rollback(const Fields& fields, string& message) {
    if (fields.size() != 1 || fields.count("version") == 0) {
        return Status::BadArg;
    }
    i64 target = 0;
    if (!lex_int(fields.at("version"), 0, numeric_limits<i64>::max(), target)) {
        return Status::BadArg;
    }
    int previous = jrn_current(journal);
    if (!jrn_contains(journal, target)) {
        return Status::Range;
    }
    reg_restore(registry, jrn_replay(journal, static_cast<int>(target)));
    int version = jrn_record(journal, registry.snapshot());
    ostringstream out;
    out << "OK ROLLBACK from=" << previous << " target=" << target
        << " version=" << version;
    message = out.str();
    return Status::Ok;
}

Status engine::ops_register(Engine& engine, const Fields& fields, string& message) {
    return engine.reg(fields, message);
}

Status engine::ops_update(Engine& engine, const Fields& fields, string& message) {
    return engine.update(fields, message);
}

Status engine::ops_remove(Engine& engine, const Fields& fields, string& message) {
    return engine.remove(fields, message);
}

Status engine::ops_rollback(Engine& engine, const Fields& fields, string& message) {
    return engine.rollback(fields, message);
}
