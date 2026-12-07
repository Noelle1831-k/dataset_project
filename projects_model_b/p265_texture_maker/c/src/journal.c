#include "common.h"

void jrn_init(JournalLog *journal) {
    memset(journal, 0, sizeof(*journal));
}

static JournalSlot *jrn_slot(JournalLog *journal, const char *ident) {
    for (int i = 0; i < journal->slot_count; i++) {
        if (strcmp(journal->slots[i].ident, ident) == 0) return &journal->slots[i];
    }
    if (journal->slot_count >= MAX_TEXTURES) return NULL;
    JournalSlot *slot = &journal->slots[journal->slot_count++];
    memset(slot, 0, sizeof(*slot));
    strcpy(slot->ident, ident);
    return slot;
}

static void jrn_event(JournalLog *journal, const char *ident, const char *action) {
    if (journal->event_count >= MAX_HISTORY * 2) return;
    JournalEvent *event = &journal->events[journal->event_count++];
    snprintf(event->ident, sizeof(event->ident), "%s:%s", ident, action);
}

void jrn_record(JournalLog *journal, const Texture *texture, const char *action) {
    JournalSlot *slot = jrn_slot(journal, texture->ident);
    if (slot == NULL) return;
    if (slot->depth >= MAX_HISTORY) {
        free(slot->stack[0].cells);
        memmove(&slot->stack[0], &slot->stack[1], sizeof(Snapshot) * (MAX_HISTORY - 1));
        slot->depth--;
    }
    int cells = texture->width * texture->height;
    int *copy = (int *)malloc((size_t)cells * sizeof(int));
    if (copy == NULL) return;
    memcpy(copy, texture->grid, (size_t)cells * sizeof(int));
    slot->stack[slot->depth].cells = copy;
    slot->depth++;
    jrn_event(journal, texture->ident, action);
}

int jrn_depth(const JournalLog *journal, const char *ident) {
    for (int i = 0; i < journal->slot_count; i++) {
        if (strcmp(journal->slots[i].ident, ident) == 0) return journal->slots[i].depth;
    }
    return 0;
}

StatusCode jrn_restore(JournalLog *journal, Texture *texture, int steps) {
    JournalSlot *slot = jrn_slot(journal, texture->ident);
    if (slot == NULL || slot->depth == 0) return ST_EMPTY;
    if (steps > slot->depth) return ST_RANGE;
    int index = slot->depth - steps;
    int cells = texture->width * texture->height;
    memcpy(texture->grid, slot->stack[index].cells, (size_t)cells * sizeof(int));
    for (int i = index; i < slot->depth; i++) free(slot->stack[i].cells);
    slot->depth = index;
    texture->revision++;
    jrn_event(journal, texture->ident, "ROLLBACK");
    return ST_OK;
}

int jrn_trace_size(const JournalLog *journal) {
    return journal->event_count;
}
