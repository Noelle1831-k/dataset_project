#include "common.h"

static int compare_ids(const void *left, const void *right) {
    const Track *const *a = (const Track *const *)left;
    const Track *const *b = (const Track *const *)right;
    return strcmp(a[0]->id, b[0]->id);
}

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

bool reg_create(Registry *reg, const Track *track) {
    if (reg->count >= MAX_TRACKS) return false;
    reg->tracks[reg->count] = *track;
    reg->count += 1;
    return true;
}

Track *reg_get(Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->tracks[index].id, id) == 0) return &reg->tracks[index];
    }
    return NULL;
}

bool reg_replace(Registry *reg, const Track *track) {
    Track *existing = reg_get(reg, track->id);
    if (existing == NULL) return false;
    *existing = *track;
    return true;
}

bool reg_exists(const Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->tracks[index].id, id) == 0) return true;
    }
    return false;
}

int reg_size(const Registry *reg) {
    return reg->count;
}

int reg_ordered(Registry *reg, Track **out, int cap) {
    int count = reg->count < cap ? reg->count : cap;
    for (int index = 0; index < count; ++index) out[index] = &reg->tracks[index];
    qsort(out, (size_t)count, sizeof(Track *), compare_ids);
    return count;
}

int64_t reg_note_total(const Registry *reg) {
    int64_t total = 0;
    for (int index = 0; index < reg->count; ++index) total += reg->tracks[index].note_count;
    return total;
}

int64_t reg_beat_total(const Registry *reg) {
    int64_t total = 0;
    for (int index = 0; index < reg->count; ++index) total += dom_beats(&reg->tracks[index]);
    return total;
}
