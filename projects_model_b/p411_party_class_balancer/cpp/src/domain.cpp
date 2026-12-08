#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine::dom {

const vector<string> &role_order() {
    static const vector<string> roles = {"TANK", "HEAL", "DPS", "SUPPORT"};
    return roles;
}

bool is_role(const string &value) {
    const auto &roles = role_order();
    return find(roles.begin(), roles.end(), value) != roles.end();
}

int role_index(const string &role) {
    const auto &roles = role_order();
    for (size_t i = 0; i < roles.size(); ++i) {
        if (roles[i] == role) {
            return static_cast<int>(i);
        }
    }
    return static_cast<int>(roles.size());
}

i64 score_of(const CharacterClass &entry) {
    return 2 * entry.power + entry.synergy;
}

CharacterClass build_entry(const string &id, const string &role,
                           i64 power, i64 synergy, i64 cost) {
    CharacterClass entry;
    entry.id = id;
    entry.role = role;
    entry.power = power;
    entry.synergy = synergy;
    entry.cost = cost;
    return entry;
}

bool invariants_hold(const CharacterClass &entry) {
    return is_role(entry.role)
        && entry.power >= 0 && entry.power <= MAX_POWER
        && entry.synergy >= 0 && entry.synergy <= MAX_SYNERGY
        && entry.cost >= MIN_COST && entry.cost <= MAX_COST;
}

} // namespace engine::dom
