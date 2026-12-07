#include "app.hpp"

int provinceScore(const Province &province) {
    int bonus = province.owner == 'P' ? 30 : 0;
    return 20 * province.value + 3 * province.garrison +
           4 * province.fort + bonus;
}

char ownerName(const std::string &token) {
    std::string upper = upperCopy(token);
    if (upper == "P" || upper == "PLAYER") {
        return 'P';
    }
    if (upper == "E" || upper == "ENEMY") {
        return 'E';
    }
    return '\0';
}

int terrainIndex(const std::string &token) {
    std::string upper = upperCopy(token);
    for (int index = 0; index < 3; ++index) {
        if (upper == TERRAIN_NAMES[index]) {
            return index;
        }
    }
    return -1;
}

Province makeProvince(int pid) {
    Province province;
    province.pid = pid;
    province.owner = pid == 1 ? 'P' : 'E';
    province.terrain = (pid - 1) % 3;
    province.garrison = pid == 1 ? 10 : 4 + (pid * 7) % 9;
    province.fort = 0;
    province.value = 3 + (pid * 5) % 7;
    return province;
}

GameState newGame(int n) {
    GameState state;
    state.n = n;
    state.gold = 800;
    state.manpower = 400;
    state.turns = 0;
    for (int pid = 1; pid <= n; ++pid) {
        state.provinces.push_back(makeProvince(pid));
    }
    return state;
}

bool validId(const GameState &state, int pid) {
    return pid >= 1 && pid <= state.n;
}

Province *getProvince(GameState &state, int pid) {
    if (!validId(state, pid)) {
        return nullptr;
    }
    return &state.provinces[static_cast<std::size_t>(pid - 1)];
}
