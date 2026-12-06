#include "app.h"

void world_init(World *world) {
    memset(world, 0, sizeof(World));
    world->has_race = false;
    world->length = 0;
    world->tick = 0;
    world->car_count = 0;
    world->undo_count = 0;
}

const char *status_name(int status) {
    if (status == STATUS_FINISHED) {
        return "FINISHED";
    }
    if (status == STATUS_CRASHED) {
        return "CRASHED";
    }
    return "RUNNING";
}

Car *lookup_car(World *world, const char *id) {
    for (int i = 0; i < world->car_count; i += 1) {
        if (strcmp(world->cars[i].id, id) == 0) {
            return &world->cars[i];
        }
    }
    return NULL;
}

Car *add_car(World *world, const char *id, int speed, int boost, int nos, int lane) {
    if (world->car_count >= MAX_CARS) {
        return NULL;
    }
    Car *car = &world->cars[world->car_count];
    memset(car, 0, sizeof(Car));
    snprintf(car->id, MAX_ID, "%s", id);
    car->speed = speed;
    car->boost = boost;
    car->nos = nos;
    car->lane = lane;
    car->pos = 0;
    car->status = STATUS_RUNNING;
    car->traffic_hits = 0;
    car->ticks = 0;
    world->car_count += 1;
    return car;
}
