#include "app.hpp"

using namespace std;

void record_action(State &state, const string &cid, const Action &action) {
    state.history[cid].push_back(action);
}

bool has_history(State &state, const string &cid) {
    map<string, vector<Action> >::iterator found = state.history.find(cid);
    if (found == state.history.end()) {
        return false;
    }
    return !found->second.empty();
}

string undo_last(State &state, const string &cid) {
    if (!has_history(state, cid)) {
        throw ParseError("NO_UNDO");
    }
    Action action = state.history[cid].back();
    state.history[cid].pop_back();
    string kind = action.kind;
    if (kind == "CREATE") {
        remove_challenge(state, cid);
        return kind;
    }
    Challenge *challenge = find_challenge(state, cid);
    if (challenge == nullptr) {
        throw ParseError("UNKNOWN_ID");
    }
    if (kind == "MISSION") {
        remove_mission(*challenge, action.mid);
    } else if (kind == "LIMIT") {
        challenge->budget = action.old_budget;
    } else if (kind == "PLAY") {
        remove_play(*challenge, action.pid);
    } else {
        throw ParseError("BAD_ARGS");
    }
    return kind;
}
