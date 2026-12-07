#include "common.h"

static int known_role(const char *role) {
    return strcmp(role, "TANK") == 0 || strcmp(role, "DPS") == 0 ||
           strcmp(role, "HEALER") == 0 || strcmp(role, "SUPPORT") == 0;
}

int64_t dom_clamp_score(int64_t value) {
    if (value < 0) {
        return 0;
    }
    if (value > 10000) {
        return 10000;
    }
    return value;
}

StatusCode dom_make_hero(const char *id, const char *role, int64_t power,
                         int64_t synergy, int64_t step, Hero *hero, char *error) {
    char canonical[10];
    size_t index = 0;
    size_t length = strlen(role);
    if (length >= sizeof(canonical)) {
        strcpy(error, "ERR BAD_ROLE");
        return ST_BAD_ROLE;
    }
    for (index = 0; index <= length; ++index) {
        canonical[index] = (char)toupper((unsigned char)role[index]);
    }
    if (!known_role(canonical)) {
        strcpy(error, "ERR BAD_ROLE");
        return ST_BAD_ROLE;
    }
    if (power < 0 || power > 10000 || synergy < 0 || synergy > 10000) {
        strcpy(error, "ERR BOUNDS");
        return ST_BOUNDS;
    }
    strcpy(hero->id, id);
    strcpy(hero->role, canonical);
    hero->power = power;
    hero->synergy = synergy;
    hero->registered_step = step;
    return ST_OK;
}

StatusCode dom_make_party(const char *id, char ids[][MAX_ID_LEN + 1], int count,
                          int64_t step, Party *party, char *error) {
    int left = 0;
    int right = 0;
    if (count < 3 || count > MAX_PARTY_MEMBERS) {
        strcpy(error, "ERR PARTY_SIZE");
        return ST_PARTY_SIZE;
    }
    for (left = 0; left < count; ++left) {
        for (right = left + 1; right < count; ++right) {
            if (strcmp(ids[left], ids[right]) == 0) {
                strcpy(error, "ERR MEMBER_DUP");
                return ST_MEMBER_DUP;
            }
        }
    }
    strcpy(party->id, id);
    for (left = 0; left < count; ++left) {
        strcpy(party->members[left], ids[left]);
    }
    party->member_count = count;
    party->formed_step = step;
    return ST_OK;
}
