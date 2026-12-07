#include "common.h"

static void jrn_push(Journal *journal, UndoKind kind, const char *key,
                     const Menu *previous) {
    UndoRecord *record;
    if (journal->count >= ME_MAX_JOURNAL) {
        return;
    }
    record = &journal->entries[journal->count];
    record->kind = kind;
    strcpy(record->key, key);
    if (previous == NULL) {
        memset(&record->previous, 0, sizeof(record->previous));
    } else {
        dom_clone_menu(&record->previous, previous);
    }
    journal->count += 1;
    journal->sequence += 1;
}

void jrn_record_register(Journal *journal, const char *rid) {
    jrn_push(journal, UNDO_RESTAURANT, rid, NULL);
}

void jrn_record_dish(Journal *journal, const char *did) {
    jrn_push(journal, UNDO_DISH, did, NULL);
}

void jrn_record_build(Journal *journal, const char *mid) {
    jrn_push(journal, UNDO_MENU, mid, NULL);
}

void jrn_record_update(Journal *journal, const Menu *menu) {
    jrn_push(journal, UNDO_MENU_UPDATE, menu->mid, menu);
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

int64_t jrn_sequence(const Journal *journal) {
    return journal->sequence;
}

int jrn_rollback(Journal *journal, Repository *repository, int steps) {
    int applied = 0;
    while (applied < steps && journal->count > 0) {
        UndoRecord record = journal->entries[journal->count - 1];
        journal->count -= 1;
        if (record.kind == UNDO_RESTAURANT) {
            reg_remove_restaurant(repository, record.key);
        } else if (record.kind == UNDO_DISH) {
            reg_remove_dish(repository, record.key);
        } else if (record.kind == UNDO_MENU) {
            reg_remove_menu(repository, record.key);
        } else if (record.kind == UNDO_MENU_UPDATE) {
            reg_restore_menu(repository, &record.previous);
        }
        applied += 1;
    }
    return applied;
}
