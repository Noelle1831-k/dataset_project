#include "app.hpp"

void record(State &state, const std::string &action, const Shape &shape) {
    HistoryRec rec;
    rec.type = action;
    rec.shape = shape;
    state.history.push_back(rec);
    if (static_cast<int>(state.history.size()) > MAX_HISTORY) {
        state.history.erase(state.history.begin());
    }
}

int undo(State &state, HistoryRec &rec) {
    if (state.history.empty()) {
        return 0;
    }
    rec = state.history.back();
    state.history.pop_back();
    if (rec.type == "DEF") {
        int index = findIndex(state, rec.shape.id);
        if (index >= 0) {
            removeAt(state, index);
        }
        return 1;
    }
    int index = findIndex(state, rec.shape.id);
    if (index >= 0) {
        state.shapes[static_cast<std::size_t>(index)] = rec.shape;
    } else if (!addShape(state, rec.shape)) {
        return 2;
    }
    return 1;
}

bool cmdUndo(State &state, const std::vector<std::string> &toks) {
    if (toks.size() != 1) {
        std::cout << "ERR SYNTAX\n";
        return false;
    }
    HistoryRec rec;
    int status = undo(state, rec);
    if (status == 0) {
        std::cout << "ERR EMPTY\n";
        return false;
    }
    if (status == 2) {
        std::cout << "ERR FULL\n";
        return false;
    }
    std::cout << "OK UNDO " << rec.type << " " << rec.shape.id << "\n";
    return true;
}
