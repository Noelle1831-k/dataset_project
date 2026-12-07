#include "common.hpp"

using namespace std;
using namespace engine;

void engine::jrn_record(Journal &journal, JournalKind kind, const string &id,
                        i64 value, const Budget *snapshot) {
    JournalEntry entry;
    entry.kind = kind;
    entry.id = id;
    entry.value = value;
    if (snapshot != nullptr) {
        entry.snapshot = *snapshot;
        entry.has_snapshot = true;
    }
    journal.entries.push_back(entry);
}

size_t engine::jrn_remaining(const Journal &journal) {
    return journal.entries.size();
}

bool engine::jrn_rollback(Registry &registry, Journal &journal, i64 count, Status &status) {
    if (count <= 0) {
        status = Status::BadArg;
        return false;
    }
    if (journal.entries.empty()) {
        status = Status::Empty;
        return false;
    }
    if (count > static_cast<i64>(journal.entries.size())) {
        status = Status::Range;
        return false;
    }
    for (i64 step = 0; step < count; step += 1) {
        JournalEntry patch = journal.entries.back();
        journal.entries.pop_back();
        Budget *budget = reg_get(registry, patch.id);
        if (patch.kind == JournalKind::Create) {
            reg_erase(registry, patch.id);
        } else if (patch.kind == JournalKind::Spend && budget != nullptr) {
            budget->spent = budget->spent > patch.value ? budget->spent - patch.value : 0;
        } else if (patch.kind == JournalKind::Update && budget != nullptr) {
            budget->limit = patch.value;
        } else if (patch.kind == JournalKind::Remove && patch.has_snapshot) {
            reg_restore(registry, patch.snapshot);
        }
    }
    return true;
}
