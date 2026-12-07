#include "app.hpp"

Player make_player(int pid, const std::string &name, int skill, int form,
                   int exp, const std::string &strategy) {
    Player player;
    player.pid = pid;
    player.name = name;
    player.skill = skill;
    player.form = form;
    player.exp = exp;
    player.strategy = strategy;
    player.games = 0;
    player.residual = 0;
    player.actual_sum = 0;
    return player;
}

Store new_store() {
    Store store;
    store.capacity = 0;
    store.initialized = false;
    store.players.clear();
    return store;
}

void reset_store(Store &store, int capacity) {
    store.capacity = capacity;
    store.initialized = true;
    store.players.clear();
}

int find_index(const Store &store, int pid) {
    for (size_t index = 0; index < store.players.size(); ++index) {
        if (store.players[index].pid == pid) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

Player *find_player(Store &store, int pid) {
    int index = find_index(store, pid);
    if (index < 0) {
        return nullptr;
    }
    return &store.players[static_cast<size_t>(index)];
}

bool has_player(const Store &store, int pid) {
    return find_index(store, pid) >= 0;
}

bool ensure_capacity(const Store &store) {
    return static_cast<int>(store.players.size()) < store.capacity;
}

Player snapshot_player(const Player &player) {
    return player;
}

void restore_player(Store &store, int index, const Player &snapshot) {
    store.players[static_cast<size_t>(index)] = snapshot;
}

bool remove_player(Store &store, int pid) {
    int index = find_index(store, pid);
    if (index < 0) {
        return false;
    }
    store.players.erase(store.players.begin() + index);
    return true;
}

int total_games(const Store &store) {
    int total = 0;
    for (size_t index = 0; index < store.players.size(); ++index) {
        total += store.players[index].games;
    }
    return total;
}

int total_actual(const Store &store) {
    int total = 0;
    for (size_t index = 0; index < store.players.size(); ++index) {
        total += store.players[index].actual_sum;
    }
    return total;
}

int player_count(const Store &store) {
    return static_cast<int>(store.players.size());
}
