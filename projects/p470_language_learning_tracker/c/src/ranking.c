#include "app.h"

static int compare_rank_rows(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->progress != b->progress) {
        return a->progress > b->progress ? -1 : 1;
    }
    if (a->minutes != b->minutes) {
        return a->minutes > b->minutes ? -1 : 1;
    }
    return a->gid < b->gid ? -1 : (a->gid > b->gid ? 1 : 0);
}

int rank_goals(State *state, int limit) {
    RankRow rows[GOAL_MAX];
    int count = 0;
    int index;
    for (index = 0; index < state->goal_count; index++) {
        Goal *goal = &state->goals[index];
        long long minutes = all_minutes(state, goal->id);
        rows[count].gid = goal->id;
        rows[count].progress = progress_bps(minutes, goal->target);
        rows[count].minutes = minutes;
        count++;
    }
    qsort(rows, (size_t)count, sizeof(RankRow), compare_rank_rows);
    for (index = 0; index < limit && index < count; index++) {
        printf("RANK %d %d %d %lld\n", index + 1, rows[index].gid,
            rows[index].progress, rows[index].minutes);
    }
    return count;
}
