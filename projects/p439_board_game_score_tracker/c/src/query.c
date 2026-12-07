#include "app.h"

int query_player(const State *state, const char *name, char *out, size_t cap)
{
    int index = store_find_player(state, name);
    int rank = 0;
    const Player *player = NULL;
    if (index < 0) {
        return 0;
    }
    player = &state->players[index];
    rank = ranking_rank_of(state, index);
    snprintf(out, cap,
             "OK QUERY %s total=%d plays=%d best=%d last=%d rank=%d",
             player->name, player->total, player->plays, player->best,
             player->last, rank);
    return 1;
}

void query_leaderboard(const State *state, int limit, char *out, size_t cap)
{
    int order[MAX_PLAYERS];
    int total = ranking_build(state, order);
    int shown = limit < total ? limit : total;
    size_t used = 0;
    int position = 0;
    used += (size_t)snprintf(out + used, cap - used, "OK RANK %d\n", shown);
    while (position < shown) {
        const Player *player = &state->players[order[position]];
        if (used >= cap) {
            break;
        }
        used += (size_t)snprintf(out + used, cap - used, "%d %s %d %d\n",
                                 position + 1, player->name, player->total,
                                 player->plays);
        position += 1;
    }
}
