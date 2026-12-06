#include "app.hpp"

using namespace std;

void InitStore(Store &st) {
    st.exercises.clear();
    st.members.clear();
    st.sessions.clear();
    st.undo.clear();
    st.sequence = 0;
}

Exercise MakeExercise(Store &st, const string &id, const string &name,
                      const string &muscle, const string &equip,
                      int minutes, int intensity) {
    Exercise record;
    st.sequence += 1;
    record.id = id;
    record.name = name;
    record.muscle = muscle;
    record.equip = equip;
    record.minutes = minutes;
    record.intensity = intensity;
    record.seq = st.sequence;
    return record;
}

Member MakeMember(Store &st, const string &id, const string &name,
                  const string &goal, int level, unsigned equipMask) {
    Member record;
    st.sequence += 1;
    record.id = id;
    record.name = name;
    record.goal = goal;
    record.level = level;
    record.equipMask = equipMask;
    record.budget = 0;
    record.hasBudget = false;
    record.seq = st.sequence;
    return record;
}

Exercise *FindExercise(Store &st, const string &id) {
    map<string, Exercise>::iterator it = st.exercises.find(id);
    if (it == st.exercises.end()) {
        return NULL;
    }
    return &it->second;
}

Member *FindMember(Store &st, const string &id) {
    map<string, Member>::iterator it = st.members.find(id);
    if (it == st.members.end()) {
        return NULL;
    }
    return &it->second;
}

int CountReferences(const Store &st, const string &exId) {
    int total = 0;
    for (size_t i = 0; i < st.sessions.size(); i += 1) {
        if (st.sessions[i].exercise == exId) {
            total += 1;
        }
    }
    return total;
}

vector<Session> SessionsFor(const Store &st, const string &memberId) {
    vector<Session> out;
    for (size_t i = 0; i < st.sessions.size(); i += 1) {
        if (st.sessions[i].member == memberId) {
            out.push_back(st.sessions[i]);
        }
    }
    return out;
}

int ExerciseCount(const Store &st) {
    return static_cast<int>(st.exercises.size());
}

int MemberCount(const Store &st) {
    return static_cast<int>(st.members.size());
}
