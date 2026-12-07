#include "common.hpp"

using namespace std;

namespace engine {

Observation buildObservation(const string &oid,
                             const map<string, string> &pairs) {
    Observation observation;
    observation.id = parseId(oid);
    if (pairs.empty()) {
        throw CliError("EMPTY");
    }
    if (static_cast<int>(pairs.size()) > MAX_VARS) {
        throw CliError("CAP");
    }
    for (map<string, string>::const_iterator it = pairs.begin(); it != pairs.end();
         ++it) {
        observation.values[parseVar(it->first)] =
            parseBounded(it->second, MIN_INT, MAX_INT, "RANGE");
    }
    return observation;
}

map<string, i64> validatePatch(const map<string, string> &pairs) {
    if (pairs.empty()) {
        throw CliError("EMPTY");
    }
    if (static_cast<int>(pairs.size()) > MAX_VARS) {
        throw CliError("CAP");
    }
    map<string, i64> patch;
    for (map<string, string>::const_iterator it = pairs.begin(); it != pairs.end();
         ++it) {
        patch[parseVar(it->first)] =
            parseBounded(it->second, MIN_INT, MAX_INT, "RANGE");
    }
    return patch;
}

i64 magnitude(i64 rBp) { return rBp >= 0 ? rBp : -rBp; }

string direction(i64 rBp) {
    if (rBp > 0) {
        return "POS";
    }
    if (rBp < 0) {
        return "NEG";
    }
    return "ZERO";
}

string classify(i64 rBp) {
    i64 mag = magnitude(rBp);
    if (mag >= STRONG_BP) {
        return "STRONG";
    }
    if (mag >= MODERATE_BP) {
        return "MODERATE";
    }
    if (mag >= WEAK_BP) {
        return "WEAK";
    }
    return "NONE";
}

string summarizeDirection(i64 rBp) { return direction(rBp); }

}  // namespace engine
