#include "app.hpp"

namespace app {

std::string cmdTier(Game &game, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return ERR_ARGS;
    }
    long long value = 0;
    if (!requireRange(args[0], 1, 9, value)) {
        return ERR_NUM;
    }
    if (static_cast<int>(game.tiers.size()) >= MAX_TIERS) {
        return ERR_CAP;
    }
    pushFrame(hist, game);
    int count = addTier(game, static_cast<int>(value));
    return "OK TIER " + std::to_string(value) + " " + std::to_string(count);
}

std::string cmdAdd(Game &game, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return ERR_ARGS;
    }
    long long pid = 0;
    if (!requireRange(args[0], 1, 100000, pid)) {
        return ERR_NUM;
    }
    std::string name;
    if (!parseName(args[1], name)) {
        return ERR_ARGS;
    }
    if (hasPlayer(game, static_cast<int>(pid))) {
        return ERR_DUP;
    }
    if (!capacityOk(game)) {
        return ERR_CAP;
    }
    pushFrame(hist, game);
    addPlayer(game, static_cast<int>(pid), name);
    return "OK ADD " + std::to_string(pid) + " " + name;
}

std::string cmdRoll(Game &game, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return ERR_ARGS;
    }
    long long pid = 0;
    if (!requireRange(args[0], 1, 100000, pid)) {
        return ERR_NUM;
    }
    Player *player = getPlayer(game, static_cast<int>(pid));
    if (player == NULL) {
        return ERR_NOT_FOUND;
    }
    pushFrame(hist, game);
    int d1 = nextDie(game);
    int d2 = nextDie(game);
    long long gain = static_cast<long long>(d1 + d2) + tierSum(game);
    player = getPlayer(game, static_cast<int>(pid));
    player->score += gain;
    player->rolls += 1;
    player->tokens += static_cast<long long>(game.tiers.size());
    RollRecord record;
    record.pid = static_cast<int>(pid);
    record.d1 = d1;
    record.d2 = d2;
    record.gain = gain;
    recordRoll(game, record);
    return "OK ROLL " + std::to_string(pid) + " " + std::to_string(d1) + " " +
           std::to_string(d2) + " " + std::to_string(gain);
}

std::string cmdStep(Game &game, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return ERR_ARGS;
    }
    long long pid = 0;
    long long spent = 0;
    if (!requireRange(args[0], 1, 100000, pid) || !requireRange(args[1], 1, 1000, spent)) {
        return ERR_NUM;
    }
    Player *player = getPlayer(game, static_cast<int>(pid));
    if (player == NULL) {
        return ERR_NOT_FOUND;
    }
    if (game.tiers.empty()) {
        return ERR_NOTOWER;
    }
    if (player->tokens < spent) {
        return ERR_FUNDS;
    }
    pushFrame(hist, game);
    long long gain = spent / 100 + static_cast<long long>(game.tiers.size());
    player = getPlayer(game, static_cast<int>(pid));
    player->tokens -= spent;
    player->score += gain;
    player->rolls += 1;
    return "OK STEP " + std::to_string(pid) + " " + std::to_string(spent) + " " +
           std::to_string(gain) + " " + std::to_string(player->score);
}

long long totalScore(const std::vector<Player> &players) {
    long long total = 0;
    for (size_t i = 0; i < players.size(); i += 1) {
        total += players[i].score;
    }
    return total;
}

}  // namespace app
