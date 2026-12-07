#include "common.hpp"

using namespace std;
using namespace engine;

static OpsResult goodResult(const string& line) {
    OpsResult result;
    result.ok = true;
    result.code = Status::Ok;
    result.line = line;
    return result;
}

static OpsResult badResult(Status code) {
    OpsResult result;
    result.ok = false;
    result.code = code;
    return result;
}

OperationEngine::OperationEngine(Registry& registry, Journal& journal)
    : registry_(registry), journal_(journal) {}

bool OperationEngine::save(const string& kind, const string& territory_id,
                           const Territory* before) {
    return journal_.record(kind, territory_id, before);
}

OpsResult OperationEngine::registerRepresentative(const string& rep_id,
                                                   const string& name,
                                                   const string& region,
                                                   const string& quota_text) {
    i64 quota = 0;
    if (!parseUint(quota_text, quota)) {
        return badResult(Status::BadArg);
    }
    Representative rep;
    if (!buildRepresentative(rep_id, name, region, quota, rep)) {
        return badResult(Status::BadArg);
    }
    if (!registry_.addRepresentative(rep)) {
        return badResult(Status::Duplicate);
    }
    ostringstream out;
    out << "OK REGISTERED " << rep.rep_id << ' ' << rep.region << ' ' << rep.quota;
    return goodResult(out.str());
}

OpsResult OperationEngine::assign(const string& territory_id, const string& rep_id,
                                   const string& region, const string& potential_text,
                                   const string& target_text) {
    i64 potential = 0;
    i64 target = 0;
    if (!parseUint(potential_text, potential) || !parseUint(target_text, target) ||
        target < 1) {
        return badResult(Status::BadArg);
    }
    if (registry_.findRepresentative(rep_id) == nullptr) {
        return badResult(Status::NotFound);
    }
    const Territory* current = registry_.findTerritory(territory_id);
    i64 actual = current == nullptr ? 0 : current->actual;
    Territory territory;
    if (!buildTerritory(territory_id, rep_id, region, potential, target, actual,
                        territory)) {
        return badResult(Status::BadArg);
    }
    bool updating = current != nullptr;
    Territory before;
    if (updating) {
        before = *current;
    }
    if (!save(updating ? "update" : "create", territory_id,
              updating ? &before : nullptr)) {
        return badResult(Status::Capacity);
    }
    if (!registry_.putTerritory(territory)) {
        return badResult(Status::Capacity);
    }
    ostringstream out;
    out << "OK " << (updating ? "REASSIGNED" : "ASSIGNED") << ' '
        << territory_id << ' ' << territory.rep_id << ' ' << territory.region << ' '
        << potential << ' ' << target << ' ' << actual;
    return goodResult(out.str());
}

OpsResult OperationEngine::update(
    const string& territory_id,
    const vector<pair<string, string>>& changes) {
    const Territory* current = registry_.findTerritory(territory_id);
    if (current == nullptr) {
        return badResult(Status::NotFound);
    }
    Territory candidate = *current;
    for (const auto& change : changes) {
        const string& key = change.first;
        const string& value = change.second;
        if (key == "region") {
            string region;
            if (!normalizeRegion(value, region)) {
                return badResult(Status::BadArg);
            }
            candidate.region = region;
        } else if (key == "rep") {
            if (registry_.findRepresentative(value) == nullptr) {
                return badResult(Status::NotFound);
            }
            candidate.rep_id = value;
        } else if (key == "potential" || key == "target" || key == "actual") {
            i64 number = 0;
            if (!parseUint(value, number) || (key == "target" && number < 1)) {
                return badResult(Status::BadArg);
            }
            if (key == "potential") {
                candidate.potential = number;
            } else if (key == "target") {
                candidate.target = number;
            } else {
                candidate.actual = number;
            }
        } else if (key == "status") {
            string status;
            if (!parseEnum(value, {"active", "inactive"}, status)) {
                return badResult(Status::BadArg);
            }
            candidate.status = status;
        } else {
            return badResult(Status::BadArg);
        }
    }
    if (!save("update", territory_id, current)) {
        return badResult(Status::Capacity);
    }
    if (!registry_.putTerritory(candidate)) {
        return badResult(Status::Capacity);
    }
    ostringstream out;
    out << "OK UPDATED " << candidate.territory_id << ' ' << candidate.rep_id << ' '
        << candidate.region << ' ' << candidate.potential << ' ' << candidate.target
        << ' ' << candidate.actual << ' ' << candidate.status;
    return goodResult(out.str());
}

OpsResult OperationEngine::remove(const string& territory_id) {
    const Territory* current = registry_.findTerritory(territory_id);
    if (current == nullptr) {
        return badResult(Status::NotFound);
    }
    Territory before = *current;
    if (!save("delete", territory_id, &before)) {
        return badResult(Status::Capacity);
    }
    registry_.discardTerritory(territory_id);
    return goodResult("OK REMOVED " + territory_id);
}

OpsResult OperationEngine::rollback(i64 steps) {
    if (steps < 0 || static_cast<size_t>(steps) > journal_.available()) {
        return badResult(Status::Empty);
    }
    for (const JournalEntry& entry : journal_.takeSteps(static_cast<int>(steps))) {
        if (entry.kind == "create") {
            registry_.discardTerritory(entry.territory_id);
        } else if (entry.has_before) {
            registry_.putTerritory(entry.before);
        }
    }
    ostringstream out;
    out << "OK ROLLBACK " << steps << ' ' << journal_.available();
    return goodResult(out.str());
}
