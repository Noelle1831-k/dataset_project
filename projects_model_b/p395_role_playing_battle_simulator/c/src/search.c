#include "common.h"

StatusCode srch_filter(const Unit *units, int count, char side, const char *role, Unit *out, int *out_count) {
    int kept = 0;
    for (int i = 0; i < count; ++i) {
        if (side != '\0' && units[i].side != side) continue;
        if (role[0] != '\0' && strcmp(units[i].role, role) != 0) continue;
        out[kept++] = units[i];
    }
    *out_count = kept;
    return ST_OK;
}

int64_t srch_value(const Unit *unit, const char *field) {
    if (strcmp(field, "hp") == 0) return unit->hp;
    if (strcmp(field, "atk") == 0) return unit->atk;
    if (strcmp(field, "def") == 0) return unit->defense;
    if (strcmp(field, "spd") == 0) return unit->spd;
    return unit->energy;
}

StatusCode srch_rank(const Unit *units, int count, const char *field, int top, Unit *out, int *out_count) {
    for (int i = 0; i < count; ++i) out[i] = units[i];
    for (int i = 0; i < count; ++i) {
        int best = i;
        for (int j = i + 1; j < count; ++j) {
            int64_t left = srch_value(&out[j], field);
            int64_t right = srch_value(&out[best], field);
            if (left > right || (left == right && strcmp(out[j].uid, out[best].uid) < 0)) best = j;
        }
        if (best != i) {
            Unit temp = out[i];
            out[i] = out[best];
            out[best] = temp;
        }
    }
    int keep = top < count ? top : count;
    *out_count = keep < 0 ? 0 : keep;
    return ST_OK;
}
