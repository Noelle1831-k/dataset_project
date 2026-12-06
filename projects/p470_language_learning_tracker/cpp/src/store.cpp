#include "app.hpp"
using namespace std;

const int GOAL_MAX = 64;
const int SESSION_MAX = 256;
const int WORD_MAX = 128;

State new_state() {
    return State();
}

Goal *find_goal(State &state, int gid) {
    for (auto &goal : state.goals) {
        if (goal.id == gid) {
            return &goal;
        }
    }
    return nullptr;
}

Session *find_session(State &state, int sid) {
    for (auto &session : state.sessions) {
        if (session.id == sid) {
            return &session;
        }
    }
    return nullptr;
}

Word *find_word(State &state, int wid) {
    for (auto &word : state.words) {
        if (word.id == wid) {
            return &word;
        }
    }
    return nullptr;
}

bool add_goal(State &state, int gid, int target) {
    Goal *goal = find_goal(state, gid);
    if (goal != nullptr) {
        goal->target = target;
        return true;
    }
    if (static_cast<int>(state.goals.size()) >= GOAL_MAX) {
        return false;
    }
    state.goals.push_back({gid, target});
    return true;
}

bool add_session(State &state, int sid, int gid, int minutes, int day) {
    if (find_session(state, sid) != nullptr) {
        return false;
    }
    if (static_cast<int>(state.sessions.size()) >= SESSION_MAX) {
        return false;
    }
    state.sessions.push_back({sid, gid, minutes, day});
    return true;
}

bool upsert_word(State &state, int wid, int gid, const string &term, int mastery) {
    Word *word = find_word(state, wid);
    if (word != nullptr) {
        word->gid = gid;
        word->term = term;
        word->mastery = mastery;
        return true;
    }
    if (static_cast<int>(state.words.size()) >= WORD_MAX) {
        return false;
    }
    state.words.push_back({wid, gid, mastery, term});
    return true;
}
