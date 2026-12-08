#include "common.h"

void jrn_init(Journal *journal) {
    journal->frames = NULL;
    journal->count = 0;
    journal->capacity = 0;
    journal->next = 1;
}

void jrn_free(Journal *journal) {
    for (int64_t index = 0; index < journal->count; index++) {
        free(journal->frames[index].state.items);
    }
    free(journal->frames);
    journal->frames = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_capture(Journal *journal, RegistryState state) {
    if (journal->count >= journal->capacity) {
        int64_t capacity = journal->capacity == 0 ? 8 : journal->capacity * 2;
        JournalFrame *frames = realloc(journal->frames, (size_t)capacity * sizeof(JournalFrame));
        if (frames == NULL) {
            free(state.items);
            return;
        }
        journal->frames = frames;
        journal->capacity = capacity;
    }
    JournalFrame *frame = &journal->frames[journal->count];
    snprintf(frame->label, sizeof(frame->label), "S%" PRId64, journal->next);
    journal->next++;
    frame->state = state;
    journal->count++;
}

bool jrn_restore(const Journal *journal, const char *label, RegistryState *out) {
    for (int64_t index = 0; index < journal->count; index++) {
        if (strcmp(journal->frames[index].label, label) != 0) {
            continue;
        }
        const RegistryState *source = &journal->frames[index].state;
        out->count = source->count;
        out->items = NULL;
        if (source->count == 0) {
            return true;
        }
        out->items = malloc((size_t)source->count * sizeof(FileRecord));
        if (out->items == NULL) {
            out->count = 0;
            return false;
        }
        for (int64_t cursor = 0; cursor < source->count; cursor++) {
            out->items[cursor] = dom_clone(&source->items[cursor]);
        }
        return true;
    }
    return false;
}

int64_t jrn_size(const Journal *journal) {
    return journal->count;
}
