#include "../src/common.hpp"
using namespace std;
using namespace engine;

namespace engine {

bool dom_stat_in_range(i64 value) {
    return value >= kPowerMin && value <= kPowerMax;
}

bool dom_tier_in_range(i64 value) {
    return value >= kTierMin && value <= kTierMax;
}

bool dom_build_character(const string &cid, const string &role, i64 power, i64 synergy, i64 tier, Character &out) {
    if (!lex_is_role(role)) {
        return false;
    }
    if (!dom_stat_in_range(power) || !dom_stat_in_range(synergy) || !dom_tier_in_range(tier)) {
        return false;
    }
    Character ch;
    ch.cid = cid;
    ch.role = role;
    ch.power = power;
    ch.synergy = synergy;
    ch.tier = tier;
    ch.active = true;
    out = ch;
    return true;
}

bool dom_build_party(const string &pid, const vector<string> &members, Party &out) {
    if (members.size() < 1 || members.size() > static_cast<size_t>(kMaxMembers)) {
        return false;
    }
    for (size_t i = 0; i < members.size(); ++i) {
        for (size_t j = i + 1; j < members.size(); ++j) {
            if (members[i] == members[j]) {
                return false;
            }
        }
    }
    Party party;
    party.pid = pid;
    party.members = members;
    party.active = true;
    out = party;
    return true;
}
}  // namespace engine
