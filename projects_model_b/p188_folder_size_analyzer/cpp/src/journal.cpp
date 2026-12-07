#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

static void jrn_push(Journal& journal, const JournalRecord& record) {
    journal.records.push_back(record);
    if (journal.records.size() > journal.capacity) {
        journal.records.erase(journal.records.begin());
    }
}

void jrn_record_add(Journal& journal, const Folder& folder) {
    JournalRecord record;
    record.kind = 1;
    record.folder = folder;
    jrn_push(journal, record);
}

void jrn_record_update(Journal& journal, const Folder& folder, i64 old_size,
                       i64 old_files) {
    JournalRecord record;
    record.kind = 2;
    record.folder = folder;
    record.old_size = old_size;
    record.old_files = old_files;
    jrn_push(journal, record);
}

void jrn_record_remove(Journal& journal, const Folder& folder) {
    JournalRecord record;
    record.kind = 3;
    record.folder = folder;
    jrn_push(journal, record);
}

size_t jrn_length(const Journal& journal) {
    return journal.records.size();
}

Status jrn_rollback(Journal& journal, i64 steps, Registry& registry) {
    if (steps < 1 || static_cast<size_t>(steps) > journal.records.size()) {
        return Status::BadArg;
    }
    for (i64 offset = 0; offset < steps; ++offset) {
        const JournalRecord& record = journal.records[journal.records.size() - 1 - static_cast<size_t>(offset)];
        if (record.kind == 1) {
            reg_remove(registry, record.folder.fid);
        } else if (record.kind == 2) {
            reg_update(registry, record.folder.fid, record.old_size, record.old_files);
        } else if (record.kind == 3) {
            reg_add(registry, record.folder);
        }
    }
    journal.records.resize(journal.records.size() - static_cast<size_t>(steps));
    return Status::Ok;
}

}  // namespace engine
