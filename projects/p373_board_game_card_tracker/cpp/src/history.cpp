#include "app.hpp"

void push_history(State &state, const std::string &kind, const Card &card, bool had_before) {
    if (static_cast<int>(state.history.size()) >= MAX_HISTORY) {
        state.history.erase(state.history.begin());
    }
    HistoryEntry entry;
    entry.kind = kind;
    entry.id = card.id;
    entry.had_before = had_before;
    entry.card = card;
    state.history.push_back(entry);
}

bool undo_last(State &state, std::string &kind, int &id) {
    if (state.history.empty()) {
        return false;
    }
    HistoryEntry entry = state.history.back();
    state.history.pop_back();
    kind = entry.kind;
    id = entry.id;
    if (entry.kind == "ADD") {
        delete_card(state, id);
    } else {
        if (!put_card(state, entry.card)) {
            return false;
        }
    }
    return true;
}
