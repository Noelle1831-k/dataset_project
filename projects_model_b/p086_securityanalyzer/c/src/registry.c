#include "common.h"

void reg_init(Registry *reg) {
    reg->assets = NULL;
    reg->count = 0;
    reg->cap = 0;
}

void reg_free(Registry *reg) {
    for (int i = 0; i < reg->count; i++) {
        dom_asset_free(&reg->assets[i]);
    }
    free(reg->assets);
    reg->assets = NULL;
    reg->count = 0;
    reg->cap = 0;
}

Asset *reg_find(Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->assets[i].id, id) == 0) {
            return &reg->assets[i];
        }
    }
    return NULL;
}

bool reg_add(Registry *reg, const Asset *asset) {
    if (reg->count >= MAX_ASSETS) {
        return false;
    }
    if (reg->count >= reg->cap) {
        int next = reg->cap > 0 ? reg->cap * 2 : 4;
        Asset *grown = realloc(reg->assets, sizeof(Asset) * (size_t)next);
        if (grown == NULL) {
            return false;
        }
        reg->assets = grown;
        reg->cap = next;
    }
    reg->assets[reg->count] = *asset;
    reg->count++;
    return true;
}

bool reg_remove(Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->assets[i].id, id) == 0) {
            dom_asset_free(&reg->assets[i]);
            for (int j = i; j < reg->count - 1; j++) {
                reg->assets[j] = reg->assets[j + 1];
            }
            reg->count--;
            return true;
        }
    }
    return false;
}

int reg_count_assets(const Registry *reg) {
    return reg->count;
}

int reg_count_findings(const Registry *reg) {
    int total = 0;
    for (int i = 0; i < reg->count; i++) {
        total += reg->assets[i].count;
    }
    return total;
}

int reg_count_open(const Registry *reg) {
    int total = 0;
    for (int i = 0; i < reg->count; i++) {
        total += dom_asset_open(&reg->assets[i]);
    }
    return total;
}

int reg_count_closed(const Registry *reg) {
    return reg_count_findings(reg) - reg_count_open(reg);
}

int64_t reg_total_risk(const Registry *reg) {
    int64_t total = 0;
    for (int i = 0; i < reg->count; i++) {
        total += dom_asset_risk(&reg->assets[i]);
    }
    return total;
}
