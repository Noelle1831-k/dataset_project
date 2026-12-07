#include "common.h"

static int reg_compare(const void *left, const void *right)
{
    const Track *a = *(const Track *const *)left;
    const Track *b = *(const Track *const *)right;
    return strcmp(a->id, b->id);
}

void reg_init(Registry *reg)
{
    memset(reg, 0, sizeof(Registry));
}

const Track *reg_get(const Registry *reg, const char *id)
{
    for (int i = 0; i < reg->used; i += 1) {
        if (strcmp(reg->tracks[i].id, id) == 0) {
            return &reg->tracks[i];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *reg, const Track *track)
{
    if (reg_get(reg, track->id) != NULL) {
        return ST_DUP;
    }
    if (reg->used >= TRACK_CAPACITY) {
        return ST_LIMIT;
    }
    reg->tracks[reg->used] = *track;
    reg->used += 1;
    reg->registered_total += 1;
    return ST_OK;
}

bool reg_put(Registry *reg, const Track *track)
{
    for (int i = 0; i < reg->used; i += 1) {
        if (strcmp(reg->tracks[i].id, track->id) == 0) {
            reg->tracks[i] = *track;
            return true;
        }
    }
    if (reg->used >= TRACK_CAPACITY) {
        return false;
    }
    reg->tracks[reg->used] = *track;
    reg->used += 1;
    return true;
}

bool reg_remove(Registry *reg, const char *id)
{
    for (int i = 0; i < reg->used; i += 1) {
        if (strcmp(reg->tracks[i].id, id) == 0) {
            for (int j = i; j + 1 < reg->used; j += 1) {
                reg->tracks[j] = reg->tracks[j + 1];
            }
            reg->used -= 1;
            reg->removed_total += 1;
            return true;
        }
    }
    return false;
}

int reg_live_count(const Registry *reg)
{
    return reg->used;
}

int reg_collect_sorted(const Registry *reg, const Track **out, int cap)
{
    int count = 0;
    for (int i = 0; i < reg->used && count < cap; i += 1) {
        out[count] = &reg->tracks[i];
        count += 1;
    }
    qsort(out, (size_t)count, sizeof(const Track *), reg_compare);
    return count;
}

int64_t reg_registered_total(const Registry *reg)
{
    return reg->registered_total;
}

int64_t reg_rollback_total(const Registry *reg)
{
    return reg->rollback_total;
}

void reg_note_rollback(Registry *reg)
{
    reg->rollback_total += 1;
}
