#include "app.h"

int cmd_state(World *world, char **args, int argc, char *out, size_t out_size) {
    if (argc != 1) {
        return DASH_ARG;
    }
    if (!world->has_race) {
        return DASH_NO_RACE;
    }
    Car *car = lookup_car(world, args[0]);
    if (car == NULL) {
        return DASH_NO_CAR;
    }
    snprintf(out, out_size, "STATE %s %s %d %d %d %d %d",
             car->id, status_name(car->status), car->pos, car->lane,
             car->ticks, car->traffic_hits, car->nos);
    return DASH_OK;
}

int cmd_standings(World *world, char **args, int argc, char *out, size_t out_size) {
    if (argc != 0) {
        return DASH_ARG;
    }
    (void)args;
    if (!world->has_race) {
        return DASH_NO_RACE;
    }
    Car *order[MAX_CARS];
    int total = order_cars(world, order, MAX_CARS);
    int used = snprintf(out, out_size, "STANDINGS %d", total);
    if (used < 0) {
        return DASH_UNKNOWN;
    }
    for (int i = 0; i < total; i += 1) {
        if ((size_t)used >= out_size) {
            break;
        }
        used += snprintf(out + used, out_size - (size_t)used,
                         "\nROW %d %s %s %d %d", i + 1, order[i]->id,
                         status_name(order[i]->status), order[i]->pos,
                         order[i]->ticks);
        if (used < 0) {
            return DASH_UNKNOWN;
        }
        if ((size_t)used >= out_size) {
            used = (int)out_size - 1;
        }
    }
    return DASH_OK;
}
