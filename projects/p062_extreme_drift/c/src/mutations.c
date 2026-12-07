#include "app.h"

static void set_id(char *destination, const char *source) {
    strncpy(destination, source, ID_LEN - 1);
    destination[ID_LEN - 1] = '\0';
}

long long score_angles(const Car *car, const int *angles, int angle_count, int track_grip, int difficulty) {
    long long total = 0;
    int combo = 0;
    int previous_direction = 0;
    int index = 0;
    while (index < angle_count) {
        int angle = angles[index];
        int magnitude = angle;
        int direction = 1;
        if (angle < 0) {
            magnitude = -angle;
            direction = -1;
        }
        long long base = (long long)magnitude * 120LL;
        long long control = (long long)car->grip * 2LL + car->power / 2;
        long long weight_cost = (long long)car->weight * magnitude / 800LL;
        long long boost = (long long)track_grip * magnitude / 1000LL + (long long)difficulty * magnitude * 2LL;
        long long corner = base + control + boost - weight_cost;
        if (magnitude > car->grip) {
            corner = corner * 3LL / 4LL;
        } else {
            corner += 40LL;
        }
        if (direction == previous_direction) {
            combo += 1;
            if (combo > 4) {
                combo = 4;
            }
        } else {
            combo = 1;
        }
        corner *= combo;
        if (magnitude >= 120) {
            corner += 300LL;
        } else if (magnitude >= 70) {
            corner += 150LL;
        } else {
            corner += 50LL;
        }
        total += corner;
        previous_direction = direction;
        index += 1;
    }
    if (angle_count >= 3) {
        total += 250LL * angle_count;
    }
    return total;
}

void mutation_add(Session *session, const char *car_id, int power, int grip, int weight) {
    if (store_find_car(session, car_id) != NULL) {
        printf("ERR DUP_CAR\n");
        return;
    }
    if (session->car_count >= MAX_CARS) {
        printf("ERR LIMIT\n");
        return;
    }
    Car car;
    set_id(car.id, car_id);
    car.power = power;
    car.grip = grip;
    car.weight = weight;
    store_put_car(session, &car);
    history_record_add(session, car_id);
    printf("OK ADD %s\n", car_id);
}

void mutation_tune(Session *session, const char *car_id, int power, int grip, int weight) {
    Car *car = store_find_car(session, car_id);
    if (car == NULL) {
        printf("ERR NO_CAR\n");
        return;
    }
    Car old_car = *car;
    car->power = power;
    car->grip = grip;
    car->weight = weight;
    history_record_tune(session, car_id, &old_car);
    printf("OK TUNE %s\n", car_id);
}

void mutation_delete(Session *session, const char *car_id) {
    Car car;
    Run *runs = NULL;
    int run_count = 0;
    if (!store_remove_car(session, car_id, &car, &runs, &run_count)) {
        printf("ERR NO_CAR\n");
        return;
    }
    history_record_delete(session, car_id, &car, runs, run_count);
    printf("OK DEL %s\n", car_id);
}

void mutation_run(Session *session, const char *run_id, const char *car_id, const int *angles, int angle_count) {
    if (store_find_run(session, run_id) != NULL) {
        printf("ERR DUP_RUN\n");
        return;
    }
    Car *car = store_find_car(session, car_id);
    if (car == NULL) {
        printf("ERR NO_CAR\n");
        return;
    }
    long long score = score_angles(car, angles, angle_count, session->track_grip, session->difficulty);
    Run run;
    set_id(run.run_id, run_id);
    set_id(run.car_id, car_id);
    run.score = score;
    if (!store_add_run(session, &run)) {
        printf("ERR LIMIT\n");
        return;
    }
    history_record_run(session, run_id);
    printf("OK RUN %s %lld\n", run_id, score);
}
