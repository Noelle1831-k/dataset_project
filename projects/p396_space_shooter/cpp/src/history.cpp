#include "app.hpp"

using namespace std;

void history_clear(History &history) {
    history.snaps.clear();
}

int history_depth(const History &history) {
    return (int)history.snaps.size();
}

void history_record(History &history, const Game &game) {
    Game snap;
    take_snapshot(game, snap);
    history.snaps.push_back(snap);
    if ((int)history.snaps.size() > MAX_HISTORY) {
        history.snaps.erase(history.snaps.begin());
    }
}

bool history_undo(History &history, Game &game) {
    if (history.snaps.empty()) {
        return false;
    }
    Game snap = history.snaps.back();
    history.snaps.pop_back();
    load_snapshot(game, snap);
    return true;
}

vector<string> handle_undo(Game &game, History &history,
                           const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return {err("ARGS")};
    }
    if (!history_undo(history, game)) {
        return {err("NOUNDO")};
    }
    return {"OK UNDO " + to_string(history_depth(history))};
}
