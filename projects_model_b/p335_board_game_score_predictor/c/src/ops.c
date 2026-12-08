#include "common.h"

StatusCode ops_register(Registry *reg, Journal *journal, const char *player_id,
                        const char *game_code, int64_t skill_bp,
                        Strategy strategy, char *out, size_t cap) {
    if (reg_has(reg, player_id)) {
        return ST_DUP;
    }
    Player *player = reg_add(reg, player_id, game_code, skill_bp, strategy);
    if (player == NULL) {
        return ST_DUP;
    }
    jrn_record_register(journal, player_id);
    snprintf(out, cap, "OK REGISTER %s %s", player_id, game_code);
    return ST_OK;
}

StatusCode ops_record(Registry *reg, Journal *journal, const char *player_id,
                      int64_t score, int64_t table_size,
                      char *out, size_t cap) {
    Player *player = reg_find(reg, player_id);
    if (player == NULL) {
        return ST_NOT_FOUND;
    }
    if (reg->score_count >= MAX_SCORES) {
        return ST_RANGE;
    }
    int64_t old_matches = player->matches;
    int64_t old_total = player->total;
    int64_t old_best = player->best;
    int64_t old_last = player->last;
    if (!dom_apply_score(player, score, table_size)) {
        return ST_RANGE;
    }
    if (!reg_append_score(reg, player->game_code, score)) {
        player->matches = old_matches;
        player->total = old_total;
        player->best = old_best;
        player->last = old_last;
        return ST_RANGE;
    }
    jrn_record_score(journal, player->player_id, player->game_code, score,
                     old_matches, old_total, old_best, old_last);
    int64_t average = player->total / player->matches;
    snprintf(out, cap, "OK RECORD %s %" PRId64 " matches=%" PRId64
             " avg=%" PRId64, player->player_id, score, player->matches,
             average);
    return ST_OK;
}

StatusCode ops_predict(Registry *reg, const char *player_id,
                       int64_t table_size, char *out, size_t cap) {
    Player *player = reg_find(reg, player_id);
    if (player == NULL) {
        return ST_NOT_FOUND;
    }
    if (table_size < 2 || table_size > 8) {
        return ST_RANGE;
    }
    snprintf(out, cap, "PREDICT %s %s %" PRId64, player_id,
             player->game_code, dom_projection(player, table_size));
    return ST_OK;
}
