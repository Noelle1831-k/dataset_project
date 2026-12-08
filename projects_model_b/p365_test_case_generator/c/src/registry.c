#include "common.h"

void reg_init(Registry *reg) {
    reg->rows = NULL;
    reg->count = 0;
    reg->cap = 0;
}

void reg_free(Registry *reg) {
    free(reg->rows);
    reg_init(reg);
}

static bool reserve(Registry *reg) {
    if (reg->count < reg->cap) return true;
    size_t next = reg->cap == 0 ? 8 : reg->cap * 2;
    Suite *rows = (Suite *)realloc(reg->rows, next * sizeof(Suite));
    if (rows == NULL) return false;
    reg->rows = rows;
    reg->cap = next;
    return true;
}

StatusCode reg_add(Registry *reg, const Suite *suite) {
    if (reg_has(reg, suite->sid) || !reserve(reg)) return ST_BAD_ARG;
    reg->rows[reg->count++] = dom_clone_row(suite);
    return ST_OK;
}

const Suite *reg_find(const Registry *reg, const char *sid) {
    for (size_t index = 0; index < reg->count; ++index) {
        if (strcmp(reg->rows[index].sid, sid) == 0) return &reg->rows[index];
    }
    return NULL;
}

bool reg_has(const Registry *reg, const char *sid) { return reg_find(reg, sid) != NULL; }

StatusCode reg_remove(Registry *reg, const char *sid) {
    for (size_t index = 0; index < reg->count; ++index) {
        if (strcmp(reg->rows[index].sid, sid) != 0) continue;
        for (size_t move = index + 1; move < reg->count; ++move) {
            reg->rows[move - 1] = reg->rows[move];
        }
        reg->count--;
        return ST_OK;
    }
    return ST_NOT_FOUND;
}

size_t reg_count(const Registry *reg) { return reg->count; }

int64_t reg_total_cases(const Registry *reg) {
    int64_t total = 0;
    for (size_t index = 0; index < reg->count; ++index) total += reg->rows[index].cases;
    return total;
}

Suite *reg_snapshot(const Registry *reg, size_t *count) {
    *count = reg->count;
    if (reg->count == 0) return NULL;
    Suite *copy = (Suite *)malloc(reg->count * sizeof(Suite));
    if (copy == NULL) return NULL;
    for (size_t index = 0; index < reg->count; ++index) copy[index] = reg->rows[index];
    return copy;
}

void reg_replace(Registry *reg, Suite *rows, size_t count, size_t cap) {
    free(reg->rows);
    reg->rows = rows;
    reg->count = count;
    reg->cap = cap;
}
