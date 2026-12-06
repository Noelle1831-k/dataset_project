#include "app.hpp"

using namespace std;

vector<string> MemberReport(const Store &st, const Member &member) {
    vector<Session> sessions = SessionsFor(st, member.id);
    int count = static_cast<int>(sessions.size());
    int minutes = 0;
    int load = 0;
    int rpeSum = 0;
    map<string, int> tally;
    for (size_t i = 0; i < sessions.size(); i += 1) {
        minutes += sessions[i].minutes;
        load += sessions[i].minutes * sessions[i].rpe;
        rpeSum += sessions[i].rpe;
        string muscle = MuscleOf(st, sessions[i].exercise);
        if (muscle.empty()) {
            continue;
        }
        tally[muscle] += 1;
    }
    int avgCenti = 0;
    if (count > 0) {
        avgCenti = (rpeSum * 100) / count;
    }
    int unique = DistinctExercises(sessions);
    string bestMuscle = "NONE";
    int bestCount = 0;
    for (map<string, int>::iterator it = tally.begin(); it != tally.end(); ++it) {
        if (it->second > bestCount) {
            bestMuscle = it->first;
            bestCount = it->second;
        }
    }
    vector<string> lines;
    lines.push_back("STATS " + member.id + " SESSIONS " + to_string(count));
    lines.push_back("STATS " + member.id + " MINUTES " + to_string(minutes));
    lines.push_back("STATS " + member.id + " LOAD " + to_string(load));
    lines.push_back("STATS " + member.id + " AVG_RPE_CENTI " + to_string(avgCenti));
    lines.push_back("STATS " + member.id + " UNIQUE " + to_string(unique));
    lines.push_back("STATS " + member.id + " TOP " + bestMuscle + " " + to_string(bestCount));
    return lines;
}

vector<string> GlobalReport(const Store &st) {
    int minutes = 0;
    for (size_t i = 0; i < st.sessions.size(); i += 1) {
        minutes += st.sessions[i].minutes;
    }
    vector<string> lines;
    lines.push_back("STATS * EXERCISES " + to_string(ExerciseCount(st)));
    lines.push_back("STATS * MEMBERS " + to_string(MemberCount(st)));
    lines.push_back("STATS * SESSIONS " + to_string(st.sessions.size()));
    lines.push_back("STATS * MINUTES " + to_string(minutes));
    return lines;
}

vector<string> CmdStats(Store &st, const vector<string> &toks) {
    if (toks.size() != 2) {
        return vector<string>(1, "ERR BAD_ARGS");
    }
    const string &target = toks[1];
    if (target == "*") {
        return GlobalReport(st);
    }
    if (!IsToken(target, ID_LIMIT)) {
        return vector<string>(1, "ERR BAD_ID");
    }
    Member *member = FindMember(st, target);
    if (member == NULL) {
        return vector<string>(1, "ERR NO_MEMBER");
    }
    return MemberReport(st, *member);
}
