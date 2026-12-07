#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

static int find_index(const Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->frames[index].id, id) == 0) {
            return index;
        }
    }
    return -1;
}

Frame *reg_get(Registry *reg, const char *id) {
    const int index = find_index(reg, id);
    return index < 0 ? NULL : &reg->frames[index];
}

bool reg_add(Registry *reg, const Frame *frame, CliError *err) {
    if (reg->count >= REG_CAP) {
        cli_set_error(err, ST_EMPTY, "EMPTY");
        return false;
    }
    if (find_index(reg, frame->id) >= 0) {
        cli_set_error(err, ST_BAD_ARG, "CONFLICT");
        return false;
    }
    reg->frames[reg->count] = *frame;
    reg->count++;
    reg->additions++;
    return true;
}

bool reg_replace(Registry *reg, const Frame *frame, CliError *err) {
    const int index = find_index(reg, frame->id);
    if (index < 0) {
        cli_set_error(err, ST_NOT_FOUND, "NOT_FOUND");
        return false;
    }
    reg->frames[index] = *frame;
    return true;
}

bool reg_remove(Registry *reg, const char *id, CliError *err) {
    const int index = find_index(reg, id);
    if (index < 0) {
        cli_set_error(err, ST_NOT_FOUND, "NOT_FOUND");
        return false;
    }
    for (int pos = index; pos + 1 < reg->count; pos++) {
        reg->frames[pos] = reg->frames[pos + 1];
    }
    reg->count--;
    reg->removals++;
    return true;
}

static int compare_id(const void *left, const void *right) {
    const Frame *a = (const Frame *)left;
    const Frame *b = (const Frame *)right;
    return strcmp(a->id, b->id);
}

int reg_view(Registry *reg, Frame *out) {
    memcpy(out, reg->frames, (size_t)reg->count * sizeof(Frame));
    qsort(out, (size_t)reg->count, sizeof(Frame), compare_id);
    return reg->count;
}

void reg_copy_frames(Registry *reg, Frame *out) {
    memcpy(out, reg->frames, (size_t)reg->count * sizeof(Frame));
}

bool reg_restore(Registry *reg, const Frame *items, int count) {
    if (count < 0 || count > REG_CAP) {
        return false;
    }
    memcpy(reg->frames, items, (size_t)count * sizeof(Frame));
    reg->count = count;
    return true;
}
