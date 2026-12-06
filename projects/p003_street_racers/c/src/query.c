#include "../src/app.h"

static int match_car(const Car *car, const char *status) {
    if (strcmp(status, "ANY") == 0) {
        return 1;
    }
    return strcmp(car_status(car), status) == 0;
}

static void sort_hits(Car *hits, int count) {
    int i = 1;
    while (i < count) {
        Car key;
        car_copy(&key, &hits[i]);
        int j = i - 1;
        while (j >= 0 && hits[j].cid > key.cid) {
            car_copy(&hits[j + 1], &hits[j]);
            j -= 1;
        }
        car_copy(&hits[j + 1], &key);
        i += 1;
    }
}

const char *handle_query(Race *race, char **parts, int count) {
    if (!race->initialized) {
        return "ERR STATE";
    }
    if (count != 3 && count != 4) {
        return "ERR ARG";
    }
    int lo = 0;
    int hi = 0;
    if (!parse_int(parts[1], 0, race->track_len, &lo)) {
        return "ERR ARG";
    }
    if (!parse_int(parts[2], 0, race->track_len, &hi)) {
        return "ERR ARG";
    }
    char status[16];
    snprintf(status, sizeof(status), "%s", "ANY");
    if (count == 4) {
        if (!parse_status(parts[3], status)) {
            return "ERR ARG";
        }
    }
    if (lo > hi) {
        return "ERR RANGE";
    }
    Car hits[MAX_CARS];
    int found = 0;
    int i = 0;
    while (i < race->car_count) {
        const Car *car = &race->cars[i];
        i += 1;
        if (car->pos < lo || car->pos > hi) {
            continue;
        }
        if (!match_car(car, status)) {
            continue;
        }
        car_copy(&hits[found], car);
        found += 1;
    }
    sort_hits(hits, found);
    printf("QUERY %d\n", found);
    i = 0;
    while (i < found) {
        printf("CAR %d %s %d %s\n", hits[i].cid, hits[i].name, hits[i].pos,
            car_status(&hits[i]));
        i += 1;
    }
    return NULL;
}
