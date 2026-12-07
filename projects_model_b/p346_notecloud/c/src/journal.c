#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(Journal));
}

int jrn_record(Journal *journal, const JournalEntry *entry) {
    if (journal->count >= NC_MAX_JOURNAL) {
        return -1;
    }
    memcpy(&journal->entries[journal->count], entry, sizeof(JournalEntry));
    journal->count++;
    journal->applied++;
    return 0;
}

int64_t jrn_undo(Registry *reg, Journal *journal, int64_t steps, char *err) {
    int64_t done = 0;
    if (steps < 1 || steps > journal->count) {
        strcpy(err, "RANGE");
        return -1;
    }
    while (done < steps) {
        JournalEntry entry = journal->entries[journal->count - 1];
        journal->count--;
        if (strcmp(entry.kind, "add_nb") == 0) {
            reg_drop_notebook(reg, entry.nb);
        } else if (strcmp(entry.kind, "add_note") == 0) {
            reg_delete_note(reg, entry.note);
        } else if (strcmp(entry.kind, "upd_note") == 0 ||
                   strcmp(entry.kind, "rm_note") == 0) {
            reg_restore_note(reg, &entry.before);
        }
        done++;
    }
    return done;
}
