#include "app.hpp"

using namespace std;

vector<string> cmdMember(State &state, History &hist,
                         const vector<string> &tokens) {
    if (tokens.size() != 5) {
        return vector<string>{"ERR SYNTAX"};
    }
    long midValue = 0;
    long powerValue = 0;
    if (!parseInteger(tokens[1], midValue) ||
        !parseInteger(tokens[4], powerValue)) {
        return vector<string>{"ERR ARG"};
    }
    if (!inRange(midValue, 1, MAX_ID)) {
        return vector<string>{"ERR RANGE"};
    }
    if (!inRange(powerValue, 1, MAX_POWER)) {
        return vector<string>{"ERR RANGE"};
    }
    int role = roleIndex(tokens[3]);
    if (!validName(tokens[2]) || role < 0) {
        return vector<string>{"ERR ARG"};
    }
    int mid = (int)midValue;
    if (state.members.find(mid) != state.members.end()) {
        return vector<string>{"ERR EXISTS"};
    }
    if ((int)state.members.size() >= MAX_MEMBERS) {
        return vector<string>{"ERR CAPACITY"};
    }
    hist.push(state);
    Member member;
    member.id = mid;
    member.name = tokens[2];
    member.role = ROLES[role];
    member.power = (int)powerValue;
    member.quest = 0;
    state.members[mid] = member;
    return vector<string>{"OK MEMBER " + to_string(mid)};
}

vector<string> cmdQuest(State &state, History &hist,
                        const vector<string> &tokens) {
    if (tokens.size() != 6) {
        return vector<string>{"ERR SYNTAX"};
    }
    long qidValue = 0;
    long diffValue = 0;
    long deadlineValue = 0;
    if (!parseInteger(tokens[1], qidValue) ||
        !parseInteger(tokens[3], diffValue) ||
        !parseInteger(tokens[4], deadlineValue)) {
        return vector<string>{"ERR ARG"};
    }
    if (!inRange(qidValue, 1, MAX_ID)) {
        return vector<string>{"ERR RANGE"};
    }
    if (!inRange(diffValue, 1, MAX_DIFFICULTY)) {
        return vector<string>{"ERR RANGE"};
    }
    if (!inRange(deadlineValue, 1, MAX_DEADLINE)) {
        return vector<string>{"ERR RANGE"};
    }
    if (!validName(tokens[2]) || !validTag(tokens[5])) {
        return vector<string>{"ERR ARG"};
    }
    int qid = (int)qidValue;
    if (state.quests.find(qid) != state.quests.end()) {
        return vector<string>{"ERR EXISTS"};
    }
    if ((int)state.quests.size() >= MAX_QUESTS) {
        return vector<string>{"ERR CAPACITY"};
    }
    hist.push(state);
    Quest quest;
    quest.id = qid;
    quest.name = tokens[2];
    quest.diff = (int)diffValue;
    quest.deadline = (int)deadlineValue;
    quest.tag = tokens[5];
    quest.status = OPEN_STATUS;
    quest.work = 0;
    quest.team.clear();
    quest.warned = false;
    quest.doneTick = 0;
    state.quests[qid] = quest;
    return vector<string>{"OK QUEST " + to_string(qid)};
}

vector<string> cmdAssign(State &state, History &hist,
                         const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return vector<string>{"ERR SYNTAX"};
    }
    long qidValue = 0;
    long midValue = 0;
    if (!parseInteger(tokens[1], qidValue) ||
        !parseInteger(tokens[2], midValue)) {
        return vector<string>{"ERR ARG"};
    }
    int qid = (int)qidValue;
    int mid = (int)midValue;
    if (state.quests.find(qid) == state.quests.end() ||
        state.members.find(mid) == state.members.end()) {
        return vector<string>{"ERR NOTFOUND"};
    }
    Quest &quest = state.quests[qid];
    Member &member = state.members[mid];
    if (quest.status != OPEN_STATUS) {
        return vector<string>{"ERR STATE"};
    }
    if (member.quest == qid) {
        return vector<string>{"ERR EXISTS"};
    }
    if (member.quest != 0) {
        return vector<string>{"ERR CONFLICT"};
    }
    if ((int)quest.team.size() >= MAX_TEAM) {
        return vector<string>{"ERR CAPACITY"};
    }
    hist.push(state);
    quest.team.push_back(mid);
    member.quest = qid;
    return vector<string>{"OK ASSIGN " + to_string(qid) + " " + to_string(mid) +
                          " " + to_string((int)quest.team.size())};
}

vector<string> cmdTick(State &state, History &hist,
                       const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return vector<string>{"ERR SYNTAX"};
    }
    long ticksValue = 0;
    if (!parseInteger(tokens[1], ticksValue)) {
        return vector<string>{"ERR ARG"};
    }
    if (!inRange(ticksValue, 1, MAX_TICKS)) {
        return vector<string>{"ERR RANGE"};
    }
    int ticks = (int)ticksValue;
    hist.push(state);
    int completed = 0;
    int overdue = 0;
    for (int step = 0; step < ticks; step += 1) {
        state.tick += 1;
        for (auto &entry : state.quests) {
            Quest &quest = entry.second;
            if (quest.status != OPEN_STATUS) {
                continue;
            }
            int power = teamPower(state, quest);
            if (power > 0) {
                quest.work += power;
            }
            if (quest.work >= quest.diff * 200) {
                quest.status = DONE_STATUS;
                quest.doneTick = state.tick;
                releaseTeam(state, quest);
                completed += 1;
                continue;
            }
            if (state.tick > quest.deadline) {
                quest.status = OVERDUE_STATUS;
                releaseTeam(state, quest);
                overdue += 1;
                continue;
            }
            if (!quest.warned && quest.deadline - state.tick <= 3) {
                quest.warned = true;
                state.alerts += 1;
            }
        }
    }
    return vector<string>{"TICK " + to_string(ticks) + " NOW " +
                          to_string(state.tick) + " DONE " + to_string(completed) +
                          " OVERDUE " + to_string(overdue) + " ALERTS " +
                          to_string(state.alerts)};
}
