#include "app.hpp"

#include <cstddef>
#include <string>
#include <vector>

int history_depth(const History &hist) {
    return static_cast<int>(hist.entries.size());
}

void history_record(History &hist, const std::string &label, const State &snap) {
    HistoryEntry entry;
    entry.label = label;
    entry.snap = snap;
    hist.entries.push_back(entry);
    while (static_cast<int>(hist.entries.size()) > MAX_HISTORY) {
        hist.entries.erase(hist.entries.begin());
    }
}

bool history_undo(History &hist, State &state, std::vector<std::string> &lines) {
    if (hist.entries.empty()) {
        lines.push_back("ERR NO_UNDO");
        return false;
    }
    HistoryEntry entry = hist.entries.back();
    hist.entries.pop_back();
    state = entry.snap;
    lines.push_back("OK UNDO " + entry.label);
    lines.push_back("STATE events=" + std::to_string(state.events.size()) +
                    " players=" + std::to_string(state.players.size()) +
                    " games=" + std::to_string(state.games.size()));
    return true;
}
