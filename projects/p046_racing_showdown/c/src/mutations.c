#include "app.h"

void simulate(const Car *car, long long track, long long obstacles,
              long long powerups, long long *ticks, long long *score,
              long long *dist) {
    Eff eff = car_effective(car);
    long long base = 40 + eff.power * 3 - eff.mass;
    long long target = track * 100;
    long long distance = 0;
    long long elapsed = 0;
    while (distance < target) {
        elapsed += 1;
        long long gain = base + (eff.grip % 7);
        if (obstacles >= 2 && elapsed % obstacles == 0) {
            gain -= (elapsed / obstacles) + obstacles;
        }
        if (powerups >= 2 && elapsed % powerups == 0) {
            gain += eff.grip + 2;
        }
        if (gain < 1) {
            gain = 1;
        }
        distance += gain;
    }
    long long points = 10000 - elapsed * 7 + (track / 10);
    if (points < 0) {
        points = 0;
    }
    *ticks = elapsed;
    *score = points;
    *dist = distance;
}

void cmd_car(Garage *garage, const ArgList *args, Outcome *out) {
    Car car;
    const char *code = build_car(args, &car);
    if (code[0] != '\0') {
        outcome_error(out, code);
        return;
    }
    if (garage_get(garage, car.id) != NULL) {
        outcome_error(out, "DUP_CAR");
        return;
    }
    (void)garage_insert(garage, &car);
    snprintf(out->text, sizeof(out->text), "OK CAR %s %s", car.id, car.klass);
    out->has_record = true;
    memset(&out->record, 0, sizeof(Record));
    snprintf(out->record.action, sizeof(out->record.action), "CAR");
    snprintf(out->record.id, sizeof(out->record.id), "%s", car.id);
}

void cmd_upgrade(Garage *garage, const ArgList *args, Outcome *out) {
    if (args->count != 2) {
        outcome_error(out, "BAD_ARG");
        return;
    }
    long long delta = 0;
    if (!parse_int(args->items[1], &delta)) {
        outcome_error(out, "BAD_ARG");
        return;
    }
    if (!in_range(delta, 1, 5)) {
        outcome_error(out, "BAD_ARG");
        return;
    }
    Car *car = garage_get(garage, args->items[0]);
    if (car == NULL) {
        outcome_error(out, "NO_CAR");
        return;
    }
    if (car->level + delta > 20) {
        outcome_error(out, "CAP");
        return;
    }
    long long previous = car->level;
    car->level = previous + delta;
    snprintf(out->text, sizeof(out->text), "OK UPGRADE %s %lld", car->id,
             car->level);
    out->has_record = true;
    memset(&out->record, 0, sizeof(Record));
    snprintf(out->record.action, sizeof(out->record.action), "UPGRADE");
    snprintf(out->record.id, sizeof(out->record.id), "%s", car->id);
    out->record.prev = previous;
}

void cmd_race(Garage *garage, const ArgList *args, Outcome *out) {
    if (args->count != 4) {
        outcome_error(out, "BAD_ARG");
        return;
    }
    long long track = 0;
    long long obstacles = 0;
    long long powerups = 0;
    if (!parse_int(args->items[1], &track) ||
        !parse_int(args->items[2], &obstacles) ||
        !parse_int(args->items[3], &powerups)) {
        outcome_error(out, "BAD_ARG");
        return;
    }
    if (!in_range(track, 100, 2000) || !in_range(obstacles, 0, 40) ||
        !in_range(powerups, 0, 40)) {
        outcome_error(out, "BAD_ARG");
        return;
    }
    Car *car = garage_get(garage, args->items[0]);
    if (car == NULL) {
        outcome_error(out, "NO_CAR");
        return;
    }
    long long ticks = 0;
    long long score = 0;
    long long dist = 0;
    simulate(car, track, obstacles, powerups, &ticks, &score, &dist);
    RaceEntry entry;
    memset(&entry, 0, sizeof(RaceEntry));
    snprintf(entry.id, sizeof(entry.id), "%s", car->id);
    entry.time = ticks;
    entry.score = score;
    entry.dist = dist;
    (void)garage_add_race(garage, &entry);
    snprintf(out->text, sizeof(out->text),
             "OK RACE %s time=%lld score=%lld dist=%lld", car->id, ticks, score,
             dist);
    out->has_record = true;
    memset(&out->record, 0, sizeof(Record));
    snprintf(out->record.action, sizeof(out->record.action), "RACE");
    snprintf(out->record.id, sizeof(out->record.id), "%s", car->id);
}

void cmd_feat(Garage *garage, const ArgList *args, Outcome *out) {
    if (args->count != 2) {
        outcome_error(out, "BAD_ARG");
        return;
    }
    if (!valid_feat(args->items[1])) {
        outcome_error(out, "BAD_FEAT");
        return;
    }
    Car *car = garage_get(garage, args->items[0]);
    if (car == NULL) {
        outcome_error(out, "NO_CAR");
        return;
    }
    if (car->slots >= 3) {
        outcome_error(out, "FEAT_CAP");
        return;
    }
    long long old_power = car->power;
    long long old_grip = car->grip;
    long long old_slots = car->slots;
    if (strcmp(args->items[1], "nitro") == 0) {
        car->power = car->power + 2 > 999 ? 999 : car->power + 2;
    } else if (strcmp(args->items[1], "drift") == 0) {
        car->grip = car->grip + 2 > 999 ? 999 : car->grip + 2;
    } else {
        car->power = car->power + 1 > 999 ? 999 : car->power + 1;
        car->grip = car->grip + 1 > 999 ? 999 : car->grip + 1;
    }
    car->slots = old_slots + 1;
    snprintf(out->text, sizeof(out->text), "OK FEAT %s %s slots=%lld", car->id,
             args->items[1], car->slots);
    out->has_record = true;
    memset(&out->record, 0, sizeof(Record));
    snprintf(out->record.action, sizeof(out->record.action), "FEAT");
    snprintf(out->record.id, sizeof(out->record.id), "%s", car->id);
    out->record.power = old_power;
    out->record.grip = old_grip;
    out->record.slots = old_slots;
}
