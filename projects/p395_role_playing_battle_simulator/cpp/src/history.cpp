#include "app.hpp"

using namespace std;

void History::record(const Battle &battle, const string &label) {
    Snapshot saved;
    saved.battle = battle.clone();
    saved.label = label;
    entries.push_back(saved);
    if (static_cast<int>(entries.size()) > MAX_HISTORY) {
        entries.erase(entries.begin());
    }
}

Snapshot History::pop() {
    if (entries.empty()) {
        throw ParseError("ERR_EMPTY_HISTORY");
    }
    Snapshot saved = entries.back();
    entries.pop_back();
    return saved;
}

string undoCommand(Battle &battle, History &history,
                   const vector<string> &args) {
    if (!args.empty()) {
        throw ParseError("ERR_ARG_COUNT");
    }
    Snapshot saved = history.pop();
    battle.restore(saved.battle);
    return "OK UNDO " + saved.label;
}
