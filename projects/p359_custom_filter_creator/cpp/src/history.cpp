#include "app.hpp"

void record_image(State &state, const std::string &image_id) {
    HistoryEntry entry;
    entry.kind = "IMAGE";
    entry.id = image_id;
    state.history.push_back(entry);
}

void record_filter(State &state, const std::string &filter_id) {
    HistoryEntry entry;
    entry.kind = "FILTER";
    entry.id = filter_id;
    state.history.push_back(entry);
}

void record_apply(State &state, const std::string &image_id,
                  const std::vector<int> &old_grid) {
    HistoryEntry entry;
    entry.kind = "APPLY";
    entry.id = image_id;
    entry.grid = old_grid;
    state.history.push_back(entry);
}

bool undo_last(State &state, HistoryEntry &entry) {
    if (state.history.empty()) {
        return false;
    }
    entry = state.history.back();
    state.history.pop_back();
    if (entry.kind == "IMAGE") {
        remove_image(state, entry.id);
    } else if (entry.kind == "FILTER") {
        remove_filter(state, entry.id);
    } else {
        Image *image = find_image(state, entry.id);
        if (image != nullptr) {
            image->grid = entry.grid;
        }
    }
    state.undos += 1;
    return true;
}
