#include "app.hpp"

static const std::size_t HISTORY_LIMIT = 128;

std::map<int, Image> snapshotImages(const State &state) {
    return state.images;
}

void recordHistory(State &state, const std::string &label,
                   std::map<int, Image> saved_images) {
    Snapshot entry;
    entry.images = saved_images;
    entry.label = label;
    state.history.push_back(entry);
    while (state.history.size() > HISTORY_LIMIT) {
        state.history.erase(state.history.begin());
    }
}

std::string undoHistory(State &state) {
    if (state.history.empty()) {
        throw CliError("EMPTY_HISTORY");
    }
    Snapshot entry = state.history.back();
    state.history.pop_back();
    state.images = entry.images;
    return entry.label;
}

int historyDepth(const State &state) {
    return static_cast<int>(state.history.size());
}
