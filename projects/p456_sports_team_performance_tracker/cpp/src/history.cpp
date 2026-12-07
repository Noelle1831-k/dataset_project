#include "app.hpp"

History::History() {
}

void History::record(const HistoryEntry &entry) {
    if (static_cast<int>(records.size()) >= MAX_HISTORY) {
        records.erase(records.begin());
    }
    records.push_back(entry);
}

std::string History::undo(Store &st) {
    if (records.empty()) {
        return "ERR NOTHING";
    }
    HistoryEntry entry = records.back();
    records.pop_back();
    if (entry.kind == "team") {
        st.remove_team(entry.tid);
    } else if (entry.kind == "game") {
        st.remove_game(entry.gid);
    } else if (entry.kind == "update") {
        Game *game = st.find_game(entry.gid);
        if (game != nullptr) {
            game->goals = entry.goals;
            game->assists = entry.assists;
            game->shots = entry.shots;
            game->poss = entry.poss;
        }
    } else if (entry.kind == "del") {
        if (st.find_game(entry.gid) == nullptr) {
            st.add_game(entry.gid, entry.tid, entry.goals, entry.assists, entry.shots, entry.poss);
        }
    }
    return "OK UNDO " + std::to_string(records.size());
}
