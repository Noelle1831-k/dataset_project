#include "app.h"

void undo_push(UndoStack *hist, const char *kind, const char *ident) {
    if (hist->count >= MAX_UNDO) {
        return;
    }
    UndoEntry *entry = &hist->entries[hist->count];
    strncpy(entry->kind, kind, 7);
    entry->kind[7] = '\0';
    strncpy(entry->ident, ident, ID_MAX - 1);
    entry->ident[ID_MAX - 1] = '\0';
    hist->count += 1;
}

void undo_apply(Store *store, UndoStack *hist) {
    if (hist->count == 0) {
        printf("ERR NOHIST\n");
        return;
    }
    hist->count -= 1;
    UndoEntry *entry = &hist->entries[hist->count];
    if (strcmp(entry->kind, "ASSET") == 0) {
        store_drop_asset(store, entry->ident);
    } else if (strcmp(entry->kind, "VULN") == 0) {
        store_drop_vuln(store, entry->ident);
    } else if (strcmp(entry->kind, "PATCH") == 0) {
        Vuln *vuln = store_vuln(store, entry->ident);
        if (vuln != NULL) {
            vuln->patched = 0;
        }
    }
    printf("OK UNDO %s %s\n", entry->kind, entry->ident);
}
