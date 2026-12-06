#include "app.h"

void journal_push(Journal *journal, const char *id, const char *op, const Image *image) {
    if (journal->count >= JOURNAL_LIMIT) {
        int i = 1;
        while (i < JOURNAL_LIMIT) {
            journal->entries[i - 1] = journal->entries[i];
            i += 1;
        }
        journal->count = JOURNAL_LIMIT - 1;
    }
    Entry *slot = &journal->entries[journal->count];
    strcpy(slot->id, id);
    strcpy(slot->op, op);
    slot->image.present = image->present;
    slot->image.rec = image->rec;
    journal->count += 1;
}

void undo_command(Store *store, Journal *journal) {
    if (journal->count <= 0) {
        printf("ERR EMPTY\n");
        return;
    }
    journal->count -= 1;
    Entry *slot = &journal->entries[journal->count];
    restore_image(store, slot->id, &slot->image);
    printf("OK UNDO %s\n", slot->op);
}

int journal_depth(const Journal *journal) {
    int total = 0;
    int i = 0;
    while (i < journal->count) {
        total += 1;
        i += 1;
    }
    return total;
}
