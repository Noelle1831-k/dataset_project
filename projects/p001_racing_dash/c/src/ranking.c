#include "app.h"

static int compare_finished(const void *left_ptr, const void *right_ptr) {
    const Car *left = *(Car *const *)left_ptr;
    const Car *right = *(Car *const *)right_ptr;
    if (left->ticks != right->ticks) {
        return left->ticks < right->ticks ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

static int compare_position(const void *left_ptr, const void *right_ptr) {
    const Car *left = *(Car *const *)left_ptr;
    const Car *right = *(Car *const *)right_ptr;
    if (left->pos != right->pos) {
        return left->pos > right->pos ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

int order_cars(World *world, Car *out[], int max_cars) {
    Car *finished[MAX_CARS];
    Car *running[MAX_CARS];
    Car *crashed[MAX_CARS];
    int fc = 0;
    int rc = 0;
    int cc = 0;
    for (int i = 0; i < world->car_count; i += 1) {
        Car *car = &world->cars[i];
        if (car->status == STATUS_FINISHED) {
            finished[fc] = car;
            fc += 1;
        } else if (car->status == STATUS_RUNNING) {
            running[rc] = car;
            rc += 1;
        } else {
            crashed[cc] = car;
            cc += 1;
        }
    }
    qsort(finished, (size_t)fc, sizeof(Car *), compare_finished);
    qsort(running, (size_t)rc, sizeof(Car *), compare_position);
    qsort(crashed, (size_t)cc, sizeof(Car *), compare_position);
    int total = 0;
    for (int i = 0; i < fc && total < max_cars; i += 1) {
        out[total] = finished[i];
        total += 1;
    }
    for (int i = 0; i < rc && total < max_cars; i += 1) {
        out[total] = running[i];
        total += 1;
    }
    for (int i = 0; i < cc && total < max_cars; i += 1) {
        out[total] = crashed[i];
        total += 1;
    }
    return total;
}
