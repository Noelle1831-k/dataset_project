#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

static void jrn_push(Journal *journal, const JournalRecord *record) {
    if (journal->count >= MAX_JOURNAL) {
        memmove(&journal->records[0], &journal->records[1],
                sizeof(JournalRecord) * (size_t)(MAX_JOURNAL - 1));
        journal->count -= 1;
    }
    journal->records[journal->count] = *record;
    journal->count += 1;
}

void jrn_record_add(Journal *journal, const Folder *folder) {
    JournalRecord record;
    memset(&record, 0, sizeof(record));
    record.kind = 1;
    record.folder = *folder;
    jrn_push(journal, &record);
}

void jrn_record_update(Journal *journal, const Folder *folder,
                       int64_t old_size, int64_t old_files) {
    JournalRecord record;
    memset(&record, 0, sizeof(record));
    record.kind = 2;
    record.folder = *folder;
    record.old_size = old_size;
    record.old_files = old_files;
    jrn_push(journal, &record);
}

void jrn_record_remove(Journal *journal, const Folder *folder) {
    JournalRecord record;
    memset(&record, 0, sizeof(record));
    record.kind = 3;
    record.folder = *folder;
    jrn_push(journal, &record);
}

int jrn_length(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_rollback(Journal *journal, int64_t steps, Registry *registry) {
    int64_t offset;
    if (steps < 1 || steps > (int64_t)journal->count) {
        return ST_BAD_ARG;
    }
    for (offset = 0; offset < steps; ++offset) {
        const JournalRecord *record =
            &journal->records[journal->count - 1 - (int)offset];
        if (record->kind == 1) {
            reg_remove(registry, record->folder.fid);
        } else if (record->kind == 2) {
            reg_update(registry, record->folder.fid,
                       record->old_size, record->old_files);
        } else if (record->kind == 3) {
            reg_add(registry, &record->folder);
        }
    }
    journal->count -= (int)steps;
    return ST_OK;
}
