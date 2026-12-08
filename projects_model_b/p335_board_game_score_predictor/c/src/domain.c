#include "common.h"

bool dom_parse_strategy(const char *text, Strategy *strategy) {
    if (!lex_strategy_token(text)) {
        return false;
    }
    if (strcmp(text, "AGGRO") == 0) {
        *strategy = STRAT_AGGRO;
    } else if (strcmp(text, "BALANCED") == 0) {
        *strategy = STRAT_BALANCED;
    } else {
        *strategy = STRAT_DEFENSIVE;
    }
    return true;
}

const char *dom_strategy_name(Strategy strategy) {
    if (strategy == STRAT_AGGRO) return "AGGRO";
    if (strategy == STRAT_BALANCED) return "BALANCED";
    return "DEFENSIVE";
}

int64_t dom_player_average(const Player *player) {
    return player->matches > 0 ? player->total / player->matches : 0;
}

int64_t dom_projection(const Player *player, int64_t table_size) {
    int64_t skill_part = player->skill_bp / 10;
    int64_t history = player->matches > 0
                          ? dom_player_average(player)
                          : skill_part;
    int64_t blend = (3 * skill_part + 2 * history) / 5;
    int64_t shift = 0;
    if (player->strategy == STRAT_AGGRO) {
        shift = 10 + (table_size - 2) * 7;
    } else if (player->strategy == STRAT_BALANCED) {
        shift = (table_size - 1) * 2;
    } else {
        shift = -((table_size - 2) * 5);
    }
    int64_t value = blend + shift;
    if (value < 0) return 0;
    if (value > 1000) return 1000;
    return value;
}

bool dom_apply_score(Player *player, int64_t score, int64_t table_size) {
    if (score < 0 || score > 1000 || table_size < 2 || table_size > 8) {
        return false;
    }
    player->matches += 1;
    player->total += score;
    player->last = score;
    if (player->matches == 1 || score > player->best) {
        player->best = score;
    }
    return true;
}
