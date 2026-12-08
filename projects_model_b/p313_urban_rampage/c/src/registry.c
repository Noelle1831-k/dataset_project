#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

void reg_bind(Registry *reg, Campaign campaign) {
    reg->campaign = campaign;
    reg->has_campaign = true;
}

bool reg_ready(const Registry *reg) {
    return reg->has_campaign && reg->campaign.initialized;
}

bool reg_add(Registry *reg, const Vigilante *vig) {
    if (reg->count >= MAX_ENTITIES || reg_has(reg, vig->vid)) {
        return false;
    }
    reg->items[reg->count] = *vig;
    reg->count += 1;
    return true;
}

bool reg_has(const Registry *reg, const char *vid) {
    int i;
    for (i = 0; i < reg->count; i += 1) {
        if (strcmp(reg->items[i].vid, vid) == 0) {
            return true;
        }
    }
    return false;
}

Vigilante *reg_get(Registry *reg, const char *vid) {
    int i;
    for (i = 0; i < reg->count; i += 1) {
        if (strcmp(reg->items[i].vid, vid) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

const Vigilante *reg_get_const(const Registry *reg, const char *vid) {
    int i;
    for (i = 0; i < reg->count; i += 1) {
        if (strcmp(reg->items[i].vid, vid) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

int reg_all(const Registry *reg, Vigilante *out, int cap) {
    int i;
    int n = reg->count < cap ? reg->count : cap;
    for (i = 0; i < n; i += 1) {
        out[i] = reg->items[i];
    }
    return n;
}

int64_t reg_total_score(const Registry *reg) {
    int i;
    int64_t total = 0;
    for (i = 0; i < reg->count; i += 1) {
        total += reg->items[i].score;
    }
    return total;
}

int64_t reg_total_captures(const Registry *reg) {
    int i;
    int64_t total = 0;
    for (i = 0; i < reg->count; i += 1) {
        total += reg->items[i].captures;
    }
    return total;
}

int64_t reg_total_heat(const Registry *reg) {
    int i;
    int64_t total = 0;
    for (i = 0; i < reg->count; i += 1) {
        total += reg->items[i].heat;
    }
    return total;
}

void reg_snapshot(const Registry *reg, Registry *out) {
    *out = *reg;
}

void reg_restore(Registry *reg, const Registry *snap) {
    *reg = *snap;
}
