#include "app.hpp"

void record(State &state, const HistoryEntry &entry) {
    state.history.push_back(entry);
    while (static_cast<int>(state.history.size()) > MAX_HISTORY) {
        state.history.erase(state.history.begin());
    }
}

bool pop_entry(State &state, HistoryEntry &out) {
    if (state.history.empty()) {
        return false;
    }
    out = state.history.back();
    state.history.pop_back();
    return true;
}

std::vector<std::string> undo(State &state) {
    HistoryEntry entry;
    if (!pop_entry(state, entry)) {
        return std::vector<std::string>{"ERR EMPTY"};
    }
    if (entry.kind == "ADD") {
        int removed = 0;
        for (std::size_t i = 0; i < entry.ids.size(); i += 1) {
            if (find_folder(state, entry.ids[i]) != nullptr) {
                remove_folder(state, entry.ids[i]);
                removed += 1;
            }
        }
        return std::vector<std::string>{"OK UNDO ADD " + std::to_string(removed)};
    }
    if (entry.kind == "UPD") {
        Folder *folder = find_folder(state, entry.id);
        if (folder != nullptr) {
            folder->size = entry.size;
            folder->files = entry.files;
        }
        return std::vector<std::string>{"OK UNDO UPD " + std::to_string(entry.id)};
    }
    int restored = 0;
    for (std::size_t i = 0; i < entry.records.size(); i += 1) {
        if (find_folder(state, entry.records[i].id) == nullptr) {
            insert_folder(state, entry.records[i]);
            restored += 1;
        }
    }
    return std::vector<std::string>{"OK UNDO DEL " + std::to_string(restored)};
}
