#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::buildRepresentative(const string& rep_id, const string& name,
                                 const string& region, i64 quota, Representative& out) {
    string code;
    if (!validIdent(rep_id) || !validName(name) || !normalizeRegion(region, code)) {
        return false;
    }
    if (quota < 0 || quota > kMaxInt) {
        return false;
    }
    out.rep_id = rep_id;
    out.name = name;
    out.region = code;
    out.quota = quota;
    return true;
}

bool engine::buildTerritory(const string& territory_id, const string& rep_id,
                            const string& region, i64 potential, i64 target,
                            i64 actual, Territory& out) {
    string code;
    if (!validIdent(territory_id) || !validIdent(rep_id) ||
        !normalizeRegion(region, code)) {
        return false;
    }
    if (potential < 0 || target < 1 || actual < 0) {
        return false;
    }
    if (potential > kMaxInt || target > kMaxInt || actual > kMaxInt) {
        return false;
    }
    out.territory_id = territory_id;
    out.rep_id = rep_id;
    out.region = code;
    out.potential = potential;
    out.target = target;
    out.actual = actual;
    out.status = "active";
    return true;
}

i64 engine::territoryScore(const Territory& territory) {
    return territory.actual * 10000 / territory.target;
}

string engine::canonicalTerritory(const Territory& territory) {
    ostringstream out;
    out << territory.territory_id << ' ' << territory.rep_id << ' '
        << territory.region << ' ' << territory.potential << ' '
        << territory.target << ' ' << territory.actual << ' '
        << territory.status << ' ' << territoryScore(territory);
    return out.str();
}
