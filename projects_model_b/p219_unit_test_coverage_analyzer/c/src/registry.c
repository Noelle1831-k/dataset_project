#include "common.h"

void reg_vec_init(UnitVec *vec) {
    vec->items = NULL;
    vec->len = 0;
    vec->cap = 0;
}

void reg_vec_free(UnitVec *vec) {
    free(vec->items);
    vec->items = NULL;
    vec->len = 0;
    vec->cap = 0;
}

bool reg_vec_push(UnitVec *vec, const CoverageUnit *unit, ErrorCode *err) {
    if (vec->len == vec->cap) {
        size_t next = vec->cap == 0 ? 8 : vec->cap * 2;
        CoverageUnit *grown = (CoverageUnit *)realloc(vec->items, next * sizeof(CoverageUnit));
        if (grown == NULL) {
            return err_fail(err, "INTERNAL");
        }
        vec->items = grown;
        vec->cap = next;
    }
    vec->items[vec->len] = *unit;
    vec->len += 1;
    return true;
}

bool reg_vec_copy(UnitVec *dest, const UnitVec *source, ErrorCode *err) {
    reg_vec_init(dest);
    if (source->len == 0) {
        return true;
    }
    dest->items = (CoverageUnit *)malloc(source->len * sizeof(CoverageUnit));
    if (dest->items == NULL) {
        return err_fail(err, "INTERNAL");
    }
    memcpy(dest->items, source->items, source->len * sizeof(CoverageUnit));
    dest->len = source->len;
    dest->cap = source->len;
    return true;
}

void reg_init(Registry *registry) {
    reg_vec_init(&registry->units);
}

void reg_free(Registry *registry) {
    reg_vec_free(&registry->units);
}

const CoverageUnit *reg_find(const Registry *registry, const char *id) {
    size_t index;
    for (index = 0; index < registry->units.len; ++index) {
        if (strcmp(registry->units.items[index].id, id) == 0) {
            return &registry->units.items[index];
        }
    }
    return NULL;
}

bool reg_contains(const Registry *registry, const char *id) {
    return reg_find(registry, id) != NULL;
}

bool reg_add(Registry *registry, const CoverageUnit *unit, ErrorCode *err) {
    if (reg_contains(registry, unit->id)) {
        return err_fail(err, "DUP_ID");
    }
    return reg_vec_push(&registry->units, unit, err);
}

bool reg_replace(Registry *registry, const CoverageUnit *unit, ErrorCode *err) {
    size_t index;
    for (index = 0; index < registry->units.len; ++index) {
        if (strcmp(registry->units.items[index].id, unit->id) == 0) {
            registry->units.items[index] = *unit;
            return true;
        }
    }
    return err_fail(err, "NOT_FOUND");
}

bool reg_remove(Registry *registry, const char *id, ErrorCode *err) {
    size_t index;
    for (index = 0; index < registry->units.len; ++index) {
        if (strcmp(registry->units.items[index].id, id) == 0) {
            if (index + 1 < registry->units.len) {
                memmove(&registry->units.items[index], &registry->units.items[index + 1],
                        (registry->units.len - index - 1) * sizeof(CoverageUnit));
            }
            registry->units.len -= 1;
            return true;
        }
    }
    return err_fail(err, "NOT_FOUND");
}

static int compare_unit_id(const void *left_ptr, const void *right_ptr) {
    const CoverageUnit *left = (const CoverageUnit *)left_ptr;
    const CoverageUnit *right = (const CoverageUnit *)right_ptr;
    return strcmp(left->id, right->id);
}

bool reg_list(const Registry *registry, UnitVec *out, ErrorCode *err) {
    if (!reg_vec_copy(out, &registry->units, err)) {
        return false;
    }
    if (out->len > 1) {
        qsort(out->items, out->len, sizeof(CoverageUnit), compare_unit_id);
    }
    return true;
}

bool reg_load(Registry *registry, const CoverageUnit *items, size_t count, ErrorCode *err) {
    CoverageUnit *copy = NULL;
    if (count > 0) {
        copy = (CoverageUnit *)malloc(count * sizeof(CoverageUnit));
        if (copy == NULL) {
            return err_fail(err, "INTERNAL");
        }
        memcpy(copy, items, count * sizeof(CoverageUnit));
    }
    reg_vec_free(&registry->units);
    registry->units.items = copy;
    registry->units.len = count;
    registry->units.cap = count;
    return true;
}

size_t reg_size(const Registry *registry) {
    return registry->units.len;
}
