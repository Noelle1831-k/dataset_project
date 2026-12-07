#include "app.hpp"

static const std::size_t MAX_HISTORY = 1000;

static void push_history(State &state, const HistoryEntry &entry) {
    state.history.push_back(entry);
    if (state.history.size() > MAX_HISTORY) {
        state.history.erase(state.history.begin());
    }
}

void record_add(State &state, ll id) {
    HistoryEntry entry = {"add", id, 0, {0, 0, 0, 0, 0, 0, 0, 0}};
    push_history(state, entry);
}

void record_update(State &state, const Shape &before) {
    HistoryEntry entry = {"update", before.id, 0, before};
    push_history(state, entry);
}

void record_delete(State &state, std::size_t index, const Shape &before) {
    HistoryEntry entry = {"delete", before.id, index, before};
    push_history(state, entry);
}

std::string undo_state(State &state) {
    if (state.history.empty()) {
        return "ERR EMPTY";
    }
    HistoryEntry entry = state.history.back();
    state.history.pop_back();
    if (entry.kind == "add") {
        int index = find_index(state.shapes, entry.id);
        if (index >= 0) {
            remove_at(state.shapes, static_cast<std::size_t>(index));
        }
    } else if (entry.kind == "update") {
        int index = find_index(state.shapes, entry.before.id);
        if (index >= 0) {
            state.shapes[static_cast<std::size_t>(index)] = entry.before;
        }
    } else {
        insert_at(state.shapes, entry.index, entry.before);
    }
    return "OK " + std::to_string(state.shapes.size());
}
