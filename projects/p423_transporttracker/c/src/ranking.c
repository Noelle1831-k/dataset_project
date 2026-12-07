/* Deterministic score ranking and budgeted trip candidate planning. */

#include "app.h"

typedef struct Trip {
    Vehicle vehicle;
    int cost;
    int eta;
    int walk;
    int ride;
} Trip;

static int mode_speed(const char *mode)
{
    if (strcmp(mode, "train") == 0) {
        return 50;
    }
    if (strcmp(mode, "taxi") == 0) {
        return 35;
    }
    return 20;
}

static int mode_wait(const char *mode)
{
    if (strcmp(mode, "train") == 0) {
        return 4;
    }
    if (strcmp(mode, "taxi") == 0) {
        return 1;
    }
    return 6;
}

static int compare_ranked(const void *left, const void *right)
{
    const Ranked *a = (const Ranked *)left;
    const Ranked *b = (const Ranked *)right;
    if (a->score != b->score) {
        return a->score < b->score ? -1 : 1;
    }
    if (a->vehicle.fare != b->vehicle.fare) {
        return a->vehicle.fare < b->vehicle.fare ? -1 : 1;
    }
    return strcmp(a->vehicle.id, b->vehicle.id);
}

static int compare_trip(const void *left, const void *right)
{
    const Trip *a = (const Trip *)left;
    const Trip *b = (const Trip *)right;
    if (a->cost != b->cost) {
        return a->cost < b->cost ? -1 : 1;
    }
    if (a->eta != b->eta) {
        return a->eta < b->eta ? -1 : 1;
    }
    return strcmp(a->vehicle.id, b->vehicle.id);
}

int rank_options(const Store *store, int xpos, int ypos, const char *mode, Ranked *out)
{
    Vehicle matched[MAX_VEHICLES];
    int total = filter_mode(store, mode, matched);
    int index = 0;
    for (index = 0; index < total; index++) {
        out[index].vehicle = matched[index];
        out[index].distance = integer_sqrt(squared_distance(&matched[index], xpos, ypos));
        out[index].score = matched[index].fare + 2 * out[index].distance;
    }
    qsort(out, (size_t)total, sizeof(Ranked), compare_ranked);
    return total;
}

void cmd_rank(Store *store, Tokens *tokens)
{
    Ranked ranked[MAX_VEHICLES];
    int xpos = 0;
    int ypos = 0;
    int limit = 0;
    int index = 0;
    int total = 0;
    if (tokens->count != 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int_token(tokens->items[1], 10000, &xpos)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_int_token(tokens->items[2], 10000, &ypos)) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_mode(tokens->items[3], true)) {
        printf("ERR MODE\n");
        return;
    }
    if (!parse_int_token(tokens->items[4], 50, &limit) || limit < 1) {
        printf("ERR ARG\n");
        return;
    }
    total = rank_options(store, xpos, ypos, tokens->items[3], ranked);
    if (total > limit) {
        total = limit;
    }
    printf("RANK %d\n", total);
    for (index = 0; index < total; index++) {
        printf("%s %s %s %d %d %d %d\n", ranked[index].vehicle.id, ranked[index].vehicle.mode,
               ranked[index].vehicle.line, ranked[index].score, ranked[index].vehicle.fare,
               ranked[index].distance, ranked[index].vehicle.capacity);
    }
}

static int build_trips(const Store *store, const int *points, const char *mode, int budget, Trip *out)
{
    Vehicle matched[MAX_VEHICLES];
    int total = filter_mode(store, mode, matched);
    int count = 0;
    int index = 0;
    for (index = 0; index < total; index++) {
        int walk = manhattan_distance(matched[index].x, matched[index].y, points[0], points[1]);
        int ride = manhattan_distance(matched[index].x, matched[index].y, points[2], points[3]);
        int cost = matched[index].fare + 3 * walk + 5 * ride;
        int eta = 0;
        if (cost > budget) {
            continue;
        }
        eta = 3 * walk + (12 * ride) / mode_speed(matched[index].mode) + mode_wait(matched[index].mode);
        out[count].vehicle = matched[index];
        out[count].cost = cost;
        out[count].eta = eta;
        out[count].walk = walk;
        out[count].ride = ride;
        count++;
    }
    qsort(out, (size_t)count, sizeof(Trip), compare_trip);
    return count;
}

void cmd_trip(Store *store, Tokens *tokens)
{
    Trip trips[MAX_VEHICLES];
    int points[4] = {0, 0, 0, 0};
    int budget = 0;
    int count = 0;
    int index = 0;
    if (tokens->count != 7) {
        printf("ERR SYNTAX\n");
        return;
    }
    for (index = 0; index < 4; index++) {
        if (!parse_int_token(tokens->items[index + 1], 10000, &points[index])) {
            printf("ERR ARG\n");
            return;
        }
    }
    if (!valid_mode(tokens->items[5], true)) {
        printf("ERR MODE\n");
        return;
    }
    if (!parse_int_token(tokens->items[6], 1000000, &budget)) {
        printf("ERR ARG\n");
        return;
    }
    count = build_trips(store, points, tokens->items[5], budget, trips);
    if (count == 0) {
        printf("NO_ROUTE\n");
        return;
    }
    if (count > 3) {
        count = 3;
    }
    printf("TRIP %d\n", count);
    for (index = 0; index < count; index++) {
        printf("%s %s %s %d %d %d %d\n", trips[index].vehicle.id, trips[index].vehicle.mode,
               trips[index].vehicle.line, trips[index].cost, trips[index].eta,
               trips[index].walk, trips[index].ride);
    }
}
