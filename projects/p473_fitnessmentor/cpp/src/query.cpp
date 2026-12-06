#include "app.hpp"

using namespace std;

bool Compatible(const Member &member, const Exercise &exercise) {
    if (exercise.equip == "none") {
        return true;
    }
    int idx = ParseChoice(exercise.equip, EQUIPS, 4);
    if (idx < 0) {
        return false;
    }
    unsigned bit = 1u << idx;
    return (member.equipMask & bit) != 0;
}

vector<Exercise> CollectEligible(const Store &st, const Member &member) {
    vector<Exercise> pool;
    for (map<string, Exercise>::const_iterator it = st.exercises.begin();
         it != st.exercises.end(); ++it) {
        if (!Compatible(member, it->second)) {
            continue;
        }
        pool.push_back(it->second);
    }
    return pool;
}

string MuscleOf(const Store &st, const string &exId) {
    map<string, Exercise>::const_iterator it = st.exercises.find(exId);
    if (it == st.exercises.end()) {
        return "";
    }
    return it->second.muscle;
}

int DistinctExercises(const vector<Session> &sessions) {
    map<string, int> seen;
    int total = 0;
    for (size_t i = 0; i < sessions.size(); i += 1) {
        if (seen.count(sessions[i].exercise) == 0) {
            seen[sessions[i].exercise] = 1;
            total += 1;
        }
    }
    return total;
}
