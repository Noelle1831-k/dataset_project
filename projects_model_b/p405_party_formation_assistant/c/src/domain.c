#include "common.h"

bool dom_stat_in_range(int64_t value) {
    return value >= POWER_MIN && value <= POWER_MAX;
}

bool dom_tier_in_range(int64_t value) {
    return value >= TIER_MIN && value <= TIER_MAX;
}

bool dom_build_character(const char *cid, const char *role, int64_t power, int64_t synergy, int64_t tier, Character *out) {
    if (!lex_is_role(role)) {
        return false;
    }
    if (!dom_stat_in_range(power) || !dom_stat_in_range(synergy) || !dom_tier_in_range(tier)) {
        return false;
    }
    memset(out, 0, sizeof(*out));
    snprintf(out->cid, sizeof(out->cid), "%s", cid);
    snprintf(out->role, sizeof(out->role), "%s", role);
    out->power = power;
    out->synergy = synergy;
    out->tier = tier;
    out->active = true;
    return true;
}

bool dom_build_party(const char *pid, char members[][ID_BUF], int member_count, Party *out) {
    if (member_count < 1 || member_count > MAX_MEMBERS) {
        return false;
    }
    for (int i = 0; i < member_count; ++i) {
        for (int j = i + 1; j < member_count; ++j) {
            if (strcmp(members[i], members[j]) == 0) {
                return false;
            }
        }
    }
    memset(out, 0, sizeof(*out));
    snprintf(out->pid, sizeof(out->pid), "%s", pid);
    for (int i = 0; i < member_count; ++i) {
        snprintf(out->members[i], sizeof(out->members[i]), "%s", members[i]);
    }
    out->member_count = member_count;
    out->active = true;
    return true;
}
