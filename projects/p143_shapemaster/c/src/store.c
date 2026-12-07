#include "app.h"

const char *kind_name(ShapeKind kind) {
    if (kind == SHAPE_RECT) {
        return "rect";
    }
    if (kind == SHAPE_CIRCLE) {
        return "circle";
    }
    if (kind == SHAPE_TRI) {
        return "tri";
    }
    return "poly";
}

long long shape_area(const Shape *shape) {
    if (shape->kind == SHAPE_RECT) {
        return shape->w * shape->h;
    }
    if (shape->kind == SHAPE_TRI) {
        return (shape->w * shape->h) / 2;
    }
    if (shape->kind == SHAPE_POLY) {
        return (shape->w * shape->h * 3) / 4;
    }
    long long radius = (shape->w + 1) / 2;
    return 3 * radius * radius;
}

void state_init(State *st) {
    int idx = 0;
    st->table.items = NULL;
    st->table.count = 0;
    st->table.cap = 0;
    st->sequence = 0;
    st->depth = 0;
    while (idx < HISTORY_CAP) {
        st->frames[idx].items = NULL;
        st->frames[idx].count = 0;
        idx += 1;
    }
}

void state_free(State *st) {
    int idx = 0;
    table_clear(&st->table);
    while (idx < st->depth) {
        free(st->frames[idx].items);
        st->frames[idx].items = NULL;
        st->frames[idx].count = 0;
        idx += 1;
    }
    st->depth = 0;
}

int table_reserve(ShapeTable *table, int need) {
    if (need <= table->cap) {
        return 1;
    }
    int cap = table->cap > 0 ? table->cap : 8;
    while (cap < need) {
        cap *= 2;
    }
    Shape *items = (Shape *)realloc(table->items, sizeof(Shape) * (size_t)cap);
    if (items == NULL) {
        return 0;
    }
    table->items = items;
    table->cap = cap;
    return 1;
}

int table_add(ShapeTable *table, const Shape *shape) {
    if (!table_reserve(table, table->count + 1)) {
        return 0;
    }
    table->items[table->count] = *shape;
    table->count += 1;
    return 1;
}

int table_assign(ShapeTable *table, const Shape *source, int count) {
    if (count > 0) {
        if (!table_reserve(table, count)) {
            return 0;
        }
        memcpy(table->items, source, sizeof(Shape) * (size_t)count);
    }
    table->count = count;
    return 1;
}

void table_clear(ShapeTable *table) {
    free(table->items);
    table->items = NULL;
    table->count = 0;
    table->cap = 0;
}

Shape *table_find(ShapeTable *table, long long id) {
    int idx = 0;
    while (idx < table->count) {
        if (table->items[idx].id == id) {
            return &table->items[idx];
        }
        idx += 1;
    }
    return NULL;
}

int table_remove(ShapeTable *table, long long id) {
    int idx = 0;
    while (idx < table->count) {
        if (table->items[idx].id == id) {
            int shift = idx;
            while (shift + 1 < table->count) {
                table->items[shift] = table->items[shift + 1];
                shift += 1;
            }
            table->count -= 1;
            return 1;
        }
        idx += 1;
    }
    return 0;
}

void collect_shapes(State *st, long long group, Shape **out, int *count) {
    int idx = 0;
    int used = 0;
    while (idx < st->table.count) {
        Shape *shape = &st->table.items[idx];
        bool keep = (group == 0) || (shape->group == group);
        if (keep) {
            out[used] = shape;
            used += 1;
        }
        idx += 1;
    }
    *count = used;
}
