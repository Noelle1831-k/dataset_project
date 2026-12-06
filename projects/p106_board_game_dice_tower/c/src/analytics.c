#include "app.h"

static int compare_totals(const void *left_ptr, const void *right_ptr) {
    long long left = *(const long long *)left_ptr;
    long long right = *(const long long *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

void cmd_stats(const State *state) {
    long long dice_count = 0;
    long long total = 0;
    int index = 0;
    while (index < state->roll_count) {
        dice_count += state->rolls[index].face_count;
        total += state->rolls[index].total;
        index += 1;
    }
    long long mean = 0;
    if (dice_count > 0) {
        mean = total / dice_count;
    }
    long long totals[MAX_ROLLS];
    index = 0;
    while (index < state->roll_count) {
        totals[index] = state->rolls[index].total;
        index += 1;
    }
    qsort(totals, (size_t)state->roll_count, sizeof(long long), compare_totals);
    long long median = 0;
    long long best = 0;
    long long worst = 0;
    if (state->roll_count > 0) {
        median = totals[(state->roll_count - 1) / 2];
        best = totals[state->roll_count - 1];
        worst = totals[0];
    }
    printf("STATS rolls=%d dice=%lld total=%lld mean=%lld median=%lld best=%lld worst=%lld\n",
           state->roll_count, dice_count, total, mean, median, best, worst);
    int counts[MAX_SIDES + 1];
    int face = 0;
    while (face <= MAX_SIDES) {
        counts[face] = 0;
        face += 1;
    }
    index = 0;
    while (index < state->roll_count) {
        int die = 0;
        while (die < state->rolls[index].face_count) {
            int value = state->rolls[index].faces[die];
            if (value >= 1 && value <= MAX_SIDES) {
                counts[value] += 1;
            }
            die += 1;
        }
        index += 1;
    }
    printf("DIST ");
    bool first = true;
    face = 1;
    while (face <= state->sides) {
        if (counts[face] > 0) {
            if (!first) {
                printf(" ");
            }
            printf("%d:%d", face, counts[face]);
            first = false;
        }
        face += 1;
    }
    printf("\n");
}

void cmd_state(const State *state) {
    printf("STATE sides=%d dice=%d levels=%d seed=%lld rolls=%d next=%d hist=%d\n",
           state->sides, state->dice, state->levels, state->seed,
           state->roll_count, state->next_id, state->history_count);
}
