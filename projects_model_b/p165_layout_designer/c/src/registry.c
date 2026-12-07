#include "common.h"

static int cmp_eid(const void *left, const void *right) {
    const Element *a = (const Element *)left;
    const Element *b = (const Element *)right;
    return strcmp(a->eid, b->eid);
}

void list_free(ElementList *list) {
    free(list->items);
    list->items = NULL;
    list->count = 0;
}

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->len = 0;
    registry->cap = 0;
}

void reg_free(Registry *registry) {
    free(registry->items);
    reg_init(registry);
}

static bool reg_grow(Registry *registry, size_t needed) {
    Element *items;
    size_t capacity;
    if (needed <= registry->cap) {
        return true;
    }
    capacity = registry->cap == 0 ? 8 : registry->cap * 2;
    while (capacity < needed) {
        capacity *= 2;
    }
    items = (Element *)realloc(registry->items, capacity * sizeof(Element));
    if (items == NULL) {
        return false;
    }
    registry->items = items;
    registry->cap = capacity;
    return true;
}

StatusCode reg_add(Registry *registry, const Element *element) {
    size_t index;
    for (index = 0; index < registry->len; ++index) {
        if (strcmp(registry->items[index].eid, element->eid) == 0) {
            registry->items[index] = *element;
            return ST_OK;
        }
    }
    if (!reg_grow(registry, registry->len + 1)) {
        return ST_BAD_ARG;
    }
    registry->items[registry->len] = *element;
    registry->len += 1;
    return ST_OK;
}

Element *reg_get(Registry *registry, const char *eid) {
    size_t index;
    for (index = 0; index < registry->len; ++index) {
        if (strcmp(registry->items[index].eid, eid) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_contains(const Registry *registry, const char *eid) {
    size_t index;
    for (index = 0; index < registry->len; ++index) {
        if (strcmp(registry->items[index].eid, eid) == 0) {
            return true;
        }
    }
    return false;
}

bool reg_remove(Registry *registry, const char *eid) {
    size_t index;
    for (index = 0; index < registry->len; ++index) {
        if (strcmp(registry->items[index].eid, eid) == 0) {
            size_t move;
            for (move = index + 1; move < registry->len; ++move) {
                registry->items[move - 1] = registry->items[move];
            }
            registry->len -= 1;
            return true;
        }
    }
    return false;
}

size_t reg_count(const Registry *registry) {
    return registry->len;
}

StatusCode reg_all(const Registry *registry, ElementList *out) {
    out->count = registry->len;
    out->items = NULL;
    if (registry->len == 0) {
        return ST_OK;
    }
    out->items = (Element *)malloc(registry->len * sizeof(Element));
    if (out->items == NULL) {
        out->count = 0;
        return ST_BAD_ARG;
    }
    memcpy(out->items, registry->items, registry->len * sizeof(Element));
    qsort(out->items, out->count, sizeof(Element), cmp_eid);
    return ST_OK;
}

StatusCode reg_snapshot(const Registry *registry, ElementList *out) {
    return reg_all(registry, out);
}

void reg_restore(Registry *registry, const ElementList *state) {
    if (!reg_grow(registry, state->count)) {
        return;
    }
    if (state->count > 0) {
        memcpy(registry->items, state->items, state->count * sizeof(Element));
    }
    registry->len = state->count;
}

i64 reg_total_area(const Registry *registry) {
    i64 total = 0;
    size_t index;
    for (index = 0; index < registry->len; ++index) {
        total += dom_area(&registry->items[index]);
    }
    return total;
}

void reg_bounds(const Registry *registry, i64 *width, i64 *height) {
    i64 min_x = 1000;
    i64 min_y = 1000;
    i64 max_x = 0;
    i64 max_y = 0;
    size_t index;
    *width = 0;
    *height = 0;
    if (registry->len == 0) {
        return;
    }
    for (index = 0; index < registry->len; ++index) {
        const Element *item = &registry->items[index];
        if (item->x < min_x) min_x = item->x;
        if (item->y < min_y) min_y = item->y;
        if (dom_right(item) > max_x) max_x = dom_right(item);
        if (dom_bottom(item) > max_y) max_y = dom_bottom(item);
    }
    *width = max_x - min_x;
    *height = max_y - min_y;
}
