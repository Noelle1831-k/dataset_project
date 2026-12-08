#include "common.hpp"

using namespace std;
using namespace engine;

i64 Player::average() const {
    return matches > 0 ? total / matches : 0;
}

i64 Player::rating() const {
    return skill_bp / 10;
}

bool engine::strategy_from_token(const string &token, Strategy &strategy) {
    if (!lex_strategy_token(token)) {
        return false;
    }
    if (token == "AGGRO") {
        strategy = Strategy::Aggro;
    } else if (token == "BALANCED") {
        strategy = Strategy::Balanced;
    } else {
        strategy = Strategy::Defensive;
    }
    return true;
}

const char *engine::strategy_name(Strategy strategy) {
    if (strategy == Strategy::Aggro) return "AGGRO";
    if (strategy == Strategy::Balanced) return "BALANCED";
    return "DEFENSIVE";
}

bool engine::apply_score(Player &player, i64 score, i64 table_size) {
    if (score < 0 || score > 1000 || table_size < 2 || table_size > 8) {
        return false;
    }
    player.matches += 1;
    player.total += score;
    player.last = score;
    if (player.matches == 1 || score > player.best) {
        player.best = score;
    }
    return true;
}

i64 engine::projection(const Player &player, i64 table_size) {
    i64 skill_part = player.rating();
    i64 history = player.matches > 0 ? player.average() : skill_part;
    i64 blend = (3 * skill_part + 2 * history) / 5;
    i64 shift = 0;
    if (player.strategy == Strategy::Aggro) {
        shift = 10 + (table_size - 2) * 7;
    } else if (player.strategy == Strategy::Balanced) {
        shift = (table_size - 1) * 2;
    } else {
        shift = -((table_size - 2) * 5);
    }
    i64 value = blend + shift;
    if (value < 0) return 0;
    if (value > 1000) return 1000;
    return value;
}
