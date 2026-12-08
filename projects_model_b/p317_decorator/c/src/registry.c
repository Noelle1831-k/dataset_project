#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

StatusCode reg_add_motif(Registry *reg, const Motif *motif, Motif **out) {
    for (int index = 0; index < reg->motif_count; index++) {
        if (strcmp(reg->motifs[index].ident, motif->ident) == 0) {
            return ST_EXISTS;
        }
    }
    if (reg->motif_count >= MAX_MOTIFS) {
        return ST_LIMIT;
    }
    reg->motifs[reg->motif_count] = *motif;
    *out = &reg->motifs[reg->motif_count];
    reg->motif_count++;
    reg->defines++;
    return ST_OK;
}

StatusCode reg_get_motif(Registry *reg, const char *ident, Motif **out) {
    for (int index = 0; index < reg->motif_count; index++) {
        if (strcmp(reg->motifs[index].ident, ident) == 0) {
            *out = &reg->motifs[index];
            return ST_OK;
        }
    }
    return ST_NO_MOTIF;
}

StatusCode reg_add_panel(Registry *reg, const char *name, int width, int height,
                         Panel **out) {
    for (int index = 0; index < reg->panel_count; index++) {
        if (strcmp(reg->panels[index].name, name) == 0) {
            return ST_EXISTS;
        }
    }
    if (reg->panel_count >= MAX_PANELS) {
        return ST_LIMIT;
    }
    Panel *panel = &reg->panels[reg->panel_count];
    memset(panel, 0, sizeof(*panel));
    strcpy(panel->name, name);
    panel->width = width;
    panel->height = height;
    panel->next_slot = 1;
    panel->count = 0;
    panel->index = reg->panel_count;
    reg->panel_count++;
    reg->frames++;
    *out = panel;
    return ST_OK;
}

StatusCode reg_get_panel(Registry *reg, const char *name, Panel **out) {
    for (int index = 0; index < reg->panel_count; index++) {
        if (strcmp(reg->panels[index].name, name) == 0) {
            *out = &reg->panels[index];
            return ST_OK;
        }
    }
    return ST_NO_PANEL;
}

int reg_slot_index(const Panel *panel, int slot, StatusCode *status) {
    for (int index = 0; index < panel->count; index++) {
        if (panel->placements[index].slot == slot) {
            *status = ST_OK;
            return index;
        }
    }
    *status = ST_NO_SLOT;
    return -1;
}

int reg_library(const Registry *reg, Motif *out, int cap) {
    int count = reg->motif_count < cap ? reg->motif_count : cap;
    for (int index = 0; index < count; index++) {
        out[index] = reg->motifs[index];
    }
    return count;
}
