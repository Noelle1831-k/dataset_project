#include "app.hpp"

History::History() : limit(MAX_HISTORY) {}

bool History::is_full() const {
    return (int)records.size() >= limit;
}

int History::depth() const {
    return (int)records.size();
}

bool History::push_create(const Note &note) {
    if (is_full()) {
        return false;
    }
    HistoryRecord record;
    record.kind = KIND_CREATE;
    record.snap = note;
    records.push_back(record);
    return true;
}

bool History::push_edit(const Note &before) {
    if (is_full()) {
        return false;
    }
    HistoryRecord record;
    record.kind = KIND_EDIT;
    record.snap = before;
    records.push_back(record);
    return true;
}

bool History::push_delete(const Note &before) {
    if (is_full()) {
        return false;
    }
    HistoryRecord record;
    record.kind = KIND_DELETE;
    record.snap = before;
    records.push_back(record);
    return true;
}

bool History::undo(int count, Store &state) {
    if (count <= 0 || count > depth()) {
        return false;
    }
    for (int step = 0; step < count; step++) {
        HistoryRecord record = records.back();
        records.pop_back();
        if (record.kind == KIND_CREATE) {
            state.remove_note(record.snap.note_id);
        } else if (record.kind == KIND_EDIT) {
            Note *current = state.get_note(record.snap.note_id);
            if (current != nullptr) {
                state.restore_fields(current, record.snap);
            }
        } else {
            state.restore_note(record.snap);
        }
        state.rev += 1;
    }
    return true;
}
