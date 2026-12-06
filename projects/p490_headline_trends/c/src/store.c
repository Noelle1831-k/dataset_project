#include "app.h"

static int grow_items(Globals *g) {
    int next = g->capacity == 0 ? 8 : g->capacity * 2;
    Item *block = (Item *) realloc(g->items, (size_t) next * sizeof(Item));
    if (block == NULL) {
        return 0;
    }
    g->items = block;
    g->capacity = next;
    return 1;
}

void store_init(Globals *g) {
    g->items = NULL;
    g->count = 0;
    g->capacity = 0;
    g->clock = 0;
}

void store_free(Globals *g) {
    free(g->items);
    g->items = NULL;
    g->count = 0;
    g->capacity = 0;
}

Item *find_item(Globals *g, const char *ident) {
    for (int i = 0; i < g->count; i += 1) {
        if (strcmp(g->items[i].ident, ident) == 0) {
            return &g->items[i];
        }
    }
    return NULL;
}

int insert_item(Globals *g, const Item *item) {
    Item *existing = find_item(g, item->ident);
    if (existing != NULL) {
        *existing = *item;
        return 1;
    }
    if (g->count >= g->capacity) {
        if (!grow_items(g)) {
            return 0;
        }
    }
    g->items[g->count] = *item;
    g->count += 1;
    return 1;
}

int remove_item(Globals *g, const char *ident) {
    int index = -1;
    for (int i = 0; i < g->count; i += 1) {
        if (strcmp(g->items[i].ident, ident) == 0) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        return 0;
    }
    for (int i = index; i + 1 < g->count; i += 1) {
        g->items[i] = g->items[i + 1];
    }
    g->count -= 1;
    return 1;
}

long long tick(Globals *g) {
    g->clock += 1;
    return g->clock;
}
