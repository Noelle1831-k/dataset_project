#include "app.h"

static int rank_compare(const void *left_ptr, const void *right_ptr) {
    const ScoreEntry *left = (const ScoreEntry *)left_ptr;
    const ScoreEntry *right = (const ScoreEntry *)right_ptr;
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    if (left->steps != right->steps) {
        return left->steps > right->steps ? -1 : 1;
    }
    if (left->game != right->game) {
        return left->game < right->game ? -1 : 1;
    }
    return 0;
}

int ranked_entries(const State *state, ScoreEntry *ordered) {
    int count = state->leaderboard_count;
    for (int i = 0; i < count; ++i) {
        ordered[i] = state->leaderboard[i];
    }
    qsort(ordered, (size_t)count, sizeof(ScoreEntry), rank_compare);
    return count;
}

void cmd_scores(State *state, const Command *command) {
    if (command->argc > 1) {
        printf("ERR ARGS\n");
        return;
    }
    int limit = 5;
    if (command->argc == 1) {
        int value = 0;
        if (!parse_int(command->args[0], &value)) {
            printf("ERR ARGS\n");
            return;
        }
        if (value < 1 || value > 20) {
            printf("ERR RANGE\n");
            return;
        }
        limit = value;
    }
    ScoreEntry ordered[MAX_LEADERBOARD];
    int count = ranked_entries(state, ordered);
    int pos = 0;
    while (pos < count && pos < limit) {
        printf("RANK %d %d %d %d\n", pos + 1, ordered[pos].game, ordered[pos].score,
               ordered[pos].steps);
        pos += 1;
    }
    printf("TOTAL %d\n", count);
}
