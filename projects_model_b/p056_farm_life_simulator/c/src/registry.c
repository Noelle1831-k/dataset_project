#include "common.h"

void reg_reset(Registry *reg, int64_t cash, int plots, int pens) {
    memset(reg, 0, sizeof(Registry));
    reg->tick = 0;
    reg->cash = cash;
    reg->plot_count = plots;
    reg->pen_count = pens;
    for (int slot = 0; slot < plots; slot += 1) {
        reg->plots[slot].id = slot + 1;
        reg->plots[slot].crop[0] = '\0';
        reg->plots[slot].progress = 0;
    }
    for (int slot = 0; slot < pens; slot += 1) {
        reg->pens[slot].id = slot + 1;
        reg->pens[slot].animal[0] = '\0';
        reg->pens[slot].feed = 0;
        reg->pens[slot].produced = 0;
        reg->pens[slot].starved = 0;
    }
    reg->item_count = 0;
}

StatusCode reg_plot(Registry *reg, int id, Plot **out) {
    *out = NULL;
    if (id < 1 || id > reg->plot_count) {
        return ST_NOT_FOUND;
    }
    *out = &reg->plots[id - 1];
    return ST_OK;
}

StatusCode reg_pen(Registry *reg, int id, Pen **out) {
    *out = NULL;
    if (id < 1 || id > reg->pen_count) {
        return ST_NOT_FOUND;
    }
    *out = &reg->pens[id - 1];
    return ST_OK;
}

void reg_add(Registry *reg, const char *item, int64_t qty) {
    for (int slot = 0; slot < reg->item_count; slot += 1) {
        if (strcmp(reg->items[slot].item, item) == 0) {
            reg->items[slot].qty += qty;
            return;
        }
    }
    if (reg->item_count >= MAX_ITEMS) {
        return;
    }
    snprintf(reg->items[reg->item_count].item, MAX_NAME, "%s", item);
    reg->items[reg->item_count].qty = qty;
    reg->item_count += 1;
}

bool reg_take(Registry *reg, const char *item, int64_t qty) {
    for (int slot = 0; slot < reg->item_count; slot += 1) {
        if (strcmp(reg->items[slot].item, item) == 0) {
            if (reg->items[slot].qty < qty) {
                return false;
            }
            reg->items[slot].qty -= qty;
            if (reg->items[slot].qty == 0) {
                for (int move = slot + 1; move < reg->item_count; move += 1) {
                    reg->items[move - 1] = reg->items[move];
                }
                reg->item_count -= 1;
            }
            return true;
        }
    }
    return false;
}

int64_t reg_stock(const Registry *reg, const char *item) {
    for (int slot = 0; slot < reg->item_count; slot += 1) {
        if (strcmp(reg->items[slot].item, item) == 0) {
            return reg->items[slot].qty;
        }
    }
    return 0;
}

int reg_planted(const Registry *reg) {
    int count = 0;
    for (int slot = 0; slot < reg->plot_count; slot += 1) {
        if (reg->plots[slot].crop[0] != '\0') {
            count += 1;
        }
    }
    return count;
}

int reg_stocked(const Registry *reg) {
    int count = 0;
    for (int slot = 0; slot < reg->pen_count; slot += 1) {
        if (reg->pens[slot].animal[0] != '\0') {
            count += 1;
        }
    }
    return count;
}

int64_t reg_produced_total(const Registry *reg) {
    int64_t total = 0;
    for (int slot = 0; slot < reg->pen_count; slot += 1) {
        total += reg->pens[slot].produced;
    }
    return total;
}

int64_t reg_starved_total(const Registry *reg) {
    int64_t total = 0;
    for (int slot = 0; slot < reg->pen_count; slot += 1) {
        total += reg->pens[slot].starved;
    }
    return total;
}

int64_t reg_inventory_value(const Registry *reg) {
    int64_t total = 0;
    for (int slot = 0; slot < reg->item_count; slot += 1) {
        total += reg->items[slot].qty * dom_price(reg->items[slot].item, reg->tick);
    }
    return total;
}

Snapshot reg_snapshot(const Registry *reg) {
    Snapshot snap;
    memset(&snap, 0, sizeof(Snapshot));
    snap.tick = reg->tick;
    snap.cash = reg->cash;
    snap.plot_count = reg->plot_count;
    snap.pen_count = reg->pen_count;
    snap.item_count = reg->item_count;
    for (int slot = 0; slot < reg->plot_count; slot += 1) {
        snap.plots[slot] = reg->plots[slot];
    }
    for (int slot = 0; slot < reg->pen_count; slot += 1) {
        snap.pens[slot] = reg->pens[slot];
    }
    for (int slot = 0; slot < reg->item_count; slot += 1) {
        snap.items[slot] = reg->items[slot];
    }
    return snap;
}

void reg_restore(Registry *reg, const Snapshot *snap) {
    memset(reg, 0, sizeof(Registry));
    reg->tick = snap->tick;
    reg->cash = snap->cash;
    reg->plot_count = snap->plot_count;
    reg->pen_count = snap->pen_count;
    reg->item_count = snap->item_count;
    for (int slot = 0; slot < snap->plot_count; slot += 1) {
        reg->plots[slot] = snap->plots[slot];
    }
    for (int slot = 0; slot < snap->pen_count; slot += 1) {
        reg->pens[slot] = snap->pens[slot];
    }
    for (int slot = 0; slot < snap->item_count; slot += 1) {
        reg->items[slot] = snap->items[slot];
    }
}
