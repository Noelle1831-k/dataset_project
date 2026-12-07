#include "app.h"

static int rank_less(const Vehicle *left, const Vehicle *right) {
    if (left->progress != right->progress) {
        return left->progress > right->progress;
    }
    if (left->finish_time != right->finish_time) {
        return left->finish_time < right->finish_time;
    }
    if (left->damage != right->damage) {
        return left->damage < right->damage;
    }
    return strcmp(left->id, right->id) < 0;
}

static int compare_rank(const void *left_ptr, const void *right_ptr) {
    const Vehicle *const *left_holder = (const Vehicle *const *)left_ptr;
    const Vehicle *const *right_holder = (const Vehicle *const *)right_ptr;
    const Vehicle *left = *left_holder;
    const Vehicle *right = *right_holder;
    if (rank_less(left, right)) {
        return -1;
    }
    if (rank_less(right, left)) {
        return 1;
    }
    return 0;
}

static int ordered_vehicles(Race *race, const Vehicle **ordered) {
    int count = race->count;
    for (int index = 0; index < count; index += 1) {
        ordered[index] = &race->vehicles[index];
    }
    qsort(ordered, (size_t)count, sizeof(const Vehicle *), compare_rank);
    return count;
}

void print_rank(Race *race, char args[][MAX_TOKEN], int argc) {
    if (argc > 1) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    int limit = -1;
    if (argc == 1) {
        long long parsed = 0;
        if (!parse_int(args[0], &parsed)) {
            printf("ERR TYPE\n");
            return;
        }
        if (parsed < 1 || parsed > 64) {
            printf("ERR RANGE\n");
            return;
        }
        limit = (int)parsed;
    }
    const Vehicle *ordered[MAX_VEHICLES];
    int total = ordered_vehicles(race, ordered);
    int shown = total;
    if (limit >= 0 && limit < total) {
        shown = limit;
    }
    printf("RANK %d %d\n", shown, total);
    for (int index = 0; index < shown; index += 1) {
        const Vehicle *vehicle = ordered[index];
        int finished = vehicle->finished ? 1 : 0;
        printf("RANK %d %s %d %d %d %d %d\n", index + 1, vehicle->id,
               vehicle->progress, vehicle->fuel, vehicle->damage,
               finished, vehicle->finish_time);
    }
}

Vehicle *race_leader(Race *race) {
    const Vehicle *ordered[MAX_VEHICLES];
    int count = ordered_vehicles(race, ordered);
    if (count == 0) {
        return NULL;
    }
    return (Vehicle *)ordered[0];
}
