#include "common.h"

void reg_init(Registry *reg) {
    reg->count = 0;
    reg->revenue = 0;
    reg->units = 0;
}

StatusCode reg_add(Registry *reg, const Deal *deal) {
    int index = 0;
    for (index = 0; index < reg->count; index += 1) {
        if (strcmp(reg->deals[index].id, deal->id) == 0) {
            return ST_DUP_ID;
        }
    }
    if (reg->count >= MAX_DEALS) {
        return ST_LIMIT;
    }
    dom_clone(deal, &reg->deals[reg->count]);
    reg->count += 1;
    return ST_OK;
}

StatusCode reg_get(Registry *reg, const char *deal_id, Deal **out) {
    int index = 0;
    for (index = 0; index < reg->count; index += 1) {
        if (strcmp(reg->deals[index].id, deal_id) == 0) {
            *out = &reg->deals[index];
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

Deal *reg_find(Registry *reg, const char *deal_id) {
    int index = 0;
    for (index = 0; index < reg->count; index += 1) {
        if (strcmp(reg->deals[index].id, deal_id) == 0) {
            return &reg->deals[index];
        }
    }
    return NULL;
}

int reg_size(const Registry *reg) {
    return reg->count;
}

int reg_count_status(const Registry *reg, int status) {
    int index = 0;
    int total = 0;
    for (index = 0; index < reg->count; index += 1) {
        if (reg->deals[index].status == status) {
            total += 1;
        }
    }
    return total;
}

void reg_snapshot(const Registry *reg, Registry *out) {
    memcpy(out, reg, sizeof(Registry));
}

void reg_restore(Registry *reg, const Registry *state) {
    memcpy(reg, state, sizeof(Registry));
}

void reg_credit(Registry *reg, const Deal *deal) {
    reg->revenue += deal->amount;
    reg->units += (int64_t)deal->units;
}

void reg_debit(Registry *reg, const Deal *deal) {
    reg->revenue -= deal->amount;
    reg->units -= (int64_t)deal->units;
}

int64_t reg_revenue(const Registry *reg) {
    return reg->revenue;
}

int64_t reg_units(const Registry *reg) {
    return reg->units;
}
