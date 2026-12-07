#include "app.hpp"

namespace app {

bool hasPlayer(const Game &game, int pid) {
    return game.index.find(pid) != game.index.end();
}

Player *getPlayer(Game &game, int pid) {
    std::map<int, int>::iterator it = game.index.find(pid);
    if (it == game.index.end()) {
        return NULL;
    }
    int pos = it->second;
    if (pos < 0 || pos >= static_cast<int>(game.players.size())) {
        return NULL;
    }
    return &game.players[static_cast<size_t>(pos)];
}

Player *addPlayer(Game &game, int pid, const std::string &name) {
    Player player;
    player.pid = pid;
    player.name = name;
    player.tokens = 0;
    player.score = 0;
    player.rolls = 0;
    game.players.push_back(player);
    int pos = static_cast<int>(game.players.size()) - 1;
    game.index[pid] = pos;
    return &game.players[static_cast<size_t>(pos)];
}

int addTier(Game &game, int value) {
    game.tiers.push_back(value);
    return static_cast<int>(game.tiers.size());
}

long long tierSum(const Game &game) {
    long long total = 0;
    for (size_t i = 0; i < game.tiers.size(); i += 1) {
        total += game.tiers[i];
    }
    return total;
}

bool capacityOk(const Game &game) {
    return static_cast<int>(game.players.size()) < MAX_PLAYERS;
}

int recordRoll(Game &game, const RollRecord &record) {
    game.rolls.push_back(record);
    return static_cast<int>(game.rolls.size());
}

int nextDie(Game &game) {
    const long long mult = 1103515245LL;
    const long long inc = 12345LL;
    const long long mod = 2147483648LL;
    game.seed = (game.seed * mult + inc) % mod;
    return 1 + static_cast<int>(game.seed % 6);
}

Game snapshot(const Game &game) {
    Game state = game;
    return state;
}

void restore(Game &game, const Game &state) {
    game.seed = state.seed;
    game.tiers = state.tiers;
    game.players = state.players;
    game.rolls = state.rolls;
    game.index.clear();
    for (size_t i = 0; i < game.players.size(); i += 1) {
        game.index[game.players[i].pid] = static_cast<int>(i);
    }
}

}  // namespace app
