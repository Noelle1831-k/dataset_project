#include "common.h"

const char *const dom_roles[4] = {"TANK", "HEAL", "DPS", "SUPPORT"};
const int dom_role_count = 4;
const int64_t MAX_POWER_VALUE = 100;
const int64_t MAX_SYNERGY_VALUE = 100;
const int64_t MIN_COST_VALUE = 1;
const int64_t MAX_COST_VALUE = 999;
const int64_t MAX_BUDGET_VALUE = 4000;

bool dom_is_role(const char *value) {
    for (int i = 0; i < dom_role_count; i++) {
        if (strcmp(value, dom_roles[i]) == 0) {
            return true;
        }
    }
    return false;
}

int dom_role_index(const char *role) {
    for (int i = 0; i < dom_role_count; i++) {
        if (strcmp(role, dom_roles[i]) == 0) {
            return i;
        }
    }
    return dom_role_count;
}

int64_t dom_score(const CharacterClass *entry) {
    return 2 * entry->power + entry->synergy;
}

CharacterClass dom_build(const char *id, const char *role, int64_t power,
                         int64_t synergy, int64_t cost) {
    CharacterClass entry;
    memset(&entry, 0, sizeof(entry));
    snprintf(entry.id, sizeof(entry.id), "%s", id);
    snprintf(entry.role, sizeof(entry.role), "%s", role);
    entry.power = power;
    entry.synergy = synergy;
    entry.cost = cost;
    return entry;
}

bool dom_invariants(const CharacterClass *entry) {
    return dom_is_role(entry->role)
        && entry->power >= 0 && entry->power <= MAX_POWER_VALUE
        && entry->synergy >= 0 && entry->synergy <= MAX_SYNERGY_VALUE
        && entry->cost >= MIN_COST_VALUE && entry->cost <= MAX_COST_VALUE;
}
