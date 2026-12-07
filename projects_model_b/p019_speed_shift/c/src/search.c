#include "common.h"

static int car_order(const void *left, const void *right)
{
    const Car *a = (const Car *)left;
    const Car *b = (const Car *)right;

    if (a->top != b->top) {
        return a->top > b->top ? -1 : 1;
    }
    if (a->grip != b->grip) {
        return a->grip > b->grip ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int row_order(const void *left, const void *right)
{
    const Entrant *a = (const Entrant *)left;
    const Entrant *b = (const Entrant *)right;

    if (a->dist != b->dist) {
        return a->dist > b->dist ? -1 : 1;
    }
    if (a->speed != b->speed) {
        return a->speed > b->speed ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int srch_collect(const Registry *reg, int64_t min_top, int64_t min_grip, Car *out, int cap)
{
    int index;
    int count = 0;

    if (cap > reg_car_count(reg)) {
        cap = reg_car_count(reg);
    }
    for (index = 0; index < reg->car_count; index++) {
        const Car *car = &reg->cars[index];
        if (car->top < min_top || car->grip < min_grip) {
            continue;
        }
        if (count >= cap) {
            break;
        }
        out[count] = *car;
        count++;
    }
    qsort(out, (size_t)count, sizeof(Car), car_order);
    return count;
}

void srch_render_filter(const Registry *reg, int64_t min_top, int64_t min_grip, Lines *out)
{
    Car kept[MAX_CARS];
    int count;
    int index;

    count = srch_collect(reg, min_top, min_grip, kept, MAX_CARS);
    lines_add(out, "CARS %d", count);
    for (index = 0; index < count; index++) {
        lines_add(out, "CAR %s %" PRId64 " %" PRId64 " %" PRId64,
                  kept[index].id, kept[index].top, kept[index].accel, kept[index].grip);
    }
}

int srch_standings(const Race *race, Entrant *out, int cap)
{
    int index;
    int count = 0;

    if (race == NULL) {
        return 0;
    }
    for (index = 0; index < race->entrant_count; index++) {
        if (count >= cap) {
            break;
        }
        out[count] = race->entrants[index];
        count++;
    }
    qsort(out, (size_t)count, sizeof(Entrant), row_order);
    return count;
}

void srch_render_board(const Race *race, int64_t limit, Lines *out)
{
    Entrant rows[MAX_ENTRANTS];
    int count;
    int cap;
    int index;

    if (race == NULL) {
        err_add(out, "ERR NOT_FOUND");
        return;
    }
    count = srch_standings(race, rows, MAX_ENTRANTS);
    cap = count;
    if (limit >= 0 && limit < cap) {
        cap = (int)limit;
    }
    lines_add(out, "BOARD %s %d", race->id, cap);
    for (index = 0; index < cap; index++) {
        lines_add(out, "P%d %s %" PRId64 " %" PRId64 " %" PRId64 " %" PRId64 " %s",
                  index + 1, rows[index].id, rows[index].dist, rows[index].speed,
                  rows[index].gear, rows[index].laps, rows[index].finished ? "FIN" : "RUN");
    }
}
