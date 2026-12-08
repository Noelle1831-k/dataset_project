#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record_register(const string &id) {
    entries_.push_back({JournalKind::Register, id, -1, 0});
}

void Journal::record_ingest(const string &id) {
    entries_.push_back({JournalKind::Ingest, id, -1, 0});
}

void Journal::record_revise(const string &id, int point, i64 old_value) {
    entries_.push_back({JournalKind::Revise, id, point, old_value});
}

size_t Journal::size() const {
    return entries_.size();
}

size_t Journal::undo(Registry &registry, size_t steps) {
    size_t undone = 0;
    while (undone < steps && !entries_.empty()) {
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        Series *series = registry.find_mutable(entry.id);
        if (entry.kind == JournalKind::Register) {
            registry.remove(entry.id);
        } else if (entry.kind == JournalKind::Ingest && series != nullptr) {
            if (!series->values.empty()) {
                series->values.pop_back();
            }
        } else if (entry.kind == JournalKind::Revise && series != nullptr) {
            if (entry.point >= 0 &&
                static_cast<size_t>(entry.point) < series->values.size()) {
                series->values[static_cast<size_t>(entry.point)] = entry.old_value;
            }
        }
        ++undone;
    }
    return undone;
}
