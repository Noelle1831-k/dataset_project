#include "app.h"

void car_init(Car *car, const char *id, int accel, int top_speed, int nitro) {
    memset(car, 0, sizeof(Car));
    strncpy(car->id, id, MAX_ID_LEN);
    car->id[MAX_ID_LEN] = '\0';
    car->accel = accel;
    car->top_speed = top_speed;
    car->nitro = nitro;
    car->best = 0;
    car->wins = 0;
    car->races = 0;
}

void race_init(Race *race, int ia, int ib, const char *a, const char *b) {
    memset(race, 0, sizeof(Race));
    race->ia = ia;
    race->ib = ib;
    strncpy(race->a, a, MAX_ID_LEN);
    race->a[MAX_ID_LEN] = '\0';
    strncpy(race->b, b, MAX_ID_LEN);
    race->b[MAX_ID_LEN] = '\0';
    race->active = 1;
}

void engine_init(Engine *eng) {
    memset(eng, 0, sizeof(Engine));
    eng->track_len = 0;
    eng->car_count = 0;
    eng->has_race = 0;
    eng->races_done = 0;
}

int find_car(const Engine *eng, const char *cid) {
    for (int i = 0; i < eng->car_count; i += 1) {
        if (strcmp(eng->cars[i].id, cid) == 0) {
            return i;
        }
    }
    return -1;
}

Car *get_car(Engine *eng, const char *cid) {
    int index = find_car(eng, cid);
    if (index < 0) {
        return NULL;
    }
    return &eng->cars[index];
}

void clone_engine(const Engine *src, Engine *dst) {
    dst->track_len = src->track_len;
    dst->car_count = src->car_count;
    for (int i = 0; i < src->car_count; i += 1) {
        dst->cars[i] = src->cars[i];
    }
    dst->race = src->race;
    dst->has_race = src->has_race;
    dst->races_done = src->races_done;
}

void restore_engine(Engine *dst, const Engine *src) {
    dst->track_len = src->track_len;
    dst->car_count = src->car_count;
    for (int i = 0; i < src->car_count; i += 1) {
        dst->cars[i] = src->cars[i];
    }
    dst->race = src->race;
    dst->has_race = src->has_race;
    dst->races_done = src->races_done;
}
