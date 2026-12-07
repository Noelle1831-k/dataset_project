#include "app.h"

void record_undo(Vault *vault, int kind, const char *nid, const char *bid, int old_prio,
                 int old_rev, const char *old_body) {
    if (vault->undo_count >= MAX_UNDO) {
        return;
    }
    UndoRec *entry = &vault->undo[vault->undo_count];
    entry->kind = kind;
    copy_str(entry->nid, MAX_ID, nid == NULL ? "" : nid);
    copy_str(entry->bid, MAX_ID, bid == NULL ? "" : bid);
    entry->old_prio = old_prio;
    entry->old_rev = old_rev;
    copy_str(entry->old_body, MAX_BODY, old_body == NULL ? "" : old_body);
    vault->undo_count += 1;
}

void prune_undo(Vault *vault) {
    int kept = 0;
    for (int i = 0; i < vault->undo_count; i += 1) {
        UndoRec *entry = &vault->undo[i];
        int alive = 1;
        if (entry->kind != KIND_BOOK) {
            alive = find_note(vault, entry->nid) >= 0;
        }
        if (alive) {
            if (kept != i) {
                vault->undo[kept] = vault->undo[i];
            }
            kept += 1;
        }
    }
    vault->undo_count = kept;
}

int undo_last(Vault *vault) {
    if (vault->undo_count == 0) {
        printf("ERR NOTHING_TO_UNDO\n");
        return 0;
    }
    UndoRec entry = vault->undo[vault->undo_count - 1];
    vault->undo_count -= 1;
    if (entry.kind == KIND_BOOK) {
        int removed = drop_book(vault, entry.bid);
        prune_undo(vault);
        printf("OK UNDO BOOK %s %d\n", entry.bid, removed);
        return 0;
    }
    if (entry.kind == KIND_ADD) {
        int index = find_note(vault, entry.nid);
        if (index >= 0) {
            for (int i = index; i + 1 < vault->note_count; i += 1) {
                vault->notes[i] = vault->notes[i + 1];
            }
            vault->note_count -= 1;
        }
        prune_undo(vault);
        printf("OK UNDO ADD %s\n", entry.nid);
        return 0;
    }
    int index = find_note(vault, entry.nid);
    if (index < 0) {
        prune_undo(vault);
        printf("ERR NO_NOTE\n");
        return 0;
    }
    Note *note = &vault->notes[index];
    if (entry.kind == KIND_EDIT) {
        note->prio = entry.old_prio;
        note->rev = entry.old_rev;
        copy_str(note->body, MAX_BODY, entry.old_body);
        printf("OK UNDO EDIT %s %d\n", note->id, note->rev);
        return 0;
    }
    note->deleted = 0;
    printf("OK UNDO DEL %s\n", note->id);
    return 0;
}
