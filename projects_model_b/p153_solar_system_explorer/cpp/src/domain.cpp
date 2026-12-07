#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const char *kinds[] = {"star", "planet", "moon", "dwarf", "comet"};
const char *fields[] = {"name", "kind", "parent", "orbit_km", "radius_km", "period_days"};

bool validId(const string &text) {
    if (text.empty() || text.size() > 24 || text[0] < 'a' || text[0] > 'z') {
        return false;
    }
    for (char ch : text) {
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool validName(const string &text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (char ch : text) {
        const bool okay = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')
            || (ch >= '0' && ch <= '9') || ch == '_' || ch == '.' || ch == '-';
        if (!okay) {
            return false;
        }
    }
    return true;
}

}  // namespace

bool engine::kindValid(const string &kind) {
    for (const char *candidate : kinds) {
        if (kind == candidate) {
            return true;
        }
    }
    return false;
}

Status engine::makeEntity(const Args &args, int seq, Entity &out) {
    string id;
    string name;
    string kind;
    string parent;
    string orbit;
    string radius;
    string period;
    if (requireArg(args, "id", id) != Status::Ok || !validId(id)) {
        return Status::BadArg;
    }
    if (requireArg(args, "name", name) != Status::Ok || !validName(name)) {
        return Status::BadArg;
    }
    if (requireArg(args, "kind", kind) != Status::Ok || !kindValid(kind)) {
        return Status::BadArg;
    }
    if (requireArg(args, "parent", parent) != Status::Ok
        || (parent != "-" && !validId(parent))) {
        return Status::BadArg;
    }
    if (requireArg(args, "orbit_km", orbit) != Status::Ok
        || requireArg(args, "radius_km", radius) != Status::Ok
        || requireArg(args, "period_days", period) != Status::Ok) {
        return Status::BadArg;
    }
    i64 orbitValue = 0;
    i64 radiusValue = 0;
    i64 periodValue = 0;
    if (parseInteger(orbit, 0, kMaxOrbit, orbitValue) != Status::Ok
        || parseInteger(radius, 1, kMaxRadius, radiusValue) != Status::Ok
        || parseInteger(period, 0, kMaxPeriod, periodValue) != Status::Ok) {
        return Status::BadArg;
    }
    out = Entity{id, name, kind, parent, orbitValue, radiusValue, periodValue, seq};
    return checkInvariants(out);
}

Status engine::checkInvariants(const Entity &entity) {
    if (!validId(entity.ident) || !validName(entity.name) || !kindValid(entity.kind)) {
        return Status::BadArg;
    }
    if (entity.kind == "star" && entity.parent != "-") {
        return Status::Constraint;
    }
    if (entity.kind != "star" && entity.parent == "-") {
        return Status::Constraint;
    }
    if (entity.radiusKm < 1 || entity.orbitKm < 0 || entity.periodDays < 0) {
        return Status::BadArg;
    }
    return Status::Ok;
}

Status engine::applyField(Entity &entity, const string &field, const string &value) {
    bool mutableField = false;
    for (const char *candidate : fields) {
        if (field == candidate) {
            mutableField = true;
        }
    }
    if (!mutableField) {
        return Status::BadArg;
    }
    if (field == "name") {
        if (!validName(value)) {
            return Status::BadArg;
        }
        entity.name = value;
    } else if (field == "kind") {
        if (!kindValid(value)) {
            return Status::BadArg;
        }
        entity.kind = value;
    } else if (field == "parent") {
        if (value != "-" && !validId(value)) {
            return Status::BadArg;
        }
        entity.parent = value;
    } else if (field == "orbit_km") {
        i64 parsed = 0;
        if (parseInteger(value, 0, kMaxOrbit, parsed) != Status::Ok) {
            return Status::BadArg;
        }
        entity.orbitKm = parsed;
    } else if (field == "radius_km") {
        i64 parsed = 0;
        if (parseInteger(value, 1, kMaxRadius, parsed) != Status::Ok) {
            return Status::BadArg;
        }
        entity.radiusKm = parsed;
    } else {
        i64 parsed = 0;
        if (parseInteger(value, 0, kMaxPeriod, parsed) != Status::Ok) {
            return Status::BadArg;
        }
        entity.periodDays = parsed;
    }
    return checkInvariants(entity);
}

Status engine::metricValue(const Entity &entity, const string &metric, i64 &out) {
    if (metric == "radius") {
        out = entity.radiusKm;
        return Status::Ok;
    }
    if (metric == "orbit") {
        out = entity.orbitKm;
        return Status::Ok;
    }
    if (metric == "period") {
        out = entity.periodDays;
        return Status::Ok;
    }
    return Status::BadArg;
}
