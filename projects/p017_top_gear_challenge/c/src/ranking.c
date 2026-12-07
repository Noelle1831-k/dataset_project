#include "app.h"

static int compare_cars(const void *left, const void *right) {
    const Car *a = (const Car *)left;
    const Car *b = (const Car *)right;
    if (a->finished != b->finished) {
        return b->finished - a->finished;
    }
    if (a->finished) {
        if (a->elapsed != b->elapsed) {
            return a->elapsed - b->elapsed;
        }
        if (a->points != b->points) {
            return b->points - a->points;
        }
    } else {
        if (a->pos != b->pos) {
            return b->pos - a->pos;
        }
        if (a->points != b->points) {
            return b->points - a->points;
        }
    }
    return strcmp(a->cid, b->cid);
}

void ranking_print(State *state, const TokenList *cmd) {
    if (cmd->count != 1) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    Car ordered[MAX_CARS];
    if (state->count > 0) {
        memcpy(ordered, state->cars, (size_t)state->count * sizeof(Car));
    }
    qsort(ordered, (size_t)state->count, sizeof(Car), compare_cars);
    printf("RANK %d\n", state->count);
    for (int index = 0; index < state->count; index += 1) {
        Car *car = &ordered[index];
        printf("%d %s %s %d %d %d\n", index + 1, car->cid,
               car->finished ? "FIN" : "RUN", car->pos, car->points, car->elapsed);
    }
}
