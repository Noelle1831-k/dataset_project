#include "app.h"

int cmd_init(World *world, char **args, int argc, char *out, size_t out_size) {
    if (argc != 1) {
        return DASH_ARG;
    }
    int length = 0;
    int code = parse_ranged(args[0], 1, 100000, &length);
    if (code != DASH_OK) {
        return code;
    }
    clear_undo(world);
    push_undo(world, "INIT");
    world->has_race = true;
    world->length = length;
    world->tick = 0;
    world->car_count = 0;
    snprintf(out, out_size, "OK INIT %d", length);
    return DASH_OK;
}

int cmd_add_car(World *world, char **args, int argc, char *out, size_t out_size) {
    if (argc != 5) {
        return DASH_ARG;
    }
    if (!world->has_race) {
        return DASH_NO_RACE;
    }
    const char *car_id = args[0];
    if (!valid_id(car_id)) {
        return DASH_SYNTAX;
    }
    if (lookup_car(world, car_id) != NULL) {
        return DASH_DUP_ID;
    }
    int speed = 0;
    int boost = 0;
    int nos = 0;
    int lane = 0;
    int code = parse_ranged(args[1], 1, 999, &speed);
    if (code != DASH_OK) {
        return code;
    }
    code = parse_ranged(args[2], 0, 999, &boost);
    if (code != DASH_OK) {
        return code;
    }
    code = parse_ranged(args[3], 0, 999, &nos);
    if (code != DASH_OK) {
        return code;
    }
    code = parse_ranged(args[4], 0, 2, &lane);
    if (code != DASH_OK) {
        return code;
    }
    push_undo(world, "ADD_CAR");
    if (add_car(world, car_id, speed, boost, nos, lane) == NULL) {
        return DASH_CAPACITY;
    }
    snprintf(out, out_size, "OK ADD_CAR %s", car_id);
    return DASH_OK;
}

int cmd_step(World *world, char **args, int argc, char *out, size_t out_size) {
    if (argc != 1) {
        return DASH_ARG;
    }
    int count = 0;
    int code = parse_ranged(args[0], 1, 1000, &count);
    if (code != DASH_OK) {
        return code;
    }
    if (!world->has_race) {
        return DASH_NO_RACE;
    }
    push_undo(world, "STEP");
    int moved = 0;
    for (int tick = 0; tick < count; tick += 1) {
        world->tick += 1;
        for (int i = 0; i < world->car_count; i += 1) {
            Car *car = &world->cars[i];
            if (car->status != STATUS_RUNNING) {
                continue;
            }
            int delta = car->speed;
            if (car->nos > 0) {
                delta += car->boost;
                car->nos -= 1;
            }
            int before = car->pos;
            car->pos += delta;
            if (car->pos >= world->length) {
                car->pos = world->length;
                car->status = STATUS_FINISHED;
            }
            car->ticks += 1;
            moved += car->pos - before;
        }
    }
    snprintf(out, out_size, "OK STEP %d %d", count, moved);
    return DASH_OK;
}

int cmd_traffic(World *world, char **args, int argc, char *out, size_t out_size) {
    if (argc != 2) {
        return DASH_ARG;
    }
    int lane = 0;
    int density = 0;
    int code = parse_ranged(args[0], 0, 2, &lane);
    if (code != DASH_OK) {
        return code;
    }
    code = parse_ranged(args[1], 1, 9, &density);
    if (code != DASH_OK) {
        return code;
    }
    if (!world->has_race) {
        return DASH_NO_RACE;
    }
    push_undo(world, "TRAFFIC");
    int crashed = 0;
    for (int i = 0; i < world->car_count; i += 1) {
        Car *car = &world->cars[i];
        if (car->lane != lane || car->status != STATUS_RUNNING) {
            continue;
        }
        if (density >= 2) {
            car->status = STATUS_CRASHED;
            car->traffic_hits += density;
            crashed += 1;
        } else {
            car->traffic_hits += 1;
        }
    }
    snprintf(out, out_size, "OK TRAFFIC %d %d", lane, crashed);
    return DASH_OK;
}

int cmd_boost(World *world, char **args, int argc, char *out, size_t out_size) {
    if (argc != 2) {
        return DASH_ARG;
    }
    if (!world->has_race) {
        return DASH_NO_RACE;
    }
    const char *car_id = args[0];
    if (!valid_id(car_id)) {
        return DASH_SYNTAX;
    }
    int amount = 0;
    int code = parse_ranged(args[1], 1, 999, &amount);
    if (code != DASH_OK) {
        return code;
    }
    Car *car = lookup_car(world, car_id);
    if (car == NULL) {
        return DASH_NO_CAR;
    }
    push_undo(world, "BOOST");
    int raised = car->nos + amount;
    if (raised > 9999) {
        raised = 9999;
    }
    car->nos = raised;
    snprintf(out, out_size, "OK BOOST %s %d", car_id, car->nos);
    return DASH_OK;
}
