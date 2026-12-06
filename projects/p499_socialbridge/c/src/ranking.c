#include "app.h"

typedef struct {
    const char *id;
    int accepted;
    int score;
} RankRow;

static int compare_rows(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->accepted != b->accepted) {
        return a->accepted > b->accepted ? -1 : 1;
    }
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void run_rank(State *state, char **args, int nargs) {
    RankRow rows[MAX_PROFILES];
    int count = 0;
    int i = 0;
    int limit = 0;
    int shown = 0;
    if (nargs != 1) {
        printf("ERR ARGS\n");
        return;
    }
    if (!in_range(args[0], 1, 20, &limit)) {
        printf("ERR ARGS\n");
        return;
    }
    while (i < state->profile_count) {
        Profile *profile = &state->profiles[i];
        if (strcmp(profile->role, "pro") == 0) {
            rows[count].id = profile->id;
            rows[count].accepted = accepted_for_pro(state, profile->id);
            rows[count].score = profile->score;
            count += 1;
        }
        i += 1;
    }
    qsort(rows, (size_t)count, sizeof(RankRow), compare_rows);
    shown = count < limit ? count : limit;
    printf("RANKING %d\n", shown);
    i = 0;
    while (i < shown) {
        printf("%s %d %d\n", rows[i].id, rows[i].accepted, rows[i].score);
        i += 1;
    }
}
