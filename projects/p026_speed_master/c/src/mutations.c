#include "app.h"

long long lap_time_ms(const Track *track, const Car *car, int boosted) {
    long long seg_base = track->length_m / track->corners;
    long long remainder = track->length_m % track->corners;
    long long total = 0;
    for (long long index = 0; index < track->corners; index += 1) {
        long long seg_len = seg_base;
        if (index == track->corners - 1) {
            seg_len += remainder;
        }
        long long resistance = (index * 37 + track->corners * 11) % 100 + 20;
        long long speed = car->top * (240 - resistance) / 240;
        speed += car->accel / 4;
        speed += car->grip * 3 / 10;
        if (boosted) {
            speed = speed * 5 / 4;
        }
        if (speed < 1) {
            speed = 1;
        }
        total += seg_len * 3600 / speed;
    }
    return total;
}

void cmd_car(Store *store, UndoStack *stack, const TokenList *tokens, Reply *reply) {
    reply->count = 0;
    if (tokens->count != 6) {
        reply_line(reply, "ERR ARGS");
        return;
    }
    char cid[ID_MAX_LEN + 1];
    const char *err = parse_id_arg(tokens, 1, cid);
    if (err != NULL) {
        reply_line(reply, err);
        return;
    }
    long long top = 0;
    long long accel = 0;
    long long grip = 0;
    long long boosts = 0;
    if ((err = parse_int_arg(tokens, 2, 50, 500, &top)) != NULL) {
        reply_line(reply, err);
        return;
    }
    if ((err = parse_int_arg(tokens, 3, 10, 200, &accel)) != NULL) {
        reply_line(reply, err);
        return;
    }
    if ((err = parse_int_arg(tokens, 4, 10, 200, &grip)) != NULL) {
        reply_line(reply, err);
        return;
    }
    if ((err = parse_int_arg(tokens, 5, 0, 10, &boosts)) != NULL) {
        reply_line(reply, err);
        return;
    }
    Car car;
    memset(&car, 0, sizeof(car));
    strcpy(car.cid, cid);
    car.top = top;
    car.accel = accel;
    car.grip = grip;
    car.boosts = boosts;
    car.laps = 0;
    car.best_ms = -1;
    err = add_car(store, &car);
    if (err != NULL) {
        reply_line(reply, err);
        return;
    }
    Action action;
    memset(&action, 0, sizeof(action));
    strcpy(action.kind, "CAR");
    strcpy(action.cid, cid);
    action.prev_best = -1;
    record_action(stack, &action);
    reply_format(reply, "OK CAR %s", cid);
}

void cmd_track(Store *store, UndoStack *stack, const TokenList *tokens, Reply *reply) {
    reply->count = 0;
    if (tokens->count != 4) {
        reply_line(reply, "ERR ARGS");
        return;
    }
    char tid[ID_MAX_LEN + 1];
    const char *err = parse_id_arg(tokens, 1, tid);
    if (err != NULL) {
        reply_line(reply, err);
        return;
    }
    long long length_m = 0;
    long long corners = 0;
    if ((err = parse_int_arg(tokens, 2, 100, 10000, &length_m)) != NULL) {
        reply_line(reply, err);
        return;
    }
    if ((err = parse_int_arg(tokens, 3, 1, 20, &corners)) != NULL) {
        reply_line(reply, err);
        return;
    }
    Track track;
    memset(&track, 0, sizeof(track));
    strcpy(track.tid, tid);
    track.length_m = length_m;
    track.corners = corners;
    err = add_track(store, &track);
    if (err != NULL) {
        reply_line(reply, err);
        return;
    }
    Action action;
    memset(&action, 0, sizeof(action));
    strcpy(action.kind, "TRACK");
    strcpy(action.cid, tid);
    action.prev_best = -1;
    record_action(stack, &action);
    reply_format(reply, "OK TRACK %s", tid);
}

void cmd_run(Store *store, UndoStack *stack, const TokenList *tokens, Reply *reply) {
    reply->count = 0;
    if (tokens->count != 4) {
        reply_line(reply, "ERR ARGS");
        return;
    }
    char cid[ID_MAX_LEN + 1];
    char tid[ID_MAX_LEN + 1];
    const char *err = parse_id_arg(tokens, 1, cid);
    if (err != NULL) {
        reply_line(reply, err);
        return;
    }
    err = parse_id_arg(tokens, 2, tid);
    if (err != NULL) {
        reply_line(reply, err);
        return;
    }
    Car *car = find_car(store, cid);
    if (car == NULL) {
        reply_line(reply, "ERR NO_CAR");
        return;
    }
    Track *track = find_track(store, tid);
    if (track == NULL) {
        reply_line(reply, "ERR NO_TRACK");
        return;
    }
    long long boost = 0;
    if ((err = parse_int_arg(tokens, 3, 0, 1, &boost)) != NULL) {
        reply_line(reply, err);
        return;
    }
    if (boost == 1 && car->boosts <= 0) {
        reply_line(reply, "ERR NO_BOOST");
        return;
    }
    long long prev_best = car->best_ms;
    int boosted = boost == 1;
    if (boosted) {
        car->boosts -= 1;
    }
    long long elapsed = lap_time_ms(track, car, boosted);
    Lap lap;
    memset(&lap, 0, sizeof(lap));
    strcpy(lap.cid, cid);
    strcpy(lap.tid, tid);
    lap.ms = elapsed;
    lap.boosted = boosted;
    err = add_lap(store, &lap);
    if (err != NULL) {
        if (boosted) {
            car->boosts += 1;
        }
        reply_line(reply, err);
        return;
    }
    car->laps += 1;
    if (car->best_ms < 0 || elapsed < car->best_ms) {
        car->best_ms = elapsed;
    }
    Action action;
    memset(&action, 0, sizeof(action));
    strcpy(action.kind, "RUN");
    strcpy(action.cid, cid);
    strcpy(action.tid, tid);
    action.prev_best = prev_best;
    action.boosted = boosted;
    record_action(stack, &action);
    reply_format(reply, "LAP %s %s %lld %lld", cid, tid, elapsed, car->boosts);
}
