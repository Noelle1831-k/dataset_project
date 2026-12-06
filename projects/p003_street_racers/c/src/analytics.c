#include "../src/app.h"

int score_of(const Car *car) {
    int value = car->pos * 100 + car->speed * 7 + car->handling * 5;
    value += car->nitro * 30 - car->heat * 3 - car->fuel;
    if (car->busted) {
        value -= 500;
    }
    return value;
}

int median_of(int *values, int count) {
    if (count == 0) {
        return 0;
    }
    int i = 1;
    while (i < count) {
        int key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = key;
        i += 1;
    }
    if (count % 2 == 1) {
        return values[count / 2];
    }
    int lower = values[count / 2 - 1];
    int upper = values[count / 2];
    return (lower + upper) / 2;
}

const char *handle_stats(Race *race, char **parts, int count) {
    (void)parts;
    if (!race->initialized) {
        return "ERR STATE";
    }
    if (count != 1) {
        return "ERR ARG";
    }
    int total = 0;
    int active = 0;
    int finished = 0;
    int busted = 0;
    int top = 0;
    int positions[MAX_CARS];
    int i = 0;
    while (i < race->car_count) {
        const Car *car = &race->cars[i];
        total += car->pos;
        positions[i] = car->pos;
        if (car->pos > top) {
            top = car->pos;
        }
        if (car->busted) {
            busted += 1;
        } else if (car->finished) {
            finished += 1;
        } else {
            active += 1;
        }
        i += 1;
    }
    int mean = race->car_count > 0 ? total / race->car_count : 0;
    int median = median_of(positions, race->car_count);
    printf("STATS cars=%d active=%d finished=%d busted=%d total_pos=%d ",
        race->car_count, active, finished, busted, total);
    printf("mean_pos=%d median_pos=%d top_pos=%d nitro_used=%d actions=%d\n",
        mean, median, top, race->nitro_used, race->actions);
    return NULL;
}

const char *handle_eval(Race *race, char **parts, int count) {
    if (!race->initialized) {
        return "ERR STATE";
    }
    if (count != 2) {
        return "ERR ARG";
    }
    int cid = 0;
    if (!parse_int(parts[1], 1, 100000, &cid)) {
        return "ERR ARG";
    }
    int idx = race_find(race, cid);
    if (idx < 0) {
        return "ERR NOTFOUND";
    }
    printf("EVAL %d %d\n", cid, score_of(&race->cars[idx]));
    return NULL;
}
