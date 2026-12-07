#include "app.h"

static int ranking_better(const State *state, int left, int right)
{
    const Player *first = &state->players[left];
    const Player *second = &state->players[right];
    if (first->total != second->total) {
        return first->total > second->total;
    }
    return strcmp(first->name, second->name) < 0;
}

int ranking_build(const State *state, int *order)
{
    int index = 0;
    int count = state->player_count;
    while (index < count) {
        order[index] = index;
        index += 1;
    }
    index = 1;
    while (index < count) {
        int key = order[index];
        int position = index - 1;
        while (position >= 0 && ranking_better(state, key, order[position])) {
            order[position + 1] = order[position];
            position -= 1;
        }
        order[position + 1] = key;
        index += 1;
    }
    return count;
}

int ranking_rank_of(const State *state, int index)
{
    int order[MAX_PLAYERS];
    int count = ranking_build(state, order);
    int position = 0;
    while (position < count) {
        if (order[position] == index) {
            return position + 1;
        }
        position += 1;
    }
    return 0;
}

int ranking_leader(const State *state)
{
    int order[MAX_PLAYERS];
    int count = ranking_build(state, order);
    if (count == 0) {
        return -1;
    }
    return order[0];
}
