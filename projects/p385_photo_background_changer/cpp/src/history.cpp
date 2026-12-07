#include "app.hpp"

using namespace std;

void recordHistory(State &state, const string &cid) {
    HistoryEntry entry;
    entry.id = cid;
    const Canvas *canvas = findCanvasConst(state, cid);
    if (canvas == nullptr) {
        entry.existed = false;
    } else {
        entry.existed = true;
        entry.snap = *canvas;
    }
    state.history.push_back(entry);
    if (state.history.size() > static_cast<size_t>(HISTORY_LIMIT)) {
        state.history.erase(state.history.begin());
    }
}

int historyDepth(const State &state) {
    return static_cast<int>(state.history.size());
}

string undoHistory(State &state, string &cid) {
    if (state.history.empty()) {
        return "EMPTY_HISTORY";
    }
    HistoryEntry entry = state.history.back();
    state.history.pop_back();
    cid = entry.id;
    if (!entry.existed) {
        dropCanvas(state, cid);
        return "";
    }
    Canvas *canvas = findCanvas(state, cid);
    if (canvas == nullptr) {
        state.canvases.push_back(entry.snap);
    } else {
        *canvas = entry.snap;
    }
    bool present = false;
    for (size_t i = 0; i < state.ids.size(); i += 1) {
        if (state.ids[i] == cid) {
            present = true;
            break;
        }
    }
    if (!present) {
        state.ids.push_back(cid);
    }
    restoreIds(state);
    return "";
}
