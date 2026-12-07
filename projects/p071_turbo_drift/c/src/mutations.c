#include "app.h"

void cmd_init(char tokens[][TOKEN_LEN], int count, Store *store, char *out) {
    if (count != 3) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    int track = 0;
    int grip = 0;
    if (!parse_int(tokens[1], &track) || !parse_int(tokens[2], &grip)) {
        strcpy(out, "ERR ARG");
        return;
    }
    if (!in_range(track, 10, 10000) || !in_range(grip, 1, 100)) {
        strcpy(out, "ERR ARG");
        return;
    }
    store_reset(store, track, grip);
    snprintf(out, TEXT_LEN, "OK INIT track=%d grip=%d", track, grip);
}

void cmd_car(char tokens[][TOKEN_LEN], int count, Store *store, char *out) {
    if (!store->ready) {
        strcpy(out, "ERR NO_INIT");
        return;
    }
    if (count != 2 && count != 4) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    const char *id = tokens[1];
    if (!valid_id(id)) {
        strcpy(out, "ERR ARG");
        return;
    }
    if (count == 2) {
        int removed = remove_car(store, id);
        if (removed < 0) {
            strcpy(out, "ERR CAR_ACTIVE");
        } else if (removed == 0) {
            strcpy(out, "ERR NO_CAR");
        } else {
            snprintf(out, TEXT_LEN, "OK CAR id=%s mode=remove", id);
        }
        return;
    }
    int power = 0;
    int grip = 0;
    if (!parse_int(tokens[2], &power) || !parse_int(tokens[3], &grip)) {
        strcpy(out, "ERR ARG");
        return;
    }
    if (!in_range(power, 1, 1000) || !in_range(grip, 1, 100)) {
        strcpy(out, "ERR ARG");
        return;
    }
    int created = 0;
    if (!add_car(store, id, power, grip, &created)) {
        strcpy(out, "ERR LIMIT");
        return;
    }
    snprintf(out, TEXT_LEN, "OK CAR id=%s power=%d grip=%d mode=%s",
             id, power, grip, created ? "add" : "update");
}

void cmd_select(char tokens[][TOKEN_LEN], int count, Store *store, char *out) {
    if (!store->ready) {
        strcpy(out, "ERR NO_INIT");
        return;
    }
    if (count != 2) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    const char *id = tokens[1];
    if (!valid_id(id)) {
        strcpy(out, "ERR ARG");
        return;
    }
    if (find_car(store, id) == NULL) {
        strcpy(out, "ERR NO_CAR");
        return;
    }
    strncpy(store->active, id, ID_LEN - 1);
    store->active[ID_LEN - 1] = '\0';
    snprintf(out, TEXT_LEN, "OK SELECT id=%s pos=%d", id, store->pos);
}

void cmd_drift(char tokens[][TOKEN_LEN], int count, Store *store, char *out) {
    if (!store->ready) {
        strcpy(out, "ERR NO_INIT");
        return;
    }
    if (count != 4) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    int speed = 0;
    int angle = 0;
    int ticks = 0;
    if (!parse_int(tokens[1], &speed) || !parse_int(tokens[2], &angle) ||
        !parse_int(tokens[3], &ticks)) {
        strcpy(out, "ERR ARG");
        return;
    }
    if (!in_range(speed, 1, 300) || !in_range(angle, 1, 90) || !in_range(ticks, 1, 20)) {
        strcpy(out, "ERR ARG");
        return;
    }
    if (store->active[0] == '\0') {
        strcpy(out, "ERR NO_CAR");
        return;
    }
    Car *car = find_car(store, store->active);
    if (car == NULL) {
        strcpy(out, "ERR NO_CAR");
        return;
    }
    int move = ((speed + 10) * ticks) / 20;
    if (move < ticks) {
        move = ticks;
    }
    if (store->pos + move > store->track) {
        strcpy(out, "ERR TRACK_END");
        return;
    }
    if (store->event_count >= MAX_EVENTS) {
        strcpy(out, "ERR LIMIT");
        return;
    }
    record_drift(store, car);
    int start_score = store->score;
    store->pos += move;
    store->seq += 1;
    int event_seq = store->seq;
    for (int tick = 0; tick < ticks; ++tick) {
        int base = (speed * (angle + 10) * (car->grip + store->grip)) / 500;
        if (store->tire >= 80) {
            base = (base * 3) / 4;
        }
        store->combo += 1;
        if (store->combo > 10) {
            store->combo = 10;
        }
        store->score += base + store->combo * 10;
        int wear = (speed + angle) / 60;
        if (wear < 1) {
            wear = 1;
        }
        store->tire += wear;
        if (store->tire > 100) {
            store->tire = 100;
        }
    }
    if (store->pos == store->track) {
        store->score += 500 + store->combo * 25;
    }
    int gain = store->score - start_score;
    Event *event = &store->events[store->event_count];
    event->seq = event_seq;
    strncpy(event->car, car->id, ID_LEN - 1);
    event->car[ID_LEN - 1] = '\0';
    event->speed = speed;
    event->angle = angle;
    event->ticks = ticks;
    event->gain = gain;
    event->end = store->pos;
    store->event_count += 1;
    if (gain > car->best) {
        car->best = gain;
    }
    car->runs += 1;
    snprintf(out, TEXT_LEN, "OK DRIFT seq=%d car=%s gain=%d pos=%d score=%d combo=%d tire=%d",
             event_seq, car->id, gain, store->pos, store->score, store->combo, store->tire);
}
