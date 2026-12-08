#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(Registry));
}

int reg_size(const Registry *reg) {
    return reg->count;
}

const Member *reg_at(const Registry *reg, int index) {
    if (index < 0 || index >= reg->count) {
        return NULL;
    }
    return &reg->items[index];
}

static int reg_lower_bound(const Registry *reg, const char *ident) {
    int low = 0;
    int high = reg->count;
    while (low < high) {
        int mid = (low + high) / 2;
        if (strcmp(reg->items[mid].ident, ident) < 0) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    return low;
}

const Member *reg_find(const Registry *reg, const char *ident) {
    int position = reg_lower_bound(reg, ident);
    if (position >= reg->count || strcmp(reg->items[position].ident, ident) != 0) {
        return NULL;
    }
    return &reg->items[position];
}

static void reg_insert_at(Registry *reg, int position, const Member *member) {
    if (position < reg->count) {
        memmove(&reg->items[position + 1], &reg->items[position],
                sizeof(Member) * (size_t)(reg->count - position));
    }
    reg->items[position] = *member;
    reg->count++;
}

StatusCode reg_add(Registry *reg, const Member *member) {
    if (reg->count >= MAX_MEMBERS) {
        return ST_TOO_MANY;
    }
    int position = reg_lower_bound(reg, member->ident);
    if (position < reg->count && strcmp(reg->items[position].ident, member->ident) == 0) {
        return ST_DUPLICATE;
    }
    reg_insert_at(reg, position, member);
    reg->registered++;
    return ST_OK;
}

void reg_replace(Registry *reg, const Member *member) {
    int position = reg_lower_bound(reg, member->ident);
    if (position < reg->count && strcmp(reg->items[position].ident, member->ident) == 0) {
        reg->items[position] = *member;
    }
}

bool reg_remove(Registry *reg, const char *ident, Member *out) {
    int position = reg_lower_bound(reg, ident);
    if (position >= reg->count || strcmp(reg->items[position].ident, ident) != 0) {
        return false;
    }
    *out = reg->items[position];
    if (position + 1 < reg->count) {
        memmove(&reg->items[position], &reg->items[position + 1],
                sizeof(Member) * (size_t)(reg->count - position - 1));
    }
    reg->count--;
    reg->removed++;
    return true;
}

void reg_restore(Registry *reg, const Member *member) {
    int position = reg_lower_bound(reg, member->ident);
    if (reg->count < MAX_MEMBERS) {
        reg_insert_at(reg, position, member);
    }
}

void reg_discard(Registry *reg, const char *ident) {
    Member dropped;
    if (reg_remove(reg, ident, &dropped)) {
        reg->removed--;
    }
}

void reg_column_sums(const Registry *reg, int64_t *atk, int64_t *def, int64_t *sup) {
    int64_t atk_total = 0;
    int64_t def_total = 0;
    int64_t sup_total = 0;
    for (int index = 0; index < reg->count; index++) {
        atk_total += reg->items[index].atk;
        def_total += reg->items[index].def;
        sup_total += reg->items[index].sup;
    }
    *atk = atk_total;
    *def = def_total;
    *sup = sup_total;
}
