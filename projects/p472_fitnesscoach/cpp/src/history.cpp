#include "app.hpp"

std::string revert(AppState &state, const UndoRec &rec) {
    if (rec.kind == 0) {
        removeEx(state, rec.key);
        return "OK UNDO EX " + rec.key;
    }
    if (rec.kind == 1) {
        state.exercises.push_back(rec.ex);
        return "OK UNDO DEL " + rec.key;
    }
    if (rec.kind == 2) {
        if (!rec.hasPrev) {
            for (std::size_t i = 0; i < state.users.size(); ++i) {
                if (state.users[i].uid == rec.key) {
                    state.users.erase(state.users.begin() + static_cast<std::ptrdiff_t>(i));
                    break;
                }
            }
            return "OK UNDO USR " + rec.key;
        }
        User *user = findUser(state, rec.key);
        if (user != nullptr) {
            user->goal = rec.prevGoal;
            user->level = rec.prevLevel;
            user->equipMask = rec.prevMask;
            user->maxDuration = rec.prevDuration;
        }
        return "OK UNDO USR " + rec.key;
    }
    User *user = findUser(state, rec.key);
    if (user != nullptr && !user->sessions.empty()) {
        Session session = user->sessions.back();
        user->sessions.pop_back();
        user->totalMin -= session.minutes;
        user->totalCal -= session.calories;
    }
    return "OK UNDO LOG " + rec.key;
}

std::vector<std::string> cmdUndo(AppState &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR ARG"};
    }
    if (state.undo.empty()) {
        return {"ERR EMPTY"};
    }
    UndoRec rec = state.undo.back();
    state.undo.pop_back();
    return {revert(state, rec)};
}
