#include "app.hpp"

std::vector<std::string> cmdInit(TeamState& state, const std::vector<std::string>& tokens) {
    if (!arity(tokens, 3)) {
        return {"ERR ARG"};
    }
    int budget = 0;
    int limit = 0;
    if (!parseArg(tokens[1], 0, 100000000, budget) || !parseArg(tokens[2], 1, 30, limit)) {
        return {"ERR ARG"};
    }
    newState(state, budget, limit);
    return {"OK INIT budget=" + std::to_string(budget) + " roster=" + std::to_string(limit)};
}

std::vector<std::string> cmdSign(TeamState& state, const std::vector<std::string>& tokens) {
    if (!arity(tokens, 5)) {
        return {"ERR ARG"};
    }
    const std::string& pid = tokens[1];
    std::string role;
    int skill = 0;
    int salary = 0;
    bool okRole = parseRole(tokens[2], role);
    bool okSkill = parseArg(tokens[3], 1, 99, skill);
    bool okSalary = parseArg(tokens[4], 1, 100000, salary);
    if (!validId(pid) || !okRole || !okSkill || !okSalary) {
        return {"ERR ARG"};
    }
    if (findPlayer(state, pid) != nullptr) {
        return {"ERR DUP_ID"};
    }
    if (static_cast<int>(state.players.size()) >= state.rosterLimit) {
        return {"ERR ROSTER_FULL"};
    }
    int cost = salary * 3;
    if (cost > state.budget) {
        return {"ERR BUDGET"};
    }
    historyPush(state);
    state.budget -= cost;
    state.players.push_back(makePlayer(pid, role, skill, salary));
    return {"OK SIGN " + pid + " cost=" + std::to_string(cost) +
            " budget=" + std::to_string(state.budget)};
}

std::vector<std::string> cmdTrain(TeamState& state, const std::vector<std::string>& tokens) {
    if (!arity(tokens, 3)) {
        return {"ERR ARG"};
    }
    const std::string& pid = tokens[1];
    int delta = 0;
    if (!validId(pid) || !parseArg(tokens[2], 1, 20, delta)) {
        return {"ERR ARG"};
    }
    Player* player = findPlayer(state, pid);
    if (player == nullptr) {
        return {"ERR NO_PLAYER"};
    }
    if (player->skill + delta > 99) {
        return {"ERR SKILL_MAX"};
    }
    int cost = delta * 250;
    if (cost > state.budget) {
        return {"ERR BUDGET"};
    }
    historyPush(state);
    state.budget -= cost;
    player->skill += delta;
    int raised = player->fatigue + delta * 2;
    player->fatigue = raised < 100 ? raised : 100;
    return {"OK TRAIN " + pid + " skill=" + std::to_string(player->skill) +
            " fatigue=" + std::to_string(player->fatigue) +
            " cost=" + std::to_string(cost)};
}

std::vector<std::string> cmdRelease(TeamState& state, const std::vector<std::string>& tokens) {
    if (!arity(tokens, 2)) {
        return {"ERR ARG"};
    }
    const std::string& pid = tokens[1];
    if (!validId(pid)) {
        return {"ERR ARG"};
    }
    int index = -1;
    for (std::size_t i = 0; i < state.players.size(); i += 1) {
        if (state.players[i].id == pid) {
            index = static_cast<int>(i);
            break;
        }
    }
    if (index < 0) {
        return {"ERR NO_PLAYER"};
    }
    int refund = state.players[index].salary / 2;
    historyPush(state);
    state.players.erase(state.players.begin() + index);
    state.budget += refund;
    return {"OK RELEASE " + pid + " refund=" + std::to_string(refund) +
            " budget=" + std::to_string(state.budget)};
}

std::vector<std::string> cmdMatch(TeamState& state, const std::vector<std::string>& tokens) {
    if (!arity(tokens, 2)) {
        return {"ERR ARG"};
    }
    int opponent = 0;
    if (!parseArg(tokens[1], 1, 100, opponent)) {
        return {"ERR ARG"};
    }
    if (static_cast<int>(state.players.size()) < 3) {
        return {"ERR LINEUP"};
    }
    int power = teamPower(state);
    int foe = opponent * 10;
    int diff = power - foe;
    std::string result = "loss";
    int gain = 400;
    int points = 0;
    if (diff > 0) {
        result = "win";
        gain = 4000 + diff * 5;
        points = 3;
        state.wins += 1;
    } else if (diff == 0) {
        result = "draw";
        gain = 1500;
        points = 1;
        state.draws += 1;
    } else {
        state.losses += 1;
    }
    historyPush(state);
    state.budget += gain;
    state.points += points;
    state.matches += 1;
    state.tick += 1;
    for (std::size_t i = 0; i < state.players.size(); i += 1) {
        int raised = state.players[i].fatigue + 10;
        state.players[i].fatigue = raised < 100 ? raised : 100;
    }
    return {"OK MATCH " + result + " power=" + std::to_string(power) +
            " foe=" + std::to_string(foe) + " points=" + std::to_string(state.points) +
            " budget=" + std::to_string(state.budget) +
            " tick=" + std::to_string(state.tick)};
}

std::vector<std::string> cmdUndo(TeamState& state, const std::vector<std::string>& tokens) {
    if (!arity(tokens, 1)) {
        return {"ERR ARG"};
    }
    Snapshot snap;
    if (!historyPop(state, snap)) {
        return {"ERR NO_UNDO"};
    }
    int restored = historyRestore(state, snap);
    return {"OK UNDO tick=" + std::to_string(state.tick) +
            " budget=" + std::to_string(state.budget) +
            " players=" + std::to_string(restored)};
}
