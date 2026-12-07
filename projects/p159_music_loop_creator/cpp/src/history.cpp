#include "app.hpp"

void push_remove(History &history, const std::string &id) {
    UndoRecord record;
    record.kind = UNDO_REMOVE;
    record.id = id;
    history.records.push_back(record);
}

void push_restore(History &history, const Track &track) {
    UndoRecord record;
    record.kind = UNDO_RESTORE;
    record.track = track;
    history.records.push_back(record);
}

void push_tempo(History &history, int tempo) {
    UndoRecord record;
    record.kind = UNDO_TEMPO;
    record.tempo = tempo;
    history.records.push_back(record);
}

int undo(History &history, Store &store, int steps) {
    int applied = 0;
    while (applied < steps && !history.records.empty()) {
        UndoRecord record = history.records.back();
        history.records.pop_back();
        if (record.kind == UNDO_REMOVE) {
            store_remove(store, record.id);
        } else if (record.kind == UNDO_RESTORE) {
            store_put(store, record.track);
        } else {
            store.tempo = record.tempo;
        }
        applied += 1;
    }
    return applied;
}
