#include "common.h"

Car dom_make_car(const char *car_id, const char *name, int64_t power,
                 int64_t grip)
{
    Car car;
    memset(&car, 0, sizeof(car));
    snprintf(car.car_id, sizeof(car.car_id), "%s", car_id);
    snprintf(car.name, sizeof(car.name), "%s", name);
    car.power = power;
    car.grip = grip;
    car.energy = ENERGY_START;
    car.status = CAR_ACTIVE;
    car.finish_tick = -1;
    car.finish_seq = -1;
    return car;
}

int64_t dom_tick_gain(const Car *car, int64_t tick)
{
    int64_t traffic;
    int64_t fatigue;
    int64_t base;
    traffic = ((tick * 13 + car->lane * 7 + (int64_t)strlen(car->name) * 3) %
               31) * 2;
    fatigue = car->energy >= 40 ? 0 : (40 - car->energy) * 3;
    base = car->power * 6 + car->grip * 3 + (5 - car->lane) * 10 + 35;
    base = base - traffic - fatigue;
    return base > 1 ? base : 1;
}

int64_t dom_energy_cost(const Car *car)
{
    return 1 + (car->power * 2 + car->grip) / 100;
}

bool dom_apply_tick(Car *car, int64_t tick, int64_t race_laps)
{
    int64_t finish_line;
    if (car->status != CAR_ACTIVE) {
        return false;
    }
    car->energy -= dom_energy_cost(car);
    if (car->energy < 0) {
        car->energy = 0;
    }
    car->dist += dom_tick_gain(car, tick);
    finish_line = race_laps * TRACK_LEN;
    if (car->dist >= finish_line) {
        car->dist = finish_line;
        car->status = CAR_FINISHED;
        car->finish_tick = tick;
        return true;
    }
    return false;
}

const char *dom_attack_ready(const Car *attacker, const Car *target)
{
    int64_t gap;
    if (attacker->status != CAR_ACTIVE || target->status != CAR_ACTIVE) {
        return "BAD_TARGET";
    }
    gap = target->dist - attacker->dist;
    if (gap <= 0) {
        return "BAD_TARGET";
    }
    if (gap > 800) {
        return "TOO_FAR";
    }
    if (attacker->energy < 15) {
        return "LOW_ENERGY";
    }
    return NULL;
}

const char *dom_status_name(CarState status)
{
    if (status == CAR_FINISHED) {
        return "FINISHED";
    }
    if (status == CAR_RETIRED) {
        return "RETIRED";
    }
    return "ACTIVE";
}
