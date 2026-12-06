#include "app.hpp"

using namespace std;

vector<string> CmdAdd(Store &st, const vector<string> &toks) {
    if (toks.size() != 7) {
        return vector<string>(1, "ERR BAD_ARGS");
    }
    const string &exId = toks[1];
    const string &name = toks[2];
    if (!IsToken(exId, ID_LIMIT)) {
        return vector<string>(1, "ERR BAD_ID");
    }
    if (!IsToken(name, NAME_LIMIT)) {
        return vector<string>(1, "ERR BAD_NAME");
    }
    int minutes = 0;
    int intensity = 0;
    if (!ParseInt(toks[5], &minutes) || !ParseInt(toks[6], &intensity)) {
        return vector<string>(1, "ERR BAD_NUM");
    }
    if (ParseChoice(toks[3], MUSCLES, 5) < 0) {
        return vector<string>(1, "ERR BAD_MUSCLE");
    }
    if (ParseChoice(toks[4], EQUIPS, 4) < 0) {
        return vector<string>(1, "ERR BAD_EQUIP");
    }
    if (!InRange(minutes, 5, 90) || !InRange(intensity, 1, 5)) {
        return vector<string>(1, "ERR RANGE");
    }
    if (FindExercise(st, exId) != NULL) {
        return vector<string>(1, "ERR DUP_ID");
    }
    if (ExerciseCount(st) >= MAX_EXERCISES) {
        return vector<string>(1, "ERR FULL");
    }
    Exercise record = MakeExercise(st, exId, name, toks[3], toks[4], minutes, intensity);
    st.exercises[exId] = record;
    PushUndoExercise(st, "ADD", record);
    return vector<string>(1, "OK ADD " + exId);
}

vector<string> CmdDel(Store &st, const vector<string> &toks) {
    if (toks.size() != 2) {
        return vector<string>(1, "ERR BAD_ARGS");
    }
    const string &exId = toks[1];
    if (!IsToken(exId, ID_LIMIT)) {
        return vector<string>(1, "ERR BAD_ID");
    }
    Exercise *record = FindExercise(st, exId);
    if (record == NULL) {
        return vector<string>(1, "ERR NO_EXERCISE");
    }
    if (CountReferences(st, exId) > 0) {
        return vector<string>(1, "ERR IN_USE");
    }
    Exercise copy = *record;
    st.exercises.erase(exId);
    PushUndoExercise(st, "DEL", copy);
    return vector<string>(1, "OK DEL " + exId);
}

vector<string> CmdUser(Store &st, const vector<string> &toks) {
    if (toks.size() != 6) {
        return vector<string>(1, "ERR BAD_ARGS");
    }
    const string &memberId = toks[1];
    const string &name = toks[2];
    if (!IsToken(memberId, ID_LIMIT)) {
        return vector<string>(1, "ERR BAD_ID");
    }
    if (!IsToken(name, NAME_LIMIT)) {
        return vector<string>(1, "ERR BAD_NAME");
    }
    if (ParseChoice(toks[3], GOALS, 4) < 0) {
        return vector<string>(1, "ERR BAD_GOAL");
    }
    int level = 0;
    if (!ParseInt(toks[4], &level)) {
        return vector<string>(1, "ERR BAD_NUM");
    }
    if (!InRange(level, 1, 5)) {
        return vector<string>(1, "ERR RANGE");
    }
    unsigned mask = 0;
    if (!ParseEquipList(toks[5], &mask)) {
        return vector<string>(1, "ERR BAD_EQUIP");
    }
    if (FindMember(st, memberId) != NULL) {
        return vector<string>(1, "ERR DUP_ID");
    }
    if (MemberCount(st) >= MAX_MEMBERS) {
        return vector<string>(1, "ERR FULL");
    }
    Member record = MakeMember(st, memberId, name, toks[3], level, mask);
    st.members[memberId] = record;
    PushUndoMember(st, "USER", record, 0, false);
    return vector<string>(1, "OK USER " + memberId);
}

vector<string> CmdAvail(Store &st, const vector<string> &toks) {
    if (toks.size() != 3) {
        return vector<string>(1, "ERR BAD_ARGS");
    }
    const string &memberId = toks[1];
    if (!IsToken(memberId, ID_LIMIT)) {
        return vector<string>(1, "ERR BAD_ID");
    }
    int minutes = 0;
    if (!ParseInt(toks[2], &minutes)) {
        return vector<string>(1, "ERR BAD_NUM");
    }
    if (!InRange(minutes, 5, 240)) {
        return vector<string>(1, "ERR RANGE");
    }
    Member *member = FindMember(st, memberId);
    if (member == NULL) {
        return vector<string>(1, "ERR NO_MEMBER");
    }
    int oldBudget = member->budget;
    bool oldHas = member->hasBudget;
    member->budget = minutes;
    member->hasBudget = true;
    Member copy = *member;
    PushUndoMember(st, "AVAIL", copy, oldBudget, oldHas);
    return vector<string>(1, "OK AVAIL " + memberId + " " + to_string(minutes));
}

vector<string> CmdLog(Store &st, const vector<string> &toks) {
    if (toks.size() != 5) {
        return vector<string>(1, "ERR BAD_ARGS");
    }
    const string &memberId = toks[1];
    const string &exId = toks[2];
    if (!IsToken(memberId, ID_LIMIT) || !IsToken(exId, ID_LIMIT)) {
        return vector<string>(1, "ERR BAD_ID");
    }
    int minutes = 0;
    int rpe = 0;
    if (!ParseInt(toks[3], &minutes) || !ParseInt(toks[4], &rpe)) {
        return vector<string>(1, "ERR BAD_NUM");
    }
    if (!InRange(minutes, 1, 180) || !InRange(rpe, 1, 10)) {
        return vector<string>(1, "ERR RANGE");
    }
    if (FindMember(st, memberId) == NULL) {
        return vector<string>(1, "ERR NO_MEMBER");
    }
    if (FindExercise(st, exId) == NULL) {
        return vector<string>(1, "ERR NO_EXERCISE");
    }
    if (static_cast<int>(st.sessions.size()) >= MAX_SESSIONS) {
        return vector<string>(1, "ERR FULL");
    }
    Session session;
    session.member = memberId;
    session.exercise = exId;
    session.minutes = minutes;
    session.rpe = rpe;
    session.index = static_cast<int>(st.sessions.size());
    st.sessions.push_back(session);
    PushUndoSession(st, "LOG", session);
    return vector<string>(1, "OK LOG " + memberId + " " + exId);
}
