#include "app.hpp"
#include <algorithm>
using namespace std;

const int GOAL_MAX = 64;
const int WORD_MAX = 128;

string set_goal(State &state, History &history, int gid, int target) {
    if (find_goal(state, gid) == nullptr && static_cast<int>(state.goals.size()) >= GOAL_MAX) {
        return "FULL";
    }
    remember(history, state, "GOAL");
    add_goal(state, gid, target);
    return "";
}

string create_session(State &state, History &history, int sid, int gid, int minutes, int day) {
    if (find_session(state, sid) != nullptr) {
        return "DUP_ID";
    }
    remember(history, state, "SESSION");
    if (!add_session(state, sid, gid, minutes, day)) {
        history.entries.pop_back();
        return "FULL";
    }
    return "";
}

string put_word(State &state, History &history, int wid, int gid, const string &term, int mastery) {
    if (find_word(state, wid) == nullptr && static_cast<int>(state.words.size()) >= WORD_MAX) {
        return "FULL";
    }
    remember(history, state, "WORD");
    if (!upsert_word(state, wid, gid, term, mastery)) {
        history.entries.pop_back();
        return "FULL";
    }
    return "";
}

string remove_goal(State &state, History &history, int gid) {
    if (find_goal(state, gid) == nullptr) {
        return "NO_GOAL";
    }
    remember(history, state, "DROP_G");
    state.goals.erase(remove_if(state.goals.begin(), state.goals.end(),
        [gid](const Goal &goal) { return goal.id == gid; }), state.goals.end());
    state.sessions.erase(remove_if(state.sessions.begin(), state.sessions.end(),
        [gid](const Session &session) { return session.gid == gid; }), state.sessions.end());
    state.words.erase(remove_if(state.words.begin(), state.words.end(),
        [gid](const Word &word) { return word.gid == gid; }), state.words.end());
    return "";
}

string remove_session(State &state, History &history, int sid) {
    if (find_session(state, sid) == nullptr) {
        return "NO_SESSION";
    }
    remember(history, state, "DROP_S");
    state.sessions.erase(remove_if(state.sessions.begin(), state.sessions.end(),
        [sid](const Session &session) { return session.id == sid; }), state.sessions.end());
    return "";
}

string remove_word(State &state, History &history, int wid) {
    if (find_word(state, wid) == nullptr) {
        return "NO_WORD";
    }
    remember(history, state, "DROP_W");
    state.words.erase(remove_if(state.words.begin(), state.words.end(),
        [wid](const Word &word) { return word.id == wid; }), state.words.end());
    return "";
}
