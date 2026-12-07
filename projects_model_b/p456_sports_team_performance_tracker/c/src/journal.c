#include "common.h"

static void copy_text(char *target, size_t cap, const char *source) {
    if (cap == 0) {
        return;
    }
    snprintf(target, cap, "%s", source);
}

void jrn_init(Journal *journal) {
    journal->count = 0;
}

void jrn_record_create(Journal *journal, const char *name) {
    if (journal->count >= MAX_JOURNAL) {
        return;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    entry->kind = JRN_CREATE;
    copy_text(entry->name, sizeof(entry->name), name);
    journal->count += 1;
}

void jrn_record_update(Journal *journal, const char *name, const char *old_league) {
    if (journal->count >= MAX_JOURNAL) {
        return;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    entry->kind = JRN_UPDATE;
    copy_text(entry->name, sizeof(entry->name), name);
    copy_text(entry->old_league, sizeof(entry->old_league), old_league);
    journal->count += 1;
}

void jrn_record_match(Journal *journal, const char *name, int64_t goals, int64_t assists,
                      int64_t shots, int64_t possession, const char *result,
                      const char *old_last) {
    if (journal->count >= MAX_JOURNAL) {
        return;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    entry->kind = JRN_MATCH;
    copy_text(entry->name, sizeof(entry->name), name);
    entry->goals = goals;
    entry->assists = assists;
    entry->shots = shots;
    entry->possession = possession;
    copy_text(entry->result, sizeof(entry->result), result);
    copy_text(entry->old_last, sizeof(entry->old_last), old_last);
    journal->count += 1;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

int jrn_rollback(Journal *journal, Registry *registry, int steps) {
    int undone = 0;
    while (undone < steps && journal->count > 0) {
        JournalEntry entry = journal->entries[journal->count - 1];
        journal->count -= 1;
        Team *team = reg_find(registry, entry.name);
        if (entry.kind == JRN_CREATE) {
            reg_remove(registry, entry.name);
        } else if (entry.kind == JRN_UPDATE && team != NULL) {
            copy_text(team->league, sizeof(team->league), entry.old_league);
        } else if (entry.kind == JRN_MATCH && team != NULL) {
            dom_undo_match(team, entry.goals, entry.assists, entry.shots,
                           entry.possession, entry.result, entry.old_last);
        }
        undone += 1;
    }
    return undone;
}
