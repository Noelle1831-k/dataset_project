#include "app.hpp"

int meanDanger(const GameState &state) {
    if (state.n < 1) {
        return 0;
    }
    return dangerSum(state) / state.n;
}

int clearedPercent(const GameState &state) {
    if (state.n < 1) {
        return 0;
    }
    return countCleared(state) * 100 / state.n;
}

vector<string> cmdStats(const GameState &state, const vector<string> &args) {
    vector<string> out;
    if (!arityOk(args, 0)) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (state.n < 1) {
        out.push_back("ERR STATE");
        return out;
    }
    int mean = meanDanger(state);
    int median = medianDanger(state);
    int top = topHeroId(state);
    int alive = aliveCount(state);
    int cleared = countCleared(state);
    int hpTotal = livingHp(state);
    int density = clearedPercent(state);
    out.push_back("STATS chambers=" + to_string(state.n) + " cleared=" + to_string(cleared) +
                  " loot=" + to_string(state.lootTotal) + " alive=" + to_string(alive) +
                  " mean=" + to_string(mean) + " median=" + to_string(median) +
                  " top=" + to_string(top) + " hp=" + to_string(hpTotal) +
                  " density=" + to_string(density));
    return out;
}
