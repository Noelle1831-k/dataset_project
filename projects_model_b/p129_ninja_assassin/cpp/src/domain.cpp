#include "common.hpp"
using namespace std;
using namespace engine;

static const string ACTIVE = "ACTIVE";
static const string NEUTRALIZED = "NEUTRALIZED";
static const string EVADED = "EVADED";

void engine::validate_keys(const TokenMap& tokens, const vector<string>& required,
                           const vector<string>& allowed) {
    for (const auto& item : tokens) {
        if (find(allowed.begin(), allowed.end(), item.first) == allowed.end()) throw EngineError{"KEY"};
    }
    for (const string& key : required) {
        if (tokens.count(key) == 0) throw EngineError{"ARG"};
    }
}

void engine::check_invariants(const Target& target) {
    if (target.threat < 0 || target.threat > 1000) throw EngineError{"RANGE"};
    if (target.stealth < 0 || target.stealth > 1000) throw EngineError{"RANGE"};
    if (target.bounty < 1 || target.bounty > 999999) throw EngineError{"RANGE"};
    if (target.status != ACTIVE && target.status != NEUTRALIZED && target.status != EVADED)
        throw EngineError{"ARG"};
}

Target engine::make_target(const string& id, const string& zone, i64 threat,
                           i64 stealth, i64 bounty, const string& status) {
    Target target{id, zone, threat, stealth, bounty, to_upper(status)};
    check_invariants(target);
    return target;
}

Target engine::apply_patch(const Target& target, i64 threat_delta, i64 stealth_delta,
                           i64 bounty_delta, const string* status) {
    Target patched = target;
    patched.threat += threat_delta;
    patched.stealth += stealth_delta;
    patched.bounty += bounty_delta;
    if (status != nullptr) patched.status = *status;
    check_invariants(patched);
    return patched;
}

string engine::canonical(const Target& target) {
    ostringstream out;
    out << "TARGET id=" << target.id << " zone=" << target.zone << " threat=" << target.threat
        << " stealth=" << target.stealth << " bounty=" << target.bounty << " status=" << target.status;
    return out.str();
}
