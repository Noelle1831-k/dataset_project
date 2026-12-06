#include "app.h"

#include <stdarg.h>

static void add(char *out, int cap, int *len, const char *fmt, ...) {
    int left = cap - *len;
    if (left <= 1) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    int wrote = vsnprintf(out + *len, (size_t)left, fmt, args);
    va_end(args);
    if (wrote < 0) {
        return;
    }
    if (wrote >= left) {
        *len = cap - 1;
    } else {
        *len += wrote;
    }
}

static int cmp_car_ptr(const void *a, const void *b) {
    const Car *left = *(const Car *const *)a;
    const Car *right = *(const Car *const *)b;
    return strcmp(left->cid, right->cid);
}

static int cmp_track_ptr(const void *a, const void *b) {
    const Track *left = *(const Track *const *)a;
    const Track *right = *(const Track *const *)b;
    return strcmp(left->tid, right->tid);
}

static void format_cars(Store *store, char *out, int cap, int *len) {
    if (store->car_count == 0) {
        add(out, cap, len, "CARS 0");
        return;
    }
    const Car *list[MAX_CARS];
    int i = 0;
    while (i < store->car_count) {
        list[i] = &store->cars[i];
        i += 1;
    }
    qsort(list, (size_t)store->car_count, sizeof(const Car *), cmp_car_ptr);
    add(out, cap, len, "CARS %d", store->car_count);
    i = 0;
    while (i < store->car_count) {
        add(out, cap, len, " %s:%d:%d", list[i]->cid, list[i]->speed,
            list[i]->handling);
        i += 1;
    }
}

static void format_tracks(Store *store, char *out, int cap, int *len) {
    if (store->track_count == 0) {
        add(out, cap, len, "TRACKS 0");
        return;
    }
    const Track *list[MAX_TRACKS];
    int i = 0;
    while (i < store->track_count) {
        list[i] = &store->tracks[i];
        i += 1;
    }
    qsort(list, (size_t)store->track_count, sizeof(const Track *), cmp_track_ptr);
    add(out, cap, len, "TRACKS %d", store->track_count);
    i = 0;
    while (i < store->track_count) {
        add(out, cap, len, " %s:%d:%d", list[i]->tid, list[i]->length, list[i]->grip);
        i += 1;
    }
}

static void format_race(Race *race, char *out, int cap, int *len) {
    add(out, cap, len, "RACE %s %d %s %d", race->rid, race->tick, race->track, race->n);
    int i = 0;
    while (i < race->n) {
        RaceCar *rc = &race->cars[i];
        add(out, cap, len, " %s:%lld:%d:%d", rc->cid, rc->progress, rc->damage,
            rc->finished ? 1 : 0);
        i += 1;
    }
}

static void format_best(Race *race, int k, char *out, int cap, int *len) {
    RaceCar *board[MAX_FIELD];
    int limit = top_k(race, k, board);
    add(out, cap, len, "BEST %d", limit);
    int i = 0;
    while (i < limit) {
        add(out, cap, len, " %s:%lld", board[i]->cid, board[i]->progress);
        i += 1;
    }
}

void query_handle(Store *store, char tok[MAXARGS][MAXTOK], int n, char *out, int cap) {
    int len = 0;
    out[0] = '\0';
    if (n == 0) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    char kind[MAXTOK];
    upper_copy(kind, tok[0], MAXTOK);
    if (strcmp(kind, "CARS") == 0) {
        if (n != 1) {
            snprintf(out, (size_t)cap, "ERR ARG");
            return;
        }
        format_cars(store, out, cap, &len);
        return;
    }
    if (strcmp(kind, "TRACKS") == 0) {
        if (n != 1) {
            snprintf(out, (size_t)cap, "ERR ARG");
            return;
        }
        format_tracks(store, out, cap, &len);
        return;
    }
    if (strcmp(kind, "RACE") == 0) {
        if (n != 2) {
            snprintf(out, (size_t)cap, "ERR ARG");
            return;
        }
        Race *race = race_find(store, tok[1]);
        if (race == NULL) {
            snprintf(out, (size_t)cap, "ERR NOENT");
            return;
        }
        format_race(race, out, cap, &len);
        return;
    }
    if (strcmp(kind, "LEADER") == 0) {
        if (n != 2) {
            snprintf(out, (size_t)cap, "ERR ARG");
            return;
        }
        Race *race = race_find(store, tok[1]);
        if (race == NULL) {
            snprintf(out, (size_t)cap, "ERR NOENT");
            return;
        }
        RaceCar *leader = leader_first(race);
        if (leader == NULL) {
            snprintf(out, (size_t)cap, "ERR STATE");
            return;
        }
        snprintf(out, (size_t)cap, "LEADER %s %lld", leader->cid, leader->progress);
        return;
    }
    if (strcmp(kind, "BEST") == 0) {
        if (n != 3) {
            snprintf(out, (size_t)cap, "ERR ARG");
            return;
        }
        Race *race = race_find(store, tok[1]);
        if (race == NULL) {
            snprintf(out, (size_t)cap, "ERR NOENT");
            return;
        }
        ll k = 0;
        if (!int_parse(tok[2], &k) || k < 1 || k > 8) {
            snprintf(out, (size_t)cap, "ERR ARG");
            return;
        }
        format_best(race, (int)k, out, cap, &len);
        return;
    }
    snprintf(out, (size_t)cap, "ERR ARG");
}
