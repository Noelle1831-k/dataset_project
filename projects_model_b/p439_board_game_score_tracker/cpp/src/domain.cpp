#include "common.hpp"

using namespace std;

namespace engine {

Player make_player(i64 pid, const string& name, const string& game) {
    Player player;
    player.pid = pid;
    player.name = name;
    player.game = game;
    player.score = MIN_SCORE;
    player.plays = 0;
    return player;
}

i64 clamp_score(i64 value) {
    if (value < MIN_SCORE) {
        return MIN_SCORE;
    }
    if (value > MAX_SCORE) {
        return MAX_SCORE;
    }
    return value;
}

void apply_delta(Player& player, i64 delta, i64& clamped, i64& alert) {
    i64 before = player.score;
    i64 raw = before + delta;
    i64 after = clamp_score(raw);
    clamped = after == raw ? 0 : 1;
    player.score = after;
    player.plays += 1;
    alert = (before < ALERT_SCORE && after >= ALERT_SCORE) ? 1 : 0;
}

bool valid_player(const Player& player) {
    if (player.pid < MIN_ID || player.pid > MAX_ID) {
        return false;
    }
    if (player.name.empty() || player.game.empty()) {
        return false;
    }
    if (player.score < MIN_SCORE || player.score > MAX_SCORE) {
        return false;
    }
    return player.plays >= 0;
}

}  // namespace engine
