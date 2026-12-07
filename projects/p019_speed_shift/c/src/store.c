#include "app.h"

static void set_id(char *dst, const char *src) {
    size_t len = strlen(src);
    if (len > MAX_ID_LEN) {
        len = MAX_ID_LEN;
    }
    memcpy(dst, src, len);
    dst[len] = '\0';
}

void store_init(Engine *engine) {
    memset(engine, 0, sizeof(Engine));
    engine->next_race = 1;
}

int store_find_car(const Engine *engine, const char *id) {
    for (int i = 0; i < engine->car_count; i += 1) {
        if (strcmp(engine->cars[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

int store_find_track(const Engine *engine, const char *id) {
    for (int i = 0; i < engine->track_count; i += 1) {
        if (strcmp(engine->tracks[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

int store_add_car(Engine *engine, const char *id, long long top, long long accel, long long handling) {
    if (engine->car_count >= MAX_CARS) {
        return -1;
    }
    Car *car = &engine->cars[engine->car_count];
    memset(car, 0, sizeof(Car));
    set_id(car->id, id);
    car->top = top;
    car->accel = accel;
    car->handling = handling;
    engine->car_count += 1;
    return engine->car_count - 1;
}

int store_add_track(Engine *engine, const char *id, long long length, long long corners) {
    if (engine->track_count >= MAX_TRACKS) {
        return -1;
    }
    Track *track = &engine->tracks[engine->track_count];
    memset(track, 0, sizeof(Track));
    set_id(track->id, id);
    track->length = length;
    track->corners = corners;
    engine->track_count += 1;
    return engine->track_count - 1;
}

int store_add_race(Engine *engine, const Race *record) {
    if (engine->race_count >= MAX_RACES) {
        return -1;
    }
    Race *slot = &engine->races[engine->race_count];
    memset(slot, 0, sizeof(Race));
    slot->time = record->time;
    slot->score = record->score;
    slot->shifts = record->shifts;
    slot->wear = record->wear;
    slot->distance = record->distance;
    slot->gear_count = record->gear_count;
    set_id(slot->car, record->car);
    set_id(slot->track, record->track);
    for (int i = 0; i < record->gear_count; i += 1) {
        slot->gears[i] = record->gears[i];
    }
    slot->seq = engine->next_race;
    snprintf(slot->id, sizeof(slot->id), "R%lld", engine->next_race);
    engine->next_race += 1;
    engine->race_count += 1;
    return engine->race_count - 1;
}
