#include "app.h"

void journal_init(Journal *journal) {
    journal->count = 0;
}

void journal_push(Journal *journal, const char *kind, const char *pid,
                  const Port *snapshot) {
    if (journal->count >= SP_MAX_HISTORY) {
        int index = 0;
        while (index + 1 < journal->count) {
            journal->entries[index] = journal->entries[index + 1];
            index += 1;
        }
        journal->count -= 1;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    snprintf(entry->kind, sizeof(entry->kind), "%s", kind);
    snprintf(entry->id, sizeof(entry->id), "%s", pid);
    entry->snapshot = *snapshot;
    journal->count += 1;
}

int journal_depth(const Journal *journal) {
    return journal->count;
}

static void replay(Registry *store, const JournalEntry *record) {
    if (strcmp(record->kind, "ADD") == 0) {
        remove_port(store, record->id, NULL);
    } else if (strcmp(record->kind, "DEL") == 0) {
        insert_port(store, &record->snapshot);
    } else {
        replace_port(store, record->id, &record->snapshot);
    }
}

void undo(Registry *store, Journal *journal, Response *response) {
    if (journal->count == 0) {
        response_push(response, "ERR EMPTY");
        return;
    }
    journal->count -= 1;
    JournalEntry record = journal->entries[journal->count];
    replay(store, &record);
    char line[SP_MAX_LINE];
    snprintf(line, sizeof(line), "OK UNDO %s", record.kind);
    response_push(response, line);
}
