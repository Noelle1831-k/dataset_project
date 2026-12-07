#include "app.h"

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void analytics_print(State *state, const TokenList *cmd) {
    if (cmd->count != 1) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    int count = state->count;
    int finished = 0;
    int total_points = 0;
    int total_distance = 0;
    int values[MAX_CARS];
    for (int index = 0; index < count; index += 1) {
        Car *car = &state->cars[index];
        finished += car->finished;
        total_points += car->points;
        total_distance += car->pos;
        values[index] = car->points;
    }
    int average = count > 0 ? total_points / count : 0;
    qsort(values, (size_t)count, sizeof(int), compare_ints);
    int median = 0;
    if (count > 0 && count % 2 == 1) {
        median = values[count / 2];
    } else if (count > 0) {
        int middle = count / 2;
        median = (values[middle - 1] + values[middle]) / 2;
    }
    const char *best_id = "-";
    int best_points = 0;
    for (int index = 0; index < count; index += 1) {
        Car *car = &state->cars[index];
        if (strcmp(best_id, "-") == 0 || car->points > best_points) {
            best_id = car->cid;
            best_points = car->points;
        } else if (car->points == best_points && strcmp(car->cid, best_id) < 0) {
            best_id = car->cid;
        }
    }
    printf("STATS %d %d %d %d %d %d %d %s %d\n", count, finished, state->retired,
           total_points, total_distance, average, median, best_id, best_points);
}
