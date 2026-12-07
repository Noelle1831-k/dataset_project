#include "common.hpp"

using namespace std;
using namespace engine;

Operations::Operations(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Status Operations::checkParent(const Entity &entity, const string *previousParent) const {
    if (entity.kind == "star") {
        return entity.parent == "-" ? Status::Ok : Status::Constraint;
    }
    if (entity.parent == "-" || !registry_.contains(entity.parent)) {
        return Status::Constraint;
    }
    if (entity.parent == entity.ident) {
        return Status::Constraint;
    }
    if (previousParent != nullptr && entity.parent != *previousParent
        && registry_.isDescendant(entity.parent, entity.ident)) {
        return Status::Constraint;
    }
    return Status::Ok;
}

Status Operations::registerBody(const Args &args, string &out) {
    Status status = rejectUnknown(args, {"id", "name", "kind", "parent",
                                         "orbit_km", "radius_km", "period_days"});
    if (status != Status::Ok) {
        return status;
    }
    Entity entity;
    status = makeEntity(args, 0, entity);
    if (status != Status::Ok) {
        return status;
    }
    if (registry_.contains(entity.ident)) {
        return Status::Exists;
    }
    status = checkParent(entity, nullptr);
    if (status != Status::Ok) {
        return status;
    }
    registry_.add(entity);
    journal_.recordAdd(entity);
    out = "OK REGISTER id=" + entity.ident;
    return Status::Ok;
}

Status Operations::update(const Args &args, string &out) {
    Status status = rejectUnknown(args, {"id", "field", "value"});
    if (status != Status::Ok) {
        return status;
    }
    string ident;
    string field;
    string value;
    if (requireArg(args, "id", ident) != Status::Ok
        || requireArg(args, "field", field) != Status::Ok
        || requireArg(args, "value", value) != Status::Ok) {
        return Status::BadArg;
    }
    Entity *before = registry_.find(ident);
    if (before == nullptr) {
        return Status::NotFound;
    }
    Entity after = *before;
    status = applyField(after, field, value);
    if (status != Status::Ok) {
        return status;
    }
    status = checkParent(after, &before->parent);
    if (status != Status::Ok) {
        return status;
    }
    journal_.recordUpdate(*before, after);
    registry_.replace(after);
    out = "OK UPDATE id=" + ident + " field=" + field + " value=" + value;
    return Status::Ok;
}

Status Operations::remove(const Args &args, string &out) {
    Status status = rejectUnknown(args, {"id"});
    if (status != Status::Ok) {
        return status;
    }
    string ident;
    if (requireArg(args, "id", ident) != Status::Ok) {
        return Status::BadArg;
    }
    const Entity *entity = registry_.find(ident);
    if (entity == nullptr) {
        return Status::NotFound;
    }
    if (registry_.childCount(ident) > 0) {
        return Status::Constraint;
    }
    journal_.recordRemove(*entity);
    registry_.remove(ident);
    out = "OK REMOVE id=" + ident;
    return Status::Ok;
}

Status Operations::inspect(const Args &args, string &out) const {
    Status status = rejectUnknown(args, {"id"});
    if (status != Status::Ok) {
        return status;
    }
    string ident;
    if (requireArg(args, "id", ident) != Status::Ok) {
        return Status::BadArg;
    }
    const Entity *entity = registry_.find(ident);
    if (entity == nullptr) {
        return Status::NotFound;
    }
    out = entityLine(*entity, registry_.childCount(ident), "ENTITY");
    return Status::Ok;
}

Status Operations::rollback(const Args &args, string &out) {
    Status status = rejectUnknown(args, {"steps"});
    if (status != Status::Ok) {
        return status;
    }
    string text;
    i64 parsed = 0;
    if (requireArg(args, "steps", text) != Status::Ok
        || parseInteger(text, 1, 1024, parsed) != Status::Ok) {
        return Status::BadArg;
    }
    if (static_cast<int>(parsed) > static_cast<int>(journal_.size())) {
        return Status::Range;
    }
    const int restored = journal_.rollback(registry_, static_cast<int>(parsed));
    out = "OK ROLLBACK steps=" + to_string(parsed) + " restored=" + to_string(restored);
    return Status::Ok;
}
