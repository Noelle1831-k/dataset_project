#include "app.h"

Eff car_effective(const Car *car) {
    Eff eff;
    eff.power = car->power + 2 * car->level;
    if (strcmp(car->klass, "formula") == 0) {
        eff.power += 3 * car->level;
    }
    eff.grip = car->grip + car->level;
    eff.mass = car->weight - 2 * car->level;
    if (eff.mass < 1) {
        eff.mass = 1;
    }
    return eff;
}

const char *build_car(const ArgList *args, Car *out) {
    if (args->count != 5) {
        return "BAD_ARG";
    }
    if (!valid_id(args->items[0])) {
        return "BAD_ID";
    }
    if (!valid_class(args->items[1])) {
        return "BAD_CLASS";
    }
    long long power = 0;
    long long grip = 0;
    long long weight = 0;
    if (!parse_int(args->items[2], &power) || !parse_int(args->items[3], &grip) ||
        !parse_int(args->items[4], &weight)) {
        return "BAD_ATTR";
    }
    if (!in_range(power, 1, 999) || !in_range(grip, 1, 999) ||
        !in_range(weight, 1, 999)) {
        return "BAD_ATTR";
    }
    memset(out, 0, sizeof(Car));
    snprintf(out->id, ID_BUF, "%s", args->items[0]);
    snprintf(out->klass, CLASS_BUF, "%s", args->items[1]);
    out->power = power;
    out->grip = grip;
    out->weight = weight;
    return "";
}

Car *garage_get(Garage *garage, const char *cid) {
    size_t i = 0;
    while (i < garage->car_count) {
        if (strcmp(garage->cars[i].id, cid) == 0) {
            return &garage->cars[i];
        }
        i += 1;
    }
    return NULL;
}

bool garage_insert(Garage *garage, const Car *car) {
    if (garage->car_count == garage->car_cap) {
        size_t next = garage->car_cap == 0 ? 8 : garage->car_cap * 2;
        Car *grown = (Car *)realloc(garage->cars, next * sizeof(Car));
        if (grown == NULL) {
            return false;
        }
        garage->cars = grown;
        garage->car_cap = next;
    }
    garage->cars[garage->car_count] = *car;
    garage->car_count += 1;
    return true;
}

bool garage_remove(Garage *garage, const char *cid) {
    size_t i = 0;
    while (i < garage->car_count) {
        if (strcmp(garage->cars[i].id, cid) == 0) {
            size_t tail = garage->car_count - i - 1;
            if (tail > 0) {
                memmove(&garage->cars[i], &garage->cars[i + 1],
                        tail * sizeof(Car));
            }
            garage->car_count -= 1;
            return true;
        }
        i += 1;
    }
    return false;
}

size_t garage_drop_races(Garage *garage, const char *cid) {
    size_t write = 0;
    size_t read = 0;
    size_t dropped = 0;
    while (read < garage->race_count) {
        if (strcmp(garage->races[read].id, cid) == 0) {
            dropped += 1;
        } else {
            if (write != read) {
                garage->races[write] = garage->races[read];
            }
            write += 1;
        }
        read += 1;
    }
    garage->race_count = write;
    return dropped;
}

bool garage_add_race(Garage *garage, const RaceEntry *entry) {
    if (garage->race_count == garage->race_cap) {
        size_t next = garage->race_cap == 0 ? 8 : garage->race_cap * 2;
        RaceEntry *grown =
            (RaceEntry *)realloc(garage->races, next * sizeof(RaceEntry));
        if (grown == NULL) {
            return false;
        }
        garage->races = grown;
        garage->race_cap = next;
    }
    garage->races[garage->race_count] = *entry;
    garage->race_count += 1;
    return true;
}

bool garage_pop_race(Garage *garage, RaceEntry *out) {
    if (garage->race_count == 0) {
        return false;
    }
    garage->race_count -= 1;
    *out = garage->races[garage->race_count];
    return true;
}

static int compare_car_ptr(const void *left, const void *right) {
    Car *a = *(Car *const *)left;
    Car *b = *(Car *const *)right;
    return strcmp(a->id, b->id);
}

size_t garage_sorted_cars(const Garage *garage, Car **dst, size_t cap) {
    size_t count = garage->car_count;
    if (count > cap) {
        count = cap;
    }
    size_t i = 0;
    while (i < count) {
        dst[i] = &garage->cars[i];
        i += 1;
    }
    if (count > 1) {
        qsort(dst, count, sizeof(Car *), compare_car_ptr);
    }
    return count;
}

void garage_totals(const Garage *garage, long long *cars, long long *races,
                   long long *upgrades, long long *feats) {
    *cars = (long long)garage->car_count;
    *races = (long long)garage->race_count;
    *upgrades = 0;
    *feats = 0;
    size_t i = 0;
    while (i < garage->car_count) {
        *upgrades += garage->cars[i].level;
        *feats += garage->cars[i].slots;
        i += 1;
    }
}

void garage_free(Garage *garage) {
    free(garage->cars);
    free(garage->races);
    garage->cars = NULL;
    garage->races = NULL;
    garage->car_count = 0;
    garage->car_cap = 0;
    garage->race_count = 0;
    garage->race_cap = 0;
}
