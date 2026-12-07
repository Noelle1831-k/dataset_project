#include "common.h"

void reg_reset(Registry *reg, int64_t gold, int64_t food, int64_t army) {
    memset(reg, 0, sizeof(*reg));
    reg->active = 1;
    reg->gold = gold;
    reg->food = food;
    reg->army = army;
}

Building *reg_lookup(Registry *reg, const char *build_id) {
    int index = 0;
    for (index = 0; index < reg->nbuild; index++) {
        if (strcmp(reg->buildings[index].id, build_id) == 0) return &reg->buildings[index];
    }
    return NULL;
}

Building *reg_add(Registry *reg, const char *build_id, const char *kind) {
    Building *item = NULL;
    if (reg->nbuild >= EMP_MAX_BUILDINGS) return NULL;
    item = &reg->buildings[reg->nbuild];
    memset(item, 0, sizeof(*item));
    snprintf(item->id, sizeof(item->id), "%s", build_id);
    snprintf(item->type, sizeof(item->type), "%s", kind);
    item->level = 1;
    item->built_turn = reg->turn;
    reg->nbuild++;
    return item;
}

int reg_count(const Registry *reg) {
    return reg->nbuild;
}

int reg_type_count(const Registry *reg, const char *kind) {
    int total = 0;
    int index = 0;
    for (index = 0; index < reg->nbuild; index++) {
        if (strcmp(reg->buildings[index].type, kind) == 0) total++;
    }
    return total;
}

int reg_barracks_count(const Registry *reg) {
    return reg_type_count(reg, "barracks");
}

int reg_total_levels(const Registry *reg) {
    int total = 0;
    int index = 0;
    for (index = 0; index < reg->nbuild; index++) total += reg->buildings[index].level;
    return total;
}

void reg_snapshot(const Registry *reg, Snapshot *out) {
    memset(out, 0, sizeof(*out));
    out->turn = reg->turn;
    out->gold = reg->gold;
    out->food = reg->food;
    out->army = reg->army;
    out->nbuild = reg->nbuild;
    if (reg->nbuild > 0) memcpy(out->buildings, reg->buildings, sizeof(Building) * (size_t)reg->nbuild);
    out->raids = reg->raids;
    out->wins = reg->wins;
    out->losses = reg->losses;
    out->alerts = reg->alerts;
}

void reg_load(Registry *reg, const Snapshot *snap) {
    reg->active = 1;
    reg->turn = snap->turn;
    reg->gold = snap->gold;
    reg->food = snap->food;
    reg->army = snap->army;
    reg->nbuild = snap->nbuild;
    if (snap->nbuild > 0) memcpy(reg->buildings, snap->buildings, sizeof(Building) * (size_t)snap->nbuild);
    reg->raids = snap->raids;
    reg->wins = snap->wins;
    reg->losses = snap->losses;
    reg->alerts = snap->alerts;
}
