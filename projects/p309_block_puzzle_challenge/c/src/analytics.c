#include "app.h"

static int score_compare(const void *left_ptr, const void *right_ptr) {
    int left = *(const int *)left_ptr;
    int right = *(const int *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static int sorted_scores(const State *state, int *scores) {
    int count = state->leaderboard_count;
    for (int i = 0; i < count; ++i) {
        scores[i] = state->leaderboard[i].score;
    }
    qsort(scores, (size_t)count, sizeof(int), score_compare);
    return count;
}

static int mean_score(const int *scores, int count) {
    if (count == 0) {
        return 0;
    }
    int total = 0;
    for (int i = 0; i < count; ++i) {
        total += scores[i];
    }
    return total / count;
}

static int median_score(const int *scores, int count) {
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return scores[count / 2];
    }
    return (scores[count / 2 - 1] + scores[count / 2]) / 2;
}

void cmd_stats(State *state, const Command *command) {
    if (command->argc != 0) {
        printf("ERR ARGS\n");
        return;
    }
    int scores[MAX_LEADERBOARD];
    int games = sorted_scores(state, scores);
    int total = 0;
    for (int i = 0; i < games; ++i) {
        total += scores[i];
    }
    int best = games > 0 ? scores[games - 1] : 0;
    int worst = games > 0 ? scores[0] : 0;
    printf("STATS games=%d total=%d best=%d worst=%d mean=%d median=%d\n", games, total,
           best, worst, mean_score(scores, games), median_score(scores, games));
}
