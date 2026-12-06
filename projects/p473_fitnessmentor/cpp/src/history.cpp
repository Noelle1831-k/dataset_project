#include "app.hpp"

using namespace std;

static void TrimUndo(Store &st) {
    if (static_cast<int>(st.undo.size()) >= MAX_UNDO) {
        st.undo.erase(st.undo.begin());
    }
}

void PushUndoExercise(Store &st, const string &kind, const Exercise &ex) {
    TrimUndo(st);
    UndoEntry entry;
    entry.kind = kind;
    entry.exercise = ex;
    st.undo.push_back(entry);
}

void PushUndoMember(Store &st, const string &kind, const Member &member,
                    int oldBudget, bool oldHasBudget) {
    TrimUndo(st);
    UndoEntry entry;
    entry.kind = kind;
    entry.member = member;
    entry.oldBudget = oldBudget;
    entry.oldHasBudget = oldHasBudget;
    st.undo.push_back(entry);
}

void PushUndoSession(Store &st, const string &kind, const Session &session) {
    TrimUndo(st);
    UndoEntry entry;
    entry.kind = kind;
    entry.session = session;
    st.undo.push_back(entry);
}

bool HasUndo(const Store &st) {
    return !st.undo.empty();
}

static bool DropSession(Store &st, int index, const string &memberId) {
    if (index >= 0 && index < static_cast<int>(st.sessions.size())) {
        if (st.sessions[index].member == memberId) {
            st.sessions.erase(st.sessions.begin() + index);
            return true;
        }
    }
    for (int i = static_cast<int>(st.sessions.size()) - 1; i >= 0; i -= 1) {
        if (st.sessions[i].member == memberId) {
            st.sessions.erase(st.sessions.begin() + i);
            return true;
        }
    }
    return false;
}

static int DropSessions(Store &st, const string &memberId) {
    vector<Session> kept;
    int removed = 0;
    for (size_t i = 0; i < st.sessions.size(); i += 1) {
        if (st.sessions[i].member == memberId) {
            removed += 1;
        } else {
            kept.push_back(st.sessions[i]);
        }
    }
    st.sessions = kept;
    for (size_t i = 0; i < kept.size(); i += 1) {
        st.sessions[i].index = static_cast<int>(i);
    }
    return removed;
}

string UndoLast(Store &st) {
    if (st.undo.empty()) {
        return "";
    }
    UndoEntry entry = st.undo.back();
    st.undo.pop_back();
    if (entry.kind == "ADD") {
        st.exercises.erase(entry.exercise.id);
        return "ADD";
    }
    if (entry.kind == "DEL") {
        st.exercises[entry.exercise.id] = entry.exercise;
        return "DEL";
    }
    if (entry.kind == "USER") {
        st.members.erase(entry.member.id);
        DropSessions(st, entry.member.id);
        return "USER";
    }
    if (entry.kind == "AVAIL") {
        Member *member = FindMember(st, entry.member.id);
        if (member != NULL) {
            member->budget = entry.oldBudget;
            member->hasBudget = entry.oldHasBudget;
        }
        return "AVAIL";
    }
    if (entry.kind == "LOG") {
        DropSession(st, entry.session.index, entry.session.member);
        return "LOG";
    }
    return "";
}
