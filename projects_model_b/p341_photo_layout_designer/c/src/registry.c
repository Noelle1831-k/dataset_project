#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

void reg_free(Registry *reg) {
    for (int i = 0; i < reg->count; ++i) {
        free(reg->items[i]);
    }
    free(reg->items);
    memset(reg, 0, sizeof(*reg));
}

static int reg_reserve(Registry *reg) {
    if (reg->count < reg->cap) {
        return 1;
    }
    int next = reg->cap == 0 ? 4 : reg->cap * 2;
    Layout **items = (Layout **)realloc(reg->items, sizeof(Layout *) * (size_t)next);
    if (items == NULL) {
        return 0;
    }
    reg->items = items;
    reg->cap = next;
    return 1;
}

Layout *reg_get(Registry *reg, const char *ident) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i]->ident, ident) == 0) {
            return reg->items[i];
        }
    }
    return NULL;
}

Layout *reg_create(Registry *reg, const char *ident, int width, int height) {
    Layout *layout;
    if (reg_get(reg, ident) != NULL) {
        return NULL;
    }
    layout = (Layout *)malloc(sizeof(Layout));
    if (layout == NULL) {
        return NULL;
    }
    dom_layout_init(layout, ident, width, height);
    if (!reg_reserve(reg)) {
        free(layout);
        return NULL;
    }
    reg->items[reg->count++] = layout;
    reg->created += 1;
    return layout;
}

Frame *reg_find(Layout *layout, const char *photo) {
    for (int i = 0; i < layout->frames.count; ++i) {
        if (strcmp(layout->frames.items[i].photo, photo) == 0) {
            return &layout->frames.items[i];
        }
    }
    return NULL;
}

int reg_has(const Layout *layout, const char *photo) {
    for (int i = 0; i < layout->frames.count; ++i) {
        if (strcmp(layout->frames.items[i].photo, photo) == 0) {
            return 1;
        }
    }
    return 0;
}

void reg_put(Layout *layout, const Frame *frame) {
    for (int i = 0; i < layout->frames.count; ++i) {
        if (strcmp(layout->frames.items[i].photo, frame->photo) == 0) {
            layout->frames.items[i] = *frame;
            return;
        }
    }
    if (layout->frames.count < MAX_FRAMES) {
        layout->frames.items[layout->frames.count++] = *frame;
    }
}

int reg_drop(Layout *layout, const char *photo) {
    for (int i = 0; i < layout->frames.count; ++i) {
        if (strcmp(layout->frames.items[i].photo, photo) == 0) {
            for (int j = i; j + 1 < layout->frames.count; ++j) {
                layout->frames.items[j] = layout->frames.items[j + 1];
            }
            layout->frames.count -= 1;
            return 1;
        }
    }
    return 0;
}

int reg_count(const Layout *layout) {
    return layout->frames.count;
}

int reg_total(const Registry *reg) {
    int total = 0;
    for (int i = 0; i < reg->count; ++i) {
        total += reg->items[i]->frames.count;
    }
    return total;
}

void reg_touch(Registry *reg) {
    reg->mutations += 1;
}
