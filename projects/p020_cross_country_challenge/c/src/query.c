#include "app.h"

static bool valid_query_arity(int argc) {
    return argc == 1;
}

static int finish_flag(const Vehicle *vehicle) {
    return vehicle->finished ? 1 : 0;
}

void query_vehicle(Race *race, char args[][MAX_TOKEN], int argc) {
    if (!valid_query_arity(argc)) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    Vehicle *vehicle = race_get(race, args[0]);
    if (vehicle == NULL) {
        printf("ERR UNKNOWN\n");
        return;
    }
    int terrain = terrain_code(vehicle->progress);
    int finished = finish_flag(vehicle);
    printf("STATE %s %d %d %d %d %d %d %d\n", vehicle->id,
           vehicle->progress, vehicle->fuel, vehicle->damage,
           vehicle->ticks, finished, vehicle->finish_time, terrain);
}
