#include "common.h"

StatusCode reg_add(Registry *reg, const Team *team) {
    if (reg_contains(reg, team->team)) {
        return ST_DOMAIN;
    }
    if (reg->count >= MAX_TEAMS) {
        return ST_LIMIT;
    }
    reg->rows[reg->count] = *team;
    reg->count += 1;
    return ST_OK;
}

Team *reg_get(Registry *reg, const char *team_id) {
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->rows[index].team, team_id) == 0) {
            return &reg->rows[index];
        }
    }
    return NULL;
}

const Team *reg_get_const(const Registry *reg, const char *team_id) {
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->rows[index].team, team_id) == 0) {
            return &reg->rows[index];
        }
    }
    return NULL;
}

bool reg_contains(const Registry *reg, const char *team_id) {
    return reg_get_const(reg, team_id) != NULL;
}

int reg_collect(const Registry *reg, const Team **rows, int cap) {
    int count = reg->count;
    if (count > cap) {
        count = cap;
    }
    for (int index = 0; index < count; ++index) {
        rows[index] = &reg->rows[index];
    }
    return count;
}

int64_t reg_updates_total(const Registry *reg) {
    int64_t total = 0;
    for (int index = 0; index < reg->count; ++index) {
        total += reg->rows[index].updates;
    }
    return total;
}

bool reg_restore(Registry *reg, const Snapshot *snapshot) {
    Team *team = reg_get(reg, snapshot->team);
    if (team == NULL) {
        return false;
    }
    team->score = snapshot->score;
    team->ticks = snapshot->ticks;
    team->updates = snapshot->updates;
    return true;
}
