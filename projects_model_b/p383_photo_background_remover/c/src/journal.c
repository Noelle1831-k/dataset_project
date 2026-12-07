/* Bounded snapshot journal with deterministic replay semantics. */

#include "common.h"

void jrn_init(Journal *journal)
{
    memset(journal, 0, sizeof(*journal));
}

void jrn_free(Journal *journal)
{
    for (int i = 0; i < journal->count; ++i) {
        free(journal->states[i].colors);
        free(journal->states[i].masks);
        journal->states[i].colors = NULL;
        journal->states[i].masks = NULL;
    }
    journal->count = 0;
}

void jrn_push(Journal *journal, const Photo *photo)
{
    size_t pixels = (size_t)photo->w * (size_t)photo->h;
    if (journal->count == JOURNAL_CAP) {
        free(journal->states[0].colors);
        free(journal->states[0].masks);
        memmove(&journal->states[0], &journal->states[1],
                sizeof(Snapshot) * (size_t)(JOURNAL_CAP - 1));
        journal->count -= 1;
    }
    Snapshot *slot = &journal->states[journal->count];
    slot->colors = (int64_t *)malloc(pixels * sizeof(int64_t));
    slot->masks = (int *)malloc(pixels * sizeof(int));
    if (slot->colors == NULL || slot->masks == NULL) {
        free(slot->colors);
        free(slot->masks);
        slot->colors = NULL;
        slot->masks = NULL;
        return;
    }
    memcpy(slot->colors, photo->colors, pixels * sizeof(int64_t));
    memcpy(slot->masks, photo->masks, pixels * sizeof(int));
    slot->version = photo->version;
    journal->count += 1;
}

int jrn_depth(const Journal *journal)
{
    return journal->count;
}

bool jrn_rollback(Journal *journal, Photo *photo, int steps)
{
    if (steps < 1 || steps >= journal->count) {
        return false;
    }
    int target_index = journal->count - steps - 1;
    Snapshot *target = &journal->states[target_index];
    size_t pixels = (size_t)photo->w * (size_t)photo->h;
    memcpy(photo->colors, target->colors, pixels * sizeof(int64_t));
    memcpy(photo->masks, target->masks, pixels * sizeof(int));
    photo->version = target->version;
    for (int i = journal->count - steps; i < journal->count; ++i) {
        free(journal->states[i].colors);
        free(journal->states[i].masks);
        journal->states[i].colors = NULL;
        journal->states[i].masks = NULL;
    }
    journal->count -= steps;
    return true;
}
