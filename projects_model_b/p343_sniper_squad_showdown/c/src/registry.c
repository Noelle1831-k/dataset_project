#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

bool reg_insert(Registry *reg, const Operative *operative) {
    if (reg->count >= MAX_ROWS) {
        return false;
    }
    reg->rows[reg->count] = *operative;
    reg->count += 1;
    return true;
}

Operative *reg_find(Registry *reg, const char *oid) {
    int index = 0;
    for (; index < reg->count; ++index) {
        if (strcmp(reg->rows[index].oid, oid) == 0) {
            return &reg->rows[index];
        }
    }
    return NULL;
}

void reg_status_counts(const Registry *reg, int64_t *ready, int64_t *deployed,
                       int64_t *kia) {
    int index = 0;
    *ready = 0;
    *deployed = 0;
    *kia = 0;
    for (; index < reg->count; ++index) {
        if (reg->rows[index].status == OP_READY) {
            *ready += 1;
        } else if (reg->rows[index].status == OP_DEPLOYED) {
            *deployed += 1;
        } else {
            *kia += 1;
        }
    }
}

void reg_totals(const Registry *reg, int64_t *shots, int64_t *hits,
                int64_t *score) {
    int index = 0;
    *shots = 0;
    *hits = 0;
    *score = 0;
    for (; index < reg->count; ++index) {
        *shots += reg->rows[index].shots;
        *hits += reg->rows[index].hits;
        *score += reg->rows[index].score;
    }
}

int reg_best(const Registry *reg) {
    int best = -1;
    int index = 0;
    for (; index < reg->count; ++index) {
        if (best < 0) {
            best = index;
        } else if (reg->rows[index].score > reg->rows[best].score) {
            best = index;
        } else if (reg->rows[index].score == reg->rows[best].score &&
                   strcmp(reg->rows[index].oid, reg->rows[best].oid) < 0) {
            best = index;
        }
    }
    return best;
}
