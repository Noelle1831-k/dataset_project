#include "app.hpp"

using namespace std;

const int REFUND_NUM = 2;
const int REFUND_DEN = 5;
const int REWARD_WIN = 50;
const int REWARD_DRAW = 20;
const int REWARD_LOSS = 5;

vector<string> cmdScout(State &state, const vector<string> &args) {
    if (args.size() < 4 || args.size() > 5) {
        return {"ERR SYNTAX"};
    }
    int aid = 0;
    if (!parseBounded(args[0], 1, 9999, aid)) {
        return {"ERR RANGE"};
    }
    if (!isRole(args[1])) {
        return {"ERR ROLE"};
    }
    int cost = 0;
    int skill = 0;
    if (!parseBounded(args[2], 0, 10000, cost) ||
        !parseBounded(args[3], 0, MAX_SKILL, skill)) {
        return {"ERR RANGE"};
    }
    string name = "P" + to_string(aid);
    if (args.size() == 5) {
        name = args[4];
        if (!isName(name)) {
            return {"ERR SYNTAX"};
        }
    }
    if (findAthlete(state, aid) != NULL) {
        return {"ERR DUP_ID"};
    }
    if (rosterCount(state) >= CAPACITY) {
        return {"ERR CAPACITY"};
    }
    if (cost > state.budget) {
        return {"ERR BUDGET"};
    }
    historyBegin(state, "SCOUT", to_string(aid));
    state.budget -= cost;
    addAthlete(state, makeAthlete(aid, name, args[1], cost, skill));
    state.tick += 1;
    historyCommit(state);
    return {"OK SCOUT " + to_string(aid) + " budget=" + to_string(state.budget)};
}

int trainGain(int skill) {
    return 1 + (MAX_SKILL - skill) / 25;
}

vector<string> cmdTrain(State &state, const vector<string> &args) {
    if (args.size() != 2) {
        return {"ERR SYNTAX"};
    }
    int aid = 0;
    int units = 0;
    if (!parseBounded(args[0], 1, 9999, aid) ||
        !parseBounded(args[1], 1, MAX_UNITS, units)) {
        return {"ERR RANGE"};
    }
    Athlete *athlete = findAthlete(state, aid);
    if (athlete == NULL) {
        return {"ERR NO_ID"};
    }
    int fee = units * TRAIN_FEE;
    if (fee > state.budget) {
        return {"ERR BUDGET"};
    }
    historyBegin(state, "TRAIN", to_string(aid));
    state.budget -= fee;
    int done = 0;
    while (done < units && athlete->skill < MAX_SKILL) {
        athlete->skill = clampInt(athlete->skill + trainGain(athlete->skill),
                                  0, MAX_SKILL);
        done += 1;
    }
    state.tick += 1;
    historyCommit(state);
    return {"OK TRAIN " + to_string(aid) + " skill=" + to_string(athlete->skill) +
            " cost=" + to_string(fee)};
}

vector<string> cmdCut(State &state, const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    int aid = 0;
    if (!parseBounded(args[0], 1, 9999, aid)) {
        return {"ERR RANGE"};
    }
    Athlete *athlete = findAthlete(state, aid);
    if (athlete == NULL) {
        return {"ERR NO_ID"};
    }
    int refund = (athlete->cost * REFUND_NUM) / REFUND_DEN;
    historyBegin(state, "CUT", to_string(aid));
    removeAthlete(state, aid);
    state.budget += refund;
    state.tick += 1;
    historyCommit(state);
    return {"OK CUT " + to_string(aid) + " refund=" + to_string(refund)};
}

vector<string> cmdMatch(State &state, const vector<string> &args) {
    if (args.size() != 2) {
        return {"ERR SYNTAX"};
    }
    int power = 0;
    int defense = 0;
    if (!parseBounded(args[0], 1, 100, power) ||
        !parseBounded(args[1], 1, 100, defense)) {
        return {"ERR RANGE"};
    }
    if (state.roster.empty()) {
        return {"ERR EMPTY"};
    }
    int atk = attackRating(state);
    int dfn = defenseRating(state);
    historyBegin(state, "MATCH", to_string(power) + "/" + to_string(defense));
    state.tick += 1;
    int ours = (atk * 3) / (defense + 60);
    int theirs = (power * 3) / (dfn + 60);
    string result = "LOSS";
    int points = 0;
    int reward = REWARD_LOSS;
    if (ours > theirs) {
        result = "WIN";
        points = 3;
        reward = REWARD_WIN;
    } else if (ours == theirs) {
        result = "DRAW";
        points = 1;
        reward = REWARD_DRAW;
    }
    state.budget += reward;
    MatchEntry entry;
    entry.tick = state.tick;
    entry.power = power;
    entry.defense = defense;
    entry.ours = ours;
    entry.theirs = theirs;
    entry.result = result;
    entry.points = points;
    state.matches.push_back(entry);
    for (size_t index = 0; index < state.roster.size(); index += 1) {
        state.roster[index].matches += 1;
    }
    historyCommit(state);
    return {"OK MATCH ours=" + to_string(ours) + " theirs=" + to_string(theirs) +
            " result=" + result + " points=" + to_string(points) +
            " budget=" + to_string(state.budget)};
}
