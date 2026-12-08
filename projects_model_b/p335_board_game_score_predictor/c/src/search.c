#include "common.h"

int srch_range_scores(Registry *reg, const char *game_code,
                      int64_t low, int64_t high,
                      int64_t *values, int capacity) {
    int count = 0;
    for (int index = 0; index < reg->score_count && count < capacity; index++) {
        ScoreEntry *entry = &reg->scores[index];
        if (strcmp(entry->game_code, game_code) == 0 &&
            entry->value >= low && entry->value <= high) {
            values[count] = entry->value;
            count++;
        }
    }
    return count;
}

int srch_rank_players(Registry *reg, const char *game_code,
                      RankedPlayer *ranking, int capacity) {
    Player *players[MAX_PLAYERS];
    int count = reg_players_for_game(reg, game_code, players, MAX_PLAYERS);
    if (count > capacity) {
        count = capacity;
    }
    for (int index = 0; index < count; index++) {
        snprintf(ranking[index].player_id,
                 sizeof(ranking[index].player_id), "%s",
                 players[index]->player_id);
        ranking[index].score = dom_projection(players[index], 4);
    }
    for (int index = 1; index < count; index++) {
        RankedPlayer key = ranking[index];
        int position = index - 1;
        while (position >= 0 &&
               (ranking[position].score < key.score ||
                (ranking[position].score == key.score &&
                 strcmp(ranking[position].player_id, key.player_id) > 0))) {
            ranking[position + 1] = ranking[position];
            position--;
        }
        ranking[position + 1] = key;
    }
    return count;
}

int srch_top_k(RankedPlayer *ranking, int count, int64_t limit) {
    (void)ranking;
    if (limit < 1) {
        return 0;
    }
    if ((int64_t)count > limit) {
        return (int)limit;
    }
    return count;
}
