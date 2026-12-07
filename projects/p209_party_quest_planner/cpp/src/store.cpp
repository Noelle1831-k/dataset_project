#include "app.hpp"

using namespace std;

const char *ROLES[4] = {"TANK", "HEAL", "DPS", "SCOUT"};

State::State() {
    reset();
}

void State::reset() {
    tick = 0;
    alerts = 0;
    members.clear();
    quests.clear();
}

int teamPower(const State &state, const Quest &quest) {
    int total = 0;
    for (size_t i = 0; i < quest.team.size(); i += 1) {
        map<int, Member>::const_iterator it = state.members.find(quest.team[i]);
        if (it != state.members.end()) {
            total += it->second.power;
        }
    }
    return total;
}

int roleCoverage(const State &state, const Quest &quest) {
    int covered = 0;
    bool seen[4] = {false, false, false, false};
    for (size_t i = 0; i < quest.team.size(); i += 1) {
        map<int, Member>::const_iterator it = state.members.find(quest.team[i]);
        if (it == state.members.end()) {
            continue;
        }
        for (int r = 0; r < 4; r += 1) {
            if (!seen[r] && it->second.role == ROLES[r]) {
                seen[r] = true;
                covered += 1;
            }
        }
    }
    return covered;
}

void releaseTeam(State &state, Quest &quest) {
    for (size_t i = 0; i < quest.team.size(); i += 1) {
        map<int, Member>::iterator it = state.members.find(quest.team[i]);
        if (it != state.members.end()) {
            it->second.quest = 0;
        }
    }
}
