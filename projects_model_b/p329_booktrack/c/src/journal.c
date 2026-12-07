#include "common.h"

void jrn_init(Journal *journal)
{
    memset(journal, 0, sizeof(*journal));
}

void jrn_record_profile(Journal *journal, const char *user, const Profile *old)
{
    JournalRecord *record;
    if (journal->len >= MAX_JOURNAL) {
        return;
    }
    record = &journal->records[journal->len++];
    memset(record, 0, sizeof(*record));
    record->kind = JRN_PROFILE;
    snprintf(record->user, sizeof(record->user), "%s", user);
    record->has_profile = old != NULL;
    if (old != NULL) {
        record->profile = *old;
    }
}

void jrn_record_entry(Journal *journal, int kind, const Entry *old,
                      const Entry *current)
{
    JournalRecord *record;
    const Entry *snapshot = old != NULL ? old : current;
    if (snapshot == NULL || journal->len >= MAX_JOURNAL) {
        return;
    }
    record = &journal->records[journal->len++];
    memset(record, 0, sizeof(*record));
    record->kind = kind;
    snprintf(record->user, sizeof(record->user), "%s", snapshot->user);
    record->has_entry = true;
    record->entry = *snapshot;
}

bool jrn_undo(Journal *journal, Registry *registry)
{
    JournalRecord *record;
    if (journal->len <= 0) {
        return false;
    }
    record = &journal->records[journal->len - 1];
    journal->len -= 1;
    if (record->kind == JRN_PROFILE) {
        if (record->has_profile) {
            reg_put_profile(registry, &record->profile);
        } else {
            reg_remove_profile(registry, record->user);
        }
    } else if (record->kind == JRN_ADD) {
        reg_remove_entry(registry, record->entry.user, record->entry.book);
    } else {
        reg_put_entry(registry, &record->entry);
    }
    return true;
}
