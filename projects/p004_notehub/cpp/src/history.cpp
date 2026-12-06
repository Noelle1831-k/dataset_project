#include "app.hpp"

HistoryRecord::HistoryRecord() : oldScore(0), oldLines(0) {
}

History::History(std::size_t cap) : limit(cap) {
}

void History::remember(const HistoryRecord &record) {
    records.push_back(record);
    if (records.size() > limit) {
        records.erase(records.begin());
    }
}

bool History::empty() const {
    return records.empty();
}

std::string History::undo(Store &store) {
    if (empty()) {
        return "ERR NO_HISTORY";
    }
    HistoryRecord record = records.back();
    records.pop_back();
    std::string kind = record.kind;
    if (kind == "ADD") {
        Note discarded;
        store.remove(record.id, discarded);
    } else if (kind == "UPDATE") {
        Note *note = store.get(record.id);
        if (note != NULL) {
            note->score = record.oldScore;
            note->lines = record.oldLines;
        }
    } else if (kind == "DEL") {
        store.add(record.snapshot);
    } else if (kind == "BATCH") {
        for (std::size_t i = 0; i < record.changes.size(); ++i) {
            Note *note = store.get(record.changes[i].first);
            if (note != NULL) {
                note->score = record.changes[i].second;
            }
        }
    }
    return "OK UNDO " + kind + " " + record.id;
}

std::size_t History::size() const {
    return records.size();
}
