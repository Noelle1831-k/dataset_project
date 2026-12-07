#include "common.h"

static int cmp_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int cmp_car_ptr(const void *left, const void *right) {
    Car *a = *(Car *const *)left;
    Car *b = *(Car *const *)right;
    return strcmp(a->cid, b->cid);
}

int64_t met_score(const Car *car, const Session *session) {
    int64_t total = car->dist / 5;
    total += car->bonus * 20;
    if (strcmp(car->status, STATUS_FINISHED) == 0) {
        total += (session->limit - car->ticks) * 2;
    }
    total -= car->wear * 3;
    return total;
}

int64_t met_median(const int64_t *values, int count) {
    int64_t copy[MAX_CARS];
    int i;
    if (count <= 0) {
        return 0;
    }
    for (i = 0; i < count; i += 1) {
        copy[i] = values[i];
    }
    qsort(copy, (size_t)count, sizeof(int64_t), cmp_i64);
    return copy[(count - 1) / 2];
}

int64_t met_percentile(const int64_t *values, int count, int64_t percent) {
    int64_t copy[MAX_CARS];
    int i;
    int index;
    if (count <= 0) {
        return 0;
    }
    for (i = 0; i < count; i += 1) {
        copy[i] = values[i];
    }
    qsort(copy, (size_t)count, sizeof(int64_t), cmp_i64);
    if (percent <= 0) {
        return copy[0];
    }
    if (percent >= 100) {
        return copy[count - 1];
    }
    index = (int)(((int64_t)(count - 1) * percent) / 100);
    return copy[index];
}

void met_car_line(const Car *car) {
    printf("CAR id=%s name=%s dist=%" PRId64 " ticks=%" PRId64 " fuel=%" PRId64
           " wear=%" PRId64 " bonus=%" PRId64 " moves=%" PRId64 " status=%s\n",
           car->cid, car->name, car->dist, car->ticks, car->fuel, car->wear,
           car->bonus, car->moves, car->status);
}

void met_row_line(int64_t position, const Car *car, int64_t score) {
    printf("ROW pos=%" PRId64 " id=%s score=%" PRId64 " dist=%" PRId64
           " ticks=%" PRId64 " status=%s\n",
           position, car->cid, score, car->dist, car->ticks, car->status);
}

void met_state(Registry *registry) {
    Car *view[MAX_CARS];
    int64_t ticks[MAX_CARS];
    int total = reg_collect(registry, view, MAX_CARS);
    int i;
    qsort(view, (size_t)total, sizeof(Car *), cmp_car_ptr);
    for (i = 0; i < total; i += 1) {
        ticks[i] = view[i]->ticks;
    }
    printf("STATE track=%s laps=%" PRId64 " limit=%" PRId64 " cars=%d moves=%" PRId64
           " undo=%" PRId64 " finished=%d median_ticks=%" PRId64
           " p90_ticks=%" PRId64 "\n",
           registry->session.track, registry->session.laps, registry->session.limit,
           total, registry->session.moves, registry->session.undos,
           reg_count_status(registry, STATUS_FINISHED), met_median(ticks, total),
           met_percentile(ticks, total, 90));
    for (i = 0; i < total; i += 1) {
        met_car_line(view[i]);
    }
}
