#include "app.h"

static int arity(int count, int low, int high, char *err) {
    if (count < low) {
        strcpy(err, "BAD_ARG");
        return 0;
    }
    if (count > high) {
        strcpy(err, "EXTRA_ARGS");
        return 0;
    }
    return 1;
}

void split_segments(long long length, long long count, long long *parts) {
    long long base = length / count;
    long long rem = length % count;
    for (long long i = 0; i < count; i += 1) {
        if (i < rem) {
            parts[i] = base + 1;
        } else {
            parts[i] = base;
        }
    }
}

bool is_curve(long long index, long long corners) {
    if (corners <= 0) {
        return false;
    }
    return (index * 5 + corners * 3) % 11 < 4;
}

int cmd_car(Engine *engine, char **tokens, int count, Output *out, char *err) {
    if (!arity(count, 5, 5, err)) {
        return CMD_ERR;
    }
    if (!cli_valid_id(tokens[1])) {
        strcpy(err, "BAD_ID");
        return CMD_ERR;
    }
    if (store_find_car(engine, tokens[1]) >= 0) {
        strcpy(err, "DUP_CAR");
        return CMD_ERR;
    }
    long long top = 0;
    long long accel = 0;
    long long handling = 0;
    if (!cli_parse_int(tokens[2], 30, 400, &top)) {
        strcpy(err, "BAD_ARG");
        return CMD_ERR;
    }
    if (!cli_parse_int(tokens[3], 1, 100, &accel)) {
        strcpy(err, "BAD_ARG");
        return CMD_ERR;
    }
    if (!cli_parse_int(tokens[4], 1, 100, &handling)) {
        strcpy(err, "BAD_ARG");
        return CMD_ERR;
    }
    history_record(engine, "CAR", tokens[1]);
    if (store_add_car(engine, tokens[1], top, accel, handling) < 0) {
        strcpy(err, "CAPACITY");
        return CMD_ERR;
    }
    out_reset(out);
    char buffer[MAX_LINE_LEN];
    snprintf(buffer, sizeof(buffer), "OK CAR %s %d", tokens[1], engine->car_count);
    out_add(out, buffer);
    return CMD_OK;
}

int cmd_track(Engine *engine, char **tokens, int count, Output *out, char *err) {
    if (!arity(count, 4, 4, err)) {
        return CMD_ERR;
    }
    if (!cli_valid_id(tokens[1])) {
        strcpy(err, "BAD_ID");
        return CMD_ERR;
    }
    if (store_find_track(engine, tokens[1]) >= 0) {
        strcpy(err, "DUP_TRACK");
        return CMD_ERR;
    }
    long long length = 0;
    long long corners = 0;
    if (!cli_parse_int(tokens[2], 100, 20000, &length)) {
        strcpy(err, "BAD_ARG");
        return CMD_ERR;
    }
    if (!cli_parse_int(tokens[3], 0, 60, &corners)) {
        strcpy(err, "BAD_ARG");
        return CMD_ERR;
    }
    history_record(engine, "TRACK", tokens[1]);
    if (store_add_track(engine, tokens[1], length, corners) < 0) {
        strcpy(err, "CAPACITY");
        return CMD_ERR;
    }
    out_reset(out);
    char buffer[MAX_LINE_LEN];
    snprintf(buffer, sizeof(buffer), "OK TRACK %s %d", tokens[1], engine->track_count);
    out_add(out, buffer);
    return CMD_OK;
}

int cmd_run(Engine *engine, char **tokens, int count, Output *out, char *err) {
    if (!arity(count, 4, 3 + MAX_GEARS, err)) {
        return CMD_ERR;
    }
    if (!cli_valid_id(tokens[1])) {
        strcpy(err, "BAD_ID");
        return CMD_ERR;
    }
    if (!cli_valid_id(tokens[2])) {
        strcpy(err, "BAD_ID");
        return CMD_ERR;
    }
    int car_index = store_find_car(engine, tokens[1]);
    if (car_index < 0) {
        strcpy(err, "NO_CAR");
        return CMD_ERR;
    }
    int track_index = store_find_track(engine, tokens[2]);
    if (track_index < 0) {
        strcpy(err, "NO_TRACK");
        return CMD_ERR;
    }
    long long gears[MAX_GEARS];
    if (cli_parse_gears(tokens + 3, count - 3, gears) <= 0) {
        strcpy(err, "BAD_GEAR");
        return CMD_ERR;
    }
    if (engine->race_count >= MAX_RACES) {
        strcpy(err, "CAPACITY");
        return CMD_ERR;
    }
    long long parts[MAX_GEARS];
    Car *car = &engine->cars[car_index];
    Track *track = &engine->tracks[track_index];
    split_segments(track->length, count - 3, parts);
    long long speed = car->top / 6;
    long long shifts = 0;
    long long total = 0;
    long long max_gear = gears[0];
    for (int i = 0; i < count - 3; i += 1) {
        long long gear = gears[i];
        if (i > 0 && gear != gears[i - 1]) {
            shifts += 1;
        }
        if (gear > max_gear) {
            max_gear = gear;
        }
        long long target = car->top * gear / 6;
        if (target > speed) {
            speed += (target - speed) * car->accel / 100;
        } else if (target < speed) {
            speed -= (speed - target) * car->handling / 100;
        }
        if (speed < 1) {
            speed = 1;
        }
        long long seg_time = parts[i] * 1000 / speed;
        if (is_curve((long long)i, track->corners)) {
            long long cap = car->top * (55 + car->handling) / 155;
            if (speed > cap) {
                speed = cap;
            }
            if (speed < 1) {
                speed = 1;
            }
            seg_time = parts[i] * 1000 / speed;
            seg_time += seg_time * track->corners / 100;
        }
        total += seg_time;
    }
    long long avg = car->top * 60 / 100;
    long long par = track->length * 1000 / avg;
    long long ratio = total * 10000 / par;
    long long base = 100000;
    if (ratio > 10000) {
        base = 100000 - (ratio - 10000) * 15;
        if (base < 0) {
            base = 0;
        }
    }
    long long bonus = (car->top * max_gear / 6) * car->handling / 100;
    long long score = base + bonus - shifts * 2;
    if (score < 0) {
        score = 0;
    }
    long long wear = shifts * 3 + track->corners * 2;
    Race record;
    memset(&record, 0, sizeof(Race));
    history_record(engine, "RUN", tokens[1]);
    record.time = total;
    record.score = score;
    record.shifts = shifts;
    record.wear = wear;
    record.distance = track->length;
    record.gear_count = count - 3;
    for (int i = 0; i < count - 3; i += 1) {
        record.gears[i] = gears[i];
    }
    snprintf(record.car, sizeof(record.car), "%s", tokens[1]);
    snprintf(record.track, sizeof(record.track), "%s", tokens[2]);
    int race_index = store_add_race(engine, &record);
    if (race_index < 0) {
        strcpy(err, "CAPACITY");
        return CMD_ERR;
    }
    car->races += 1;
    car->wear += wear;
    car->time += total;
    if (score > car->best) {
        car->best = score;
    }
    track->runs += 1;
    out_reset(out);
    char buffer[MAX_LINE_LEN];
    snprintf(buffer, sizeof(buffer), "OK RACE %s time=%lld score=%lld shifts=%lld wear=%lld gear=%lld",
             engine->races[race_index].id, total, score, shifts, wear, max_gear);
    out_add(out, buffer);
    return CMD_OK;
}
