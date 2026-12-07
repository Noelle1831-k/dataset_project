#include "common.h"

static const char EMPTY_IDENT[] = "";

void reg_bind(RegIndex *reg, DomMatch *match) {
    reg->slots[0] = &match->teams[0];
    reg->slots[1] = &match->teams[1];
    reg->count = DOM_MAX_TEAMS;
}

void reg_reset(RegIndex *reg) {
    reg->slots[0] = NULL;
    reg->slots[1] = NULL;
    reg->count = 0;
}

DomTeam *reg_lookup(RegIndex *reg, const char *ident) {
    int i;
    if (ident == NULL) {
        return NULL;
    }
    for (i = 0; i < reg->count; i++) {
        if (strcmp(reg->slots[i]->ident, ident) == 0) {
            return reg->slots[i];
        }
    }
    return NULL;
}

bool reg_has(const RegIndex *reg, const char *ident) {
    int i;
    if (ident == NULL) {
        return false;
    }
    for (i = 0; i < reg->count; i++) {
        if (strcmp(reg->slots[i]->ident, ident) == 0) {
            return true;
        }
    }
    return false;
}

const char *reg_top(const RegIndex *reg) {
    const DomTeam *best;
    int i;
    if (reg->count == 0) {
        return EMPTY_IDENT;
    }
    best = reg->slots[0];
    for (i = 1; i < reg->count; i++) {
        const DomTeam *team = reg->slots[i];
        if (team->discipline > best->discipline) {
            best = team;
        } else if (team->discipline == best->discipline &&
                   strcmp(team->ident, best->ident) < 0) {
            best = team;
        }
    }
    return best->ident;
}

int reg_discipline_values(const RegIndex *reg, int64_t *vals, int cap) {
    int n = 0;
    int i;
    for (i = 0; i < reg->count; i++) {
        int64_t value = reg->slots[i]->discipline;
        int pos;
        if (n >= cap) {
            break;
        }
        pos = n;
        while (pos > 0 && vals[pos - 1] > value) {
            vals[pos] = vals[pos - 1];
            pos--;
        }
        vals[pos] = value;
        n++;
    }
    return n;
}

int64_t reg_saturated(const RegIndex *reg) {
    int64_t count = 0;
    int i;
    for (i = 0; i < reg->count; i++) {
        if (reg->slots[i]->discipline >= 10000) {
            count++;
        }
    }
    return count;
}
