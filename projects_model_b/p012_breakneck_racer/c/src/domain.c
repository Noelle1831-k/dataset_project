#include "common.h"

bool dom_retired(const Car *car) {
    return car->damage >= 100;
}

bool dom_build_car(const ParsedLine *line, Car *car, Error *err) {
    const char *id = lex_get(line, "car");
    int64_t speed = 0;
    int64_t accel = 0;
    int64_t grip = 0;
    if (!lex_token(id, 1, 15, car->car_id, err)
        || !lex_int(lex_get(line, "speed"), 100, 400, &speed, err)
        || !lex_int(lex_get(line, "accel"), 10, 100, &accel, err)
        || !lex_int(lex_get(line, "grip"), 10, 100, &grip, err)) {
        return false;
    }
    car->speed = (int)speed;
    car->accel = (int)accel;
    car->grip = (int)grip;
    car->damage = 0;
    car->races = 0;
    car->dnf = 0;
    car->points = 0;
    car->best = 0;
    car->tune = 0;
    return true;
}

int64_t dom_track_signature(const char *track) {
    int64_t sig = 7;
    for (size_t i = 0; track[i] != '\0'; i++) {
        sig = (sig * 31 + (int64_t)(unsigned char)track[i]) % 1000003;
    }
    return sig;
}

bool dom_build_result(const Car *car, const char *track, const char *mode,
                      RaceResult *result, int *new_damage, Error *err) {
    if (dom_retired(car)) {
        lex_error(err, "RETIRED");
        return false;
    }
    int score_bp = 0;
    int tick_penalty = 0;
    int base_damage = 0;
    if (strcmp(mode, "push") == 0) {
        score_bp = 11800;
        tick_penalty = 0;
        base_damage = 16;
    } else if (strcmp(mode, "steady") == 0) {
        score_bp = 10000;
        tick_penalty = 120;
        base_damage = 6;
    } else if (strcmp(mode, "eco") == 0) {
        score_bp = 8800;
        tick_penalty = 350;
        base_damage = 0;
    } else {
        lex_error(err, "ARG");
        return false;
    }
    char valid_track[16];
    if (!lex_token(track, 2, 12, valid_track, err)) {
        return false;
    }
    int64_t sig = dom_track_signature(valid_track);
    int64_t track_bp = 9000 + (sig % 21) * 100;
    int64_t raw = (int64_t)car->speed * 2 + car->accel * 3 + car->grip * 4;
    int64_t points = ((raw * score_bp) / 10000 * track_bp) / 10000;
    int64_t ticks = 2400 + (400 - car->speed) * 2 + (100 - car->accel) * 4
        + (100 - car->grip) * 3 + (sig % 97) * 3 + tick_penalty;
    int64_t added = base_damage + sig % 17 - car->grip / 20;
    if (added < 0) {
        added = 0;
    }
    int64_t accumulated = car->damage + added;
    if (accumulated > 100) {
        accumulated = 100;
    }
    snprintf(result->car_id, sizeof(result->car_id), "%s", car->car_id);
    snprintf(result->track, sizeof(result->track), "%s", valid_track);
    snprintf(result->mode, sizeof(result->mode), "%s", mode);
    snprintf(result->status, sizeof(result->status), "%s",
             accumulated >= 100 ? "DNF" : "FINISH");
    result->points = result->status[0] == 'D' ? 0 : (int)points;
    result->ticks = (int)ticks;
    result->damage = (int)added;
    *new_damage = (int)accumulated;
    return true;
}

void dom_apply_result(Car *car, const RaceResult *result, int new_damage) {
    car->races += 1;
    car->damage = new_damage;
    if (strcmp(result->status, "DNF") == 0) {
        car->dnf += 1;
    }
    car->points += result->points;
    if (result->points > car->best) {
        car->best = result->points;
    }
}
