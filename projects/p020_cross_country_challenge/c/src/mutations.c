#include "app.h"

void add_vehicle(Race *race, History *history,
                 char args[][MAX_TOKEN], int argc) {
    if (argc != 4) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    if (!valid_id(args[0])) {
        printf("ERR ID\n");
        return;
    }
    long long speed = 0;
    long long fuel = 0;
    long long grip = 0;
    if (!parse_int(args[1], &speed) || !parse_int(args[2], &fuel) ||
        !parse_int(args[3], &grip)) {
        printf("ERR TYPE\n");
        return;
    }
    if (speed < 10 || speed > 300 || fuel < 10 || fuel > 1000 ||
        grip < 1 || grip > 100) {
        printf("ERR RANGE\n");
        return;
    }
    if (race_get(race, args[0]) != NULL) {
        printf("ERR DUPLICATE\n");
        return;
    }
    if (race->count >= MAX_VEHICLES) {
        printf("ERR CAPACITY\n");
        return;
    }
    if (!history_push(history, race)) {
        printf("ERR HISTORY_FULL\n");
        return;
    }
    Vehicle vehicle;
    memset(&vehicle, 0, sizeof(Vehicle));
    strcpy(vehicle.id, args[0]);
    vehicle.speed = (int)speed;
    vehicle.fuel = (int)fuel;
    vehicle.grip = (int)grip;
    vehicle.progress = 0;
    vehicle.damage = 0;
    vehicle.ticks = 0;
    vehicle.finished = 0;
    vehicle.finish_time = 0;
    race_add(race, &vehicle);
    printf("OK ADD %s\n", args[0]);
}

void step_vehicle(Race *race, History *history,
                  char args[][MAX_TOKEN], int argc) {
    if (argc != 2) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    long long throttle = 0;
    if (!parse_int(args[1], &throttle)) {
        printf("ERR TYPE\n");
        return;
    }
    if (throttle < 0 || throttle > 100) {
        printf("ERR RANGE\n");
        return;
    }
    Vehicle *vehicle = race_get(race, args[0]);
    if (vehicle == NULL) {
        printf("ERR UNKNOWN\n");
        return;
    }
    if (vehicle->finished) {
        printf("ERR FINISHED\n");
        return;
    }
    if (!history_push(history, race)) {
        printf("ERR HISTORY_FULL\n");
        return;
    }

    int bp = terrain_bp(vehicle->progress);
    long long base = (long long)vehicle->speed * throttle * bp *
                     (50 + vehicle->grip);
    long long distance = base / 100000000LL;
    distance = distance * (120 - vehicle->damage) / 120;
    long long need = throttle / 10 + distance / 25 + 1;
    long long shortage = 0;
    if (vehicle->fuel >= need) {
        vehicle->fuel -= (int)need;
    } else if (vehicle->fuel > 0) {
        distance = distance / 2;
        vehicle->fuel = 0;
        shortage = 1;
    } else {
        distance = distance / 4;
        if (throttle > 0) {
            shortage = 1;
        }
    }

    long long risk = throttle * (10000 - bp) / 10000;
    long long gain = (risk * (100 - vehicle->grip) / 100) / 6 + shortage;
    vehicle->damage += (int)gain;
    if (vehicle->damage > 100) {
        vehicle->damage = 100;
    }
    vehicle->progress += (int)distance;
    if (vehicle->progress > race->track_len) {
        vehicle->progress = race->track_len;
    }
    vehicle->ticks += 1;
    race->clock += 1;
    if (vehicle->progress >= race->track_len) {
        vehicle->progress = race->track_len;
        vehicle->finished = 1;
        vehicle->finish_time = race->clock;
    }
    int finished = vehicle->finished ? 1 : 0;
    printf("OK STEP %s %lld %d %d %d %d\n", args[0], distance,
           vehicle->progress, vehicle->fuel, vehicle->damage, finished);
}
