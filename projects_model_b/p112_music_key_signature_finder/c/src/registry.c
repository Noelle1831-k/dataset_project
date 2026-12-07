#include "common.h"

static int reg_insert_position(const Registry *reg, const char *id)
{
    int pos = 0;
    while (pos < reg->count && strcmp(reg->tracks[pos].id, id) < 0) ++pos;
    return pos;
}

void reg_init(Registry *reg)
{
    memset(reg, 0, sizeof(*reg));
}

Track *reg_find(Registry *reg, const char *id)
{
    int index;
    for (index = 0; index < reg->count; ++index) {
        if (strcmp(reg->tracks[index].id, id) == 0) return &reg->tracks[index];
    }
    return NULL;
}

bool reg_contains(Registry *reg, const char *id)
{
    return reg_find(reg, id) != NULL;
}

StatusCode reg_add(Registry *reg, const Track *track)
{
    int pos;
    if (reg_contains(reg, track->id)) return ST_CONFLICT;
    if (reg->count >= MAX_ENTITIES) return ST_BAD_ARG;
    pos = reg_insert_position(reg, track->id);
    if (pos < reg->count) {
        memmove(&reg->tracks[pos + 1], &reg->tracks[pos],
                (size_t)(reg->count - pos) * sizeof(Track));
    }
    reg->tracks[pos] = *track;
    ++reg->count;
    reg->total_notes += track->note_count;
    return ST_OK;
}

void reg_replace(Registry *reg, const Track *track)
{
    Track *existing = reg_find(reg, track->id);
    int pos;
    if (existing != NULL) {
        reg->total_notes += track->note_count - existing->note_count;
        *existing = *track;
        return;
    }
    if (reg->count >= MAX_ENTITIES) return;
    pos = reg_insert_position(reg, track->id);
    if (pos < reg->count) {
        memmove(&reg->tracks[pos + 1], &reg->tracks[pos],
                (size_t)(reg->count - pos) * sizeof(Track));
    }
    reg->tracks[pos] = *track;
    ++reg->count;
    reg->total_notes += track->note_count;
}

bool reg_drop(Registry *reg, const char *id)
{
    int index;
    for (index = 0; index < reg->count; ++index) {
        if (strcmp(reg->tracks[index].id, id) == 0) {
            reg->total_notes -= reg->tracks[index].note_count;
            if (index + 1 < reg->count) {
                memmove(&reg->tracks[index], &reg->tracks[index + 1],
                        (size_t)(reg->count - index - 1) * sizeof(Track));
            }
            --reg->count;
            return true;
        }
    }
    return false;
}

bool reg_update_notes(Registry *reg, const char *id, const int *notes, int count)
{
    Track *track = reg_find(reg, id);
    if (track == NULL) return false;
    reg->total_notes += count - track->note_count;
    memcpy(track->notes, notes, (size_t)count * sizeof(int));
    track->note_count = count;
    track->analyzed = false;
    track->tonic = -1;
    track->mode[0] = '\0';
    track->confidence = 0;
    track->signature = 0;
    return true;
}

int64_t reg_bump_revision(Registry *reg)
{
    ++reg->revision;
    return reg->revision;
}

int reg_count(const Registry *reg)
{
    return reg->count;
}

int64_t reg_note_total(const Registry *reg)
{
    return reg->total_notes;
}

void reg_set_revision(Registry *reg, int64_t revision)
{
    reg->revision = revision;
}
