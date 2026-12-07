#include "common.h"

static JournalEntry *make_entry(Journal *journal) {
    if (journal->count >= MAX_JOURNAL) {
        memmove(&journal->items[0], &journal->items[1],
                (size_t)(MAX_JOURNAL - 1) * sizeof(JournalEntry));
        journal->count--;
    }
    JournalEntry *entry = &journal->items[journal->count++];
    memset(entry, 0, sizeof(*entry));
    return entry;
}

void jrn_add(Journal *journal, const char *id, int64_t next_seq) {
    JournalEntry *entry = make_entry(journal);
    entry->kind = J_ADD;
    strcpy(entry->item.id, id);
    entry->next_seq = next_seq;
}

void jrn_drop(Journal *journal, const Article *article, int64_t next_seq) {
    JournalEntry *entry = make_entry(journal);
    entry->kind = J_DROP;
    entry->item = *article;
    entry->next_seq = next_seq;
}

void jrn_edit(Journal *journal, const Article *previous, int64_t next_seq) {
    JournalEntry *entry = make_entry(journal);
    entry->kind = J_EDIT;
    entry->previous = *previous;
    entry->next_seq = next_seq;
}

void jrn_pref(Journal *journal, const char *topic, int had_previous,
              int64_t previous_weight, int64_t next_seq) {
    JournalEntry *entry = make_entry(journal);
    entry->kind = J_PREF;
    strcpy(entry->topic, topic);
    entry->had_previous = had_previous;
    entry->previous_weight = previous_weight;
    entry->next_seq = next_seq;
}

int jrn_rollback(Journal *journal, int steps, Registry *registry, Preferences *preferences) {
    int applied = 0;
    while (applied < steps && journal->count > 0) {
        JournalEntry *entry = &journal->items[--journal->count];
        if (entry->kind == J_ADD) {
            reg_remove(registry, entry->item.id);
        } else if (entry->kind == J_DROP) {
            reg_insert_raw(registry, &entry->item);
        } else if (entry->kind == J_EDIT) {
            Article *article = reg_get(registry, entry->previous.id);
            if (article != NULL) *article = entry->previous;
        } else {
            if (entry->had_previous) prefs_set(preferences, entry->topic, entry->previous_weight);
            else prefs_remove(preferences, entry->topic);
        }
        registry->next_seq = entry->next_seq;
        applied++;
    }
    return applied;
}
