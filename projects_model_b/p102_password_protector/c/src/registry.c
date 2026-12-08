#include "common.h"

void reg_init(Registry *reg) {
    reg->rows = NULL;
    reg->len = 0;
    reg->cap = 0;
}

void reg_free(Registry *reg) {
    free(reg->rows);
    reg->rows = NULL;
    reg->len = 0;
    reg->cap = 0;
}

Record *reg_get_any(Registry *reg, const char *ident) {
    size_t index;
    for (index = 0; index < reg->len; ++index) {
        if (strcmp(reg->rows[index].ident, ident) == 0) {
            return &reg->rows[index];
        }
    }
    return NULL;
}

Record *reg_get_active(Registry *reg, const char *ident) {
    Record *row = reg_get_any(reg, ident);
    if (row == NULL || !row->active) {
        err_set(ST_NOT_FOUND, "NOT_FOUND");
        return NULL;
    }
    return row;
}

bool reg_has_active(Registry *reg, const char *ident) {
    Record *row = reg_get_any(reg, ident);
    return row != NULL && row->active;
}

bool reg_put(Registry *reg, const Record *record) {
    Record *existing = reg_get_any(reg, record->ident);
    if (existing != NULL && existing->active == record->active) {
        *existing = *record;
        return true;
    }
    if (existing != NULL) {
        *existing = *record;
        return true;
    }
    if (reg->len == reg->cap) {
        size_t next = reg->cap == 0 ? 8 : reg->cap * 2;
        Record *grown = (Record *)realloc(reg->rows, next * sizeof(Record));
        if (grown == NULL) {
            err_set(ST_INTERNAL, "INTERNAL");
            return false;
        }
        reg->rows = grown;
        reg->cap = next;
    }
    reg->rows[reg->len] = *record;
    reg->len += 1;
    return true;
}

void reg_erase(Registry *reg, const char *ident) {
    size_t index;
    for (index = 0; index < reg->len; ++index) {
        if (strcmp(reg->rows[index].ident, ident) == 0) {
            reg->len -= 1;
            if (index != reg->len) {
                reg->rows[index] = reg->rows[reg->len];
            }
            return;
        }
    }
}

Record *reg_active_rows(Registry *reg, int64_t *count_out) {
    Record *rows;
    size_t index;
    int64_t count = 0;
    *count_out = 0;
    if (reg->len == 0) {
        return NULL;
    }
    rows = (Record *)malloc(reg->len * sizeof(Record));
    if (rows == NULL) {
        err_set(ST_INTERNAL, "INTERNAL");
        return NULL;
    }
    for (index = 0; index < reg->len; ++index) {
        if (reg->rows[index].active) {
            rows[count] = reg->rows[index];
            count += 1;
        }
    }
    *count_out = count;
    if (count == 0) {
        free(rows);
        return NULL;
    }
    return rows;
}

int64_t reg_active_count(Registry *reg) {
    int64_t count = 0;
    size_t index;
    for (index = 0; index < reg->len; ++index) {
        if (reg->rows[index].active) {
            count += 1;
        }
    }
    return count;
}

int64_t reg_service_count(Registry *reg) {
    int64_t count = 0;
    size_t index;
    size_t prior;
    for (index = 0; index < reg->len; ++index) {
        bool seen = false;
        if (!reg->rows[index].active) {
            continue;
        }
        for (prior = 0; prior < index; ++prior) {
            if (reg->rows[prior].active &&
                strcmp(reg->rows[prior].service, reg->rows[index].service) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            count += 1;
        }
    }
    return count;
}
