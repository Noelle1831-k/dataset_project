#include "app.h"

static void copy_id(char *dst, const char *src) {
    snprintf(dst, ID_CAP, "%s", src);
}

int car_build(char tok[MAXARGS][MAXTOK], int n, Car *out, const char **err) {
    if (n != 6) {
        *err = "ARG";
        return 0;
    }
    ll speed = 0;
    ll accel = 0;
    ll handling = 0;
    ll mass = 0;
    if (!int_parse(tok[1], &speed) || !int_parse(tok[2], &accel) ||
        !int_parse(tok[3], &handling) || !int_parse(tok[4], &mass)) {
        *err = "ARG";
        return 0;
    }
    if (speed < 0 || speed > 400 || accel < 0 || accel > 100 ||
        handling < 0 || handling > 100 || mass < 100 || mass > 2000) {
        *err = "RANGE";
        return 0;
    }
    memset(out, 0, sizeof(Car));
    copy_id(out->cid, tok[0]);
    out->speed = (int)speed;
    out->accel = (int)accel;
    out->handling = (int)handling;
    out->mass = (int)mass;
    copy_id(out->owner, tok[5]);
    out->used = 1;
    return 1;
}

int track_build(char tok[MAXARGS][MAXTOK], int n, Track *out, const char **err) {
    if (n != 4) {
        *err = "ARG";
        return 0;
    }
    ll length = 0;
    ll grip = 0;
    ll corners = 0;
    if (!int_parse(tok[1], &length) || !int_parse(tok[2], &grip) ||
        !int_parse(tok[3], &corners)) {
        *err = "ARG";
        return 0;
    }
    if (length < 1 || length > 100000 || grip < 0 || grip > 100 ||
        corners < 0 || corners > 200) {
        *err = "RANGE";
        return 0;
    }
    memset(out, 0, sizeof(Track));
    copy_id(out->tid, tok[0]);
    out->length = (int)length;
    out->grip = (int)grip;
    out->corners = (int)corners;
    out->used = 1;
    return 1;
}

int race_build(Store *store, char tok[MAXARGS][MAXTOK], int n,
               Race *out, const char **err) {
    if (n < 4) {
        *err = "ARG";
        return 0;
    }
    ll count = 0;
    if (!int_parse(tok[2], &count)) {
        *err = "ARG";
        return 0;
    }
    if (count < 1 || count > MAX_FIELD) {
        *err = "RANGE";
        return 0;
    }
    if ((ll)(n - 3) != count) {
        *err = "ARG";
        return 0;
    }
    if (track_find(store, tok[1]) == NULL) {
        *err = "NOENT";
        return 0;
    }
    int i = 3;
    while (i < n) {
        int j = 3;
        while (j < i) {
            if (strcmp(tok[i], tok[j]) == 0) {
                *err = "DUP";
                return 0;
            }
            j += 1;
        }
        if (car_find(store, tok[i]) == NULL) {
            *err = "NOENT";
            return 0;
        }
        i += 1;
    }
    memset(out, 0, sizeof(Race));
    copy_id(out->rid, tok[0]);
    copy_id(out->track, tok[1]);
    out->tick = 0;
    out->n = (int)count;
    out->used = 1;
    i = 0;
    while (i < out->n) {
        copy_id(out->cars[i].cid, tok[i + 3]);
        out->cars[i].progress = 0;
        out->cars[i].damage = 0;
        out->cars[i].finished = 0;
        i += 1;
    }
    return 1;
}

ll effective_speed(const Car *car, const Track *track, int damage) {
    ll eff = car->speed + car->accel * 3 + car->handling / 4;
    eff -= track->corners * (100 - car->handling) / 20;
    eff -= damage * 4;
    if (eff < 0) {
        eff = 0;
    }
    eff += eff * track->grip / 20000;
    if (eff < 0) {
        eff = 0;
    }
    return eff;
}

int damage_gain(const Car *car, const Track *track, ll eff) {
    int raw = track->corners * (300 - car->handling) / 400 - 1;
    int gain = raw > 0 ? raw : 0;
    if (eff > 320) {
        gain += 2;
    }
    return gain;
}

RaceCar *advance_race(Store *store, Race *race, int steps) {
    int s = 0;
    while (s < steps) {
        race->tick += 1;
        int i = 0;
        while (i < race->n) {
            RaceCar *rc = &race->cars[i];
            i += 1;
            if (rc->finished) {
                continue;
            }
            Car *car = car_find(store, rc->cid);
            Track *track = track_find(store, race->track);
            ll eff = effective_speed(car, track, rc->damage);
            rc->progress += eff;
            if (rc->progress >= track->length) {
                rc->progress = track->length;
                rc->finished = 1;
            }
            rc->damage += damage_gain(car, track, eff);
            if (rc->damage > 100) {
                rc->damage = 100;
            }
        }
        s += 1;
    }
    return leader_ptr(race);
}

RaceCar *leader_ptr(Race *race) {
    RaceCar *best = NULL;
    int i = 0;
    while (i < race->n) {
        RaceCar *rc = &race->cars[i];
        if (best == NULL) {
            best = rc;
        } else if (rc->progress > best->progress) {
            best = rc;
        } else if (rc->progress == best->progress && strcmp(rc->cid, best->cid) < 0) {
            best = rc;
        }
        i += 1;
    }
    return best;
}
