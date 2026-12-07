#include "common.h"

StatusCode reg_add(Registry *reg, const Hero *hero, char *error) {
    if (reg->hero_count >= MAX_HEROES) {
        strcpy(error, "ERR BOUNDS");
        return ST_BOUNDS;
    }
    if (reg_find(reg, hero->id) != NULL) {
        strcpy(error, "ERR DUPLICATE");
        return ST_DUPLICATE;
    }
    reg->heroes[reg->hero_count] = *hero;
    ++reg->hero_count;
    return ST_OK;
}

Hero *reg_find(Registry *reg, const char *id) {
    int index = 0;
    for (index = 0; index < reg->hero_count; ++index) {
        if (strcmp(reg->heroes[index].id, id) == 0) {
            return &reg->heroes[index];
        }
    }
    return NULL;
}

const Hero *reg_find_const(const Registry *reg, const char *id) {
    int index = 0;
    for (index = 0; index < reg->hero_count; ++index) {
        if (strcmp(reg->heroes[index].id, id) == 0) {
            return &reg->heroes[index];
        }
    }
    return NULL;
}

int reg_size(const Registry *reg) {
    return reg->hero_count;
}

StatusCode reg_update(Registry *reg, const char *id, bool set_power,
                      int64_t power, bool set_synergy, int64_t synergy,
                      Hero *updated, char *error) {
    Hero *hero = reg_find(reg, id);
    if (hero == NULL) {
        strcpy(error, "ERR NOT_FOUND");
        return ST_NOT_FOUND;
    }
    if (set_power) {
        hero->power = power;
    }
    if (set_synergy) {
        hero->synergy = synergy;
    }
    *updated = *hero;
    return ST_OK;
}

StatusCode reg_remove(Registry *reg, const char *id, Hero *removed, char *error) {
    int index = 0;
    int move = 0;
    for (index = 0; index < reg->hero_count; ++index) {
        if (strcmp(reg->heroes[index].id, id) == 0) {
            *removed = reg->heroes[index];
            for (move = index; move + 1 < reg->hero_count; ++move) {
                reg->heroes[move] = reg->heroes[move + 1];
            }
            --reg->hero_count;
            return ST_OK;
        }
    }
    strcpy(error, "ERR NOT_FOUND");
    return ST_NOT_FOUND;
}

Party *reg_party_find(PartyMap *parties, const char *id) {
    int index = 0;
    for (index = 0; index < parties->party_count; ++index) {
        if (strcmp(parties->parties[index].id, id) == 0) {
            return &parties->parties[index];
        }
    }
    return NULL;
}

StatusCode reg_party_add(PartyMap *parties, const Party *party, char *error) {
    if (parties->party_count >= MAX_PARTIES) {
        strcpy(error, "ERR BOUNDS");
        return ST_BOUNDS;
    }
    parties->parties[parties->party_count] = *party;
    ++parties->party_count;
    return ST_OK;
}

void reg_party_drop(PartyMap *parties, int index) {
    int move = 0;
    if (index < 0 || index >= parties->party_count) {
        return;
    }
    for (move = index; move + 1 < parties->party_count; ++move) {
        parties->parties[move] = parties->parties[move + 1];
    }
    --parties->party_count;
}
