#include "common.h"
#include <stdarg.h>

void lines_reset(Lines *out)
{
    out->count = 0;
}

void lines_add(Lines *out, const char *fmt, ...)
{
    int slot = out->count;
    va_list args;

    if (slot < 0 || slot >= MAX_LINES) {
        return;
    }
    va_start(args, fmt);
    vsnprintf(out->rows[slot], (size_t)LINE_LEN, fmt, args);
    va_end(args);
    out->count = slot + 1;
}

void err_add(Lines *out, const char *code)
{
    lines_add(out, "%s", code);
}

int64_t dom_gear_cap(int64_t top, int64_t gear)
{
    return (top * gear) / 8;
}

Car dom_build_car(const char *id, int64_t top, int64_t accel, int64_t grip)
{
    Car car;

    memset(&car, 0, sizeof(car));
    strncpy(car.id, id, (size_t)ID_MAX);
    car.id[ID_MAX] = '\0';
    car.top = top;
    car.accel = accel;
    car.grip = grip;
    return car;
}

Entrant dom_build_entrant(const Car *car)
{
    Entrant row;

    memset(&row, 0, sizeof(row));
    strncpy(row.id, car->id, (size_t)ID_MAX);
    row.id[ID_MAX] = '\0';
    row.top = car->top;
    row.accel = car->accel;
    row.grip = car->grip;
    row.gear = 1;
    return row;
}

int64_t dom_effective_cap(const Entrant *car, int64_t gear)
{
    int64_t cap = dom_gear_cap(car->top, gear);
    int64_t loss = (cap * (100 - car->grip)) / 400;
    int64_t value = cap - loss;

    return value > 0 ? value : 0;
}

Advance dom_advance(const Entrant *car, int64_t gear)
{
    Advance result;
    int64_t jump = gear - car->gear;
    int64_t boost = car->accel * 2;
    int64_t penalty = jump > 1 ? jump : 1;
    int64_t cap;
    int64_t speed = car->speed;

    boost = boost / penalty;
    if (jump <= -2) {
        boost = 0;
    }
    cap = dom_effective_cap(car, gear);
    if (cap >= speed) {
        int64_t target = speed + boost;
        speed = target > cap ? cap : target;
    } else {
        int64_t drop = ((speed - cap) * car->grip) / 200;
        speed = speed - drop;
        if (speed < cap) {
            speed = cap;
        }
    }
    result.speed = speed;
    result.dist = car->dist + (speed * 1000) / 3600;
    result.gear = gear;
    return result;
}

int64_t dom_laps_for(int64_t dist, int64_t track)
{
    return track > 0 ? dist / track : 0;
}
