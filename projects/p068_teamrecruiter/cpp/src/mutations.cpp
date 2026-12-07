#include "app.hpp"

using namespace std;

vector<string> handleInit(State &state, const vector<string> &parts) {
    if (!hasArity(parts, 3)) {
        return failure("BAD_ARGS");
    }
    long long budget = 0;
    long long cap = 0;
    if (!parseNonNeg(parts[1], budget) || !parsePositive(parts[2], cap)) {
        return failure("BAD_NUM");
    }
    if (cap > 1000) {
        return failure("BAD_RANGE");
    }
    stateReset(state, budget, cap);
    return {"OK"};
}

vector<string> handleAdd(State &state, const vector<string> &parts) {
    if (!state.initialized) {
        return failure("NO_INIT");
    }
    if (!hasArity(parts, 7)) {
        return failure("BAD_ARGS");
    }
    if (!tokenOk(parts[1]) || !tokenOk(parts[2]) || !tokenOk(parts[3])) {
        return failure("BAD_ARGS");
    }
    long long skill = 0;
    long long potential = 0;
    long long cost = 0;
    if (!parseNonNeg(parts[4], skill) || !parseNonNeg(parts[5], potential) ||
        !parseNonNeg(parts[6], cost)) {
        return failure("BAD_NUM");
    }
    if (skill > potential || potential > 100) {
        return failure("BAD_RANGE");
    }
    if (findPlayer(state, parts[1]) != nullptr) {
        return failure("DUP_ID");
    }
    if (static_cast<int>(state.players.size()) >= MAX_POOL) {
        return failure("POOL_FULL");
    }
    Player player;
    player.id = parts[1];
    player.name = parts[2];
    player.role = parts[3];
    player.skill = skill;
    player.potential = potential;
    player.cost = cost;
    addPlayer(state, player);
    recordAction(state, "ADD", player, state.budget, player.skill);
    return {"OK " + parts[1]};
}

vector<string> handleSign(State &state, const vector<string> &parts) {
    if (!state.initialized) {
        return failure("NO_INIT");
    }
    if (!hasArity(parts, 2)) {
        return failure("BAD_ARGS");
    }
    Player *player = findPlayer(state, parts[1]);
    if (player == nullptr) {
        return failure("NOT_FOUND");
    }
    if (player->signedFlag) {
        return failure("ALREADY_SIGNED");
    }
    if (rosterCount(state) >= static_cast<int>(state.cap)) {
        return failure("CAP_FULL");
    }
    if (state.budget < player->cost) {
        return failure("NO_BUDGET");
    }
    Player snapshot = clonePlayer(*player);
    long long previousBudget = state.budget;
    player->signedFlag = true;
    state.budget -= player->cost;
    recordAction(state, "SIGN", snapshot, previousBudget, snapshot.skill);
    return {"OK " + to_string(state.budget) + " " + to_string(rosterCount(state))};
}

vector<string> handleRelease(State &state, const vector<string> &parts) {
    if (!state.initialized) {
        return failure("NO_INIT");
    }
    if (!hasArity(parts, 2)) {
        return failure("BAD_ARGS");
    }
    Player *player = findPlayer(state, parts[1]);
    if (player == nullptr) {
        return failure("NOT_FOUND");
    }
    if (!player->signedFlag) {
        return failure("NOT_SIGNED");
    }
    int index = findPlayerIndex(state, player->id);
    Player snapshot = clonePlayer(*player);
    long long previousBudget = state.budget;
    long long refund = player->cost / 2;
    removeAt(state, index);
    state.budget += refund;
    recordAction(state, "RELEASE", snapshot, previousBudget, snapshot.skill);
    return {"OK " + to_string(refund) + " " + to_string(state.budget)};
}

vector<string> handleTrain(State &state, const vector<string> &parts) {
    if (!state.initialized) {
        return failure("NO_INIT");
    }
    if (!hasArity(parts, 3)) {
        return failure("BAD_ARGS");
    }
    long long delta = 0;
    if (!parsePositive(parts[2], delta) || delta > 10) {
        return failure("BAD_NUM");
    }
    Player *player = findPlayer(state, parts[1]);
    if (player == nullptr) {
        return failure("NOT_FOUND");
    }
    if (!player->signedFlag) {
        return failure("NOT_SIGNED");
    }
    if (player->skill + delta > player->potential) {
        return failure("BAD_RANGE");
    }
    long long trainCost = delta * 3;
    if (state.budget < trainCost) {
        return failure("NO_BUDGET");
    }
    Player snapshot = clonePlayer(*player);
    long long previousBudget = state.budget;
    player->skill += delta;
    state.budget -= trainCost;
    recordAction(state, "TRAIN", snapshot, previousBudget, snapshot.skill);
    return {"OK " + to_string(player->skill) + " " + to_string(state.budget)};
}
