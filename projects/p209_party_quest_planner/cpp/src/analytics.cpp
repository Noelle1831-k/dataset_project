#include "app.hpp"

using namespace std;

static int countAssigned(const State &state) {
    int assigned = 0;
    for (auto &entry : state.members) {
        if (entry.second.quest != 0) {
            assigned += 1;
        }
    }
    return assigned;
}

static int countStatus(const State &state, const string &status) {
    int total = 0;
    for (auto &entry : state.quests) {
        if (entry.second.status == status) {
            total += 1;
        }
    }
    return total;
}

vector<string> cmdStats(State &state, History &hist,
                        const vector<string> &tokens) {
    (void)hist;
    if (tokens.size() != 1) {
        return vector<string>{"ERR SYNTAX"};
    }
    int memberCount = (int)state.members.size();
    int assigned = countAssigned(state);
    int questCount = (int)state.quests.size();
    int openCount = countStatus(state, OPEN_STATUS);
    int doneCount = countStatus(state, DONE_STATUS);
    int overdueCount = countStatus(state, OVERDUE_STATUS);
    int workTotal = 0;
    for (auto &entry : state.quests) {
        workTotal += entry.second.work;
    }
    int scoreTotal = 0;
    for (auto &entry : state.quests) {
        if (entry.second.status == OPEN_STATUS) {
            scoreTotal += evalQuest(state, entry.second).score;
        }
    }
    int avgScore = 0;
    if (openCount > 0) {
        avgScore = scoreTotal / openCount;
    }
    int powerTotal = 0;
    for (auto &entry : state.members) {
        powerTotal += entry.second.power;
    }
    int avgPower = 0;
    if (memberCount > 0) {
        avgPower = powerTotal / memberCount;
    }
    return vector<string>{"STATS MEMBERS " + to_string(memberCount) +
                          " ASSIGNED " + to_string(assigned) + " QUESTS " +
                          to_string(questCount) + " OPEN " + to_string(openCount) +
                          " DONE " + to_string(doneCount) + " OVERDUE " +
                          to_string(overdueCount) + " WORK " + to_string(workTotal) +
                          " ALERTS " + to_string(state.alerts) + " AVGSCORE " +
                          to_string(avgScore) + " AVGPOW " + to_string(avgPower)};
}
