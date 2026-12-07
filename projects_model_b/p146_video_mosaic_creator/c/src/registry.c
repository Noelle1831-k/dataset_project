#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
    reg->rows = 1;
    reg->cols = 1;
}

int64_t reg_capacity(const Registry *reg) {
    return dom_capacity(reg->rows, reg->cols);
}

int reg_clip_count(const Registry *reg) {
    return reg->clip_count;
}

int reg_cell_count(const Registry *reg) {
    return reg->cell_count;
}

const Clip *reg_find_clip(const Registry *reg, const char *clip_id) {
    int i;
    for (i = 0; i < reg->clip_count; i += 1) {
        if (strcmp(reg->clips[i].id, clip_id) == 0) {
            return &reg->clips[i];
        }
    }
    return NULL;
}

int reg_cell_of(const Registry *reg, const char *clip_id) {
    int i;
    for (i = 0; i < MAX_CELLS; i += 1) {
        if (reg->cells[i].used && strcmp(reg->cells[i].clip_id, clip_id) == 0) {
            return i;
        }
    }
    return -1;
}

StatusCode reg_add_clip(Registry *reg, Clip clip) {
    if (reg->clip_count >= MAX_CLIPS) {
        return ST_LIMIT;
    }
    if (reg_find_clip(reg, clip.id) != NULL) {
        return ST_DUP;
    }
    reg->clips[reg->clip_count] = clip;
    reg->clip_count += 1;
    return ST_OK;
}

StatusCode reg_drop_clip(Registry *reg, const char *clip_id) {
    int index = -1;
    int i;
    for (i = 0; i < reg->clip_count; i += 1) {
        if (strcmp(reg->clips[i].id, clip_id) == 0) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    reg->clips[index] = reg->clips[reg->clip_count - 1];
    reg->clip_count -= 1;
    for (i = 0; i < MAX_CELLS; i += 1) {
        if (reg->cells[i].used && strcmp(reg->cells[i].clip_id, clip_id) == 0) {
            reg->cells[i].used = false;
            reg->cell_count -= 1;
        }
    }
    return ST_OK;
}

StatusCode reg_place(Registry *reg, int index, const char *clip_id, int *previous) {
    int prior = reg_cell_of(reg, clip_id);
    if (prior >= 0 && prior != index) {
        reg->cells[prior].used = false;
        reg->cell_count -= 1;
    }
    if (!reg->cells[index].used) {
        reg->cell_count += 1;
    }
    reg->cells[index].used = true;
    snprintf(reg->cells[index].clip_id, sizeof(reg->cells[index].clip_id), "%s", clip_id);
    *previous = prior;
    return ST_OK;
}

int reg_resize(Registry *reg, int64_t rows, int64_t cols) {
    int64_t limit;
    int dropped = 0;
    int i;
    reg->rows = rows;
    reg->cols = cols;
    limit = reg_capacity(reg);
    for (i = 0; i < MAX_CELLS; i += 1) {
        if (reg->cells[i].used && (int64_t)i >= limit) {
            reg->cells[i].used = false;
            reg->cell_count -= 1;
            dropped += 1;
        }
    }
    return dropped;
}

void reg_snapshot(const Registry *reg, Snapshot *snap) {
    snap->state = *reg;
}

void reg_restore(Registry *reg, const Snapshot *snap) {
    *reg = snap->state;
}
