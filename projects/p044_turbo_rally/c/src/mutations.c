#include "app.h"

static const char *SURFACES[] = {"tarmac", "gravel", "snow"};
static const char *WEATHERS[] = {"dry", "wet", "storm"};
static const char *TIRES[] = {"soft", "medium", "hard"};

static const int GRIP_BASE[] = {95, 78, 65};
static const int GRIP_WEATHER[] = {0, 8, 18};
static const int GRIP_TIRE[] = {6, 0, -5};
static const int SURF_PCT[] = {100, 92, 80};
static const int WX_PCT[] = {100, 90, 78};
static const int TIRE_PCT[] = {104, 100, 96};
static const int SURF_HAZARD[] = {8, 18, 25};
static const int WX_HAZARD[] = {0, 5, 12};

int grip_for(const Store *store, int tire) {
    int value = GRIP_BASE[store->surface] - GRIP_WEATHER[store->weather] + GRIP_TIRE[tire];
    return clamp_int(value, 20, 100);
}

int hazard_rate(const Store *store) {
    return SURF_HAZARD[store->surface] + WX_HAZARD[store->weather];
}

int lcg_next(int seed) {
    long long value = (long long)seed * 16807 + 11;
    return (int)(value % 2147483647LL);
}

int segment_seed(const Store *store, const char *vid, int number) {
    long long value = seed_hash(vid) + store_stage_seed(store);
    value = (value + (long long)number * 7919) % 2147483647LL;
    return (int)value;
}

int base_speed(int power, int mass) {
    int value = (power * 100) / mass;
    if (value < 1) {
        return 1;
    }
    return value;
}

int do_init(Store *store, const Tokens *tokens, Out *out) {
    int surface = 0;
    int weather = 0;
    int length = 0;
    char buf[OUT_WIDTH];
    out_reset(out);
    if (!parse_count(tokens, 4, 4)) {
        out_line(out, ERR_ARGS);
        return 0;
    }
    surface = lookup(SURFACES, 3, tokens->word[1]);
    if (surface < 0) {
        out_line(out, ERR_SURFACE);
        return 0;
    }
    weather = lookup(WEATHERS, 3, tokens->word[2]);
    if (weather < 0) {
        out_line(out, ERR_WEATHER);
        return 0;
    }
    if (!parse_integer(tokens->word[3], &length)) {
        out_line(out, ERR_NUM);
        return 0;
    }
    if (!in_range(length, 100, 100000)) {
        out_line(out, ERR_RANGE);
        return 0;
    }
    store_reset(store);
    store->initialized = 1;
    store->surface = surface;
    store->weather = weather;
    store->length = length;
    snprintf(buf, sizeof(buf), "OK INIT %s %s %d", SURFACES[surface], WEATHERS[weather], length);
    out_line(out, buf);
    return 1;
}

int do_add(Store *store, const Tokens *tokens, Out *out) {
    int power = 0;
    int mass = 0;
    int tire = 0;
    Vehicle vehicle;
    char buf[OUT_WIDTH];
    out_reset(out);
    if (!parse_count(tokens, 6, 6)) {
        out_line(out, ERR_ARGS);
        return 0;
    }
    if (!store->initialized) {
        out_line(out, ERR_STATE);
        return 0;
    }
    if (!parse_word(tokens->word[1], MAX_ID) || !parse_word(tokens->word[2], MAX_NAME)) {
        out_line(out, ERR_ID);
        return 0;
    }
    if (!parse_integer(tokens->word[3], &power) || !parse_integer(tokens->word[4], &mass)) {
        out_line(out, ERR_NUM);
        return 0;
    }
    tire = lookup(TIRES, 3, tokens->word[5]);
    if (tire < 0) {
        out_line(out, ERR_TIRE);
        return 0;
    }
    if (!in_range(power, 50, 900) || !in_range(mass, 500, 2500)) {
        out_line(out, ERR_RANGE);
        return 0;
    }
    if (store_find(store, tokens->word[1]) >= 0) {
        out_line(out, ERR_DUP);
        return 0;
    }
    memset(&vehicle, 0, sizeof(vehicle));
    copy_word(vehicle.vid, sizeof(vehicle.vid), tokens->word[1]);
    copy_word(vehicle.name, sizeof(vehicle.name), tokens->word[2]);
    vehicle.power = power;
    vehicle.mass = mass;
    vehicle.tire = tire;
    vehicle.status = READY;
    if (!store_add(store, &vehicle)) {
        out_line(out, ERR_FULL);
        return 0;
    }
    snprintf(buf, sizeof(buf), "OK ADD %s", tokens->word[1]);
    out_line(out, buf);
    return 1;
}

int do_del(Store *store, const Tokens *tokens, Out *out) {
    char buf[OUT_WIDTH];
    out_reset(out);
    if (!parse_count(tokens, 2, 2)) {
        out_line(out, ERR_ARGS);
        return 0;
    }
    if (!store_remove(store, tokens->word[1])) {
        out_line(out, ERR_NOENT);
        return 0;
    }
    snprintf(buf, sizeof(buf), "OK DEL %s", tokens->word[1]);
    out_line(out, buf);
    return 1;
}

int do_run(Store *store, const Tokens *tokens, Out *out) {
    int throttle = 0;
    int segments = 0;
    int index = 0;
    int remaining = 0;
    int grip = 0;
    int hazard = 0;
    int v_base = 0;
    int eff = 0;
    int wheelspin = 0;
    int before_ms = 0;
    int ran = 0;
    int cap = 0;
    Vehicle *vehicle = NULL;
    char buf[OUT_WIDTH];
    out_reset(out);
    if (!parse_count(tokens, 4, 4)) {
        out_line(out, ERR_ARGS);
        return 0;
    }
    if (!parse_integer(tokens->word[2], &throttle) || !parse_integer(tokens->word[3], &segments)) {
        out_line(out, ERR_NUM);
        return 0;
    }
    if (!store->initialized) {
        out_line(out, ERR_STATE);
        return 0;
    }
    index = store_find(store, tokens->word[1]);
    if (index < 0) {
        out_line(out, ERR_NOENT);
        return 0;
    }
    if (!in_range(throttle, 0, 100) || !in_range(segments, 1, 20)) {
        out_line(out, ERR_RANGE);
        return 0;
    }
    vehicle = &store->vehicles[index];
    if (vehicle->status == RETIRED) {
        out_line(out, ERR_RETIRED);
        return 0;
    }
    if (vehicle->status == FINISHED) {
        out_line(out, ERR_FINISHED);
        return 0;
    }
    remaining = store_segments_cap(store) - vehicle->done;
    if (remaining <= 0) {
        out_line(out, ERR_FINISHED);
        return 0;
    }
    if (segments > remaining) {
        out_line(out, ERR_RANGE);
        return 0;
    }
    grip = grip_for(store, vehicle->tire);
    hazard = hazard_rate(store);
    v_base = base_speed(vehicle->power, vehicle->mass);
    eff = throttle < grip ? throttle : grip;
    wheelspin = throttle > grip ? throttle - grip : 0;
    before_ms = vehicle->total_ms;
    ran = 0;
    while (ran < segments) {
        int number = vehicle->done + ran + 1;
        int s0 = segment_seed(store, vehicle->vid, number);
        int r0 = lcg_next(s0);
        int vary = 100 - (r0 % 11);
        long long num = (long long)v_base * SURF_PCT[store->surface] * WX_PCT[store->weather];
        int speed = 0;
        int dt = 0;
        int dmg = 0;
        int r1 = 0;
        num = num * TIRE_PCT[vehicle->tire] * eff * vary;
        speed = (int)(num / 10000000000LL);
        if (speed < 1) {
            speed = 1;
        }
        dt = 100000 / speed;
        dmg = wheelspin / 8;
        r1 = lcg_next(r0);
        if (r1 % 100 < hazard) {
            int r2 = lcg_next(r1);
            int r3 = 0;
            dt += 200 + (r2 % 1301);
            r3 = lcg_next(r2);
            dmg += 5 + (r3 % 15);
        }
        vehicle->total_ms += dt;
        vehicle->damage += dmg;
        ran += 1;
        if (vehicle->damage >= 100) {
            vehicle->damage = 100;
            vehicle->status = RETIRED;
            break;
        }
    }
    vehicle->done += ran;
    if (vehicle->status == READY) {
        vehicle->status = RACING;
    }
    snprintf(buf, sizeof(buf), "OK RUN %s %d %d %d %d", vehicle->vid, ran,
             vehicle->total_ms - before_ms, vehicle->damage, vehicle->total_ms);
    out_line(out, buf);
    if (vehicle->status == RETIRED) {
        snprintf(buf, sizeof(buf), "RETIRE %s %d", vehicle->vid, vehicle->total_ms);
        out_line(out, buf);
    } else {
        cap = store_segments_cap(store);
        if (vehicle->done >= cap) {
            vehicle->status = FINISHED;
            snprintf(buf, sizeof(buf), "FINISH %s %d", vehicle->vid, vehicle->total_ms);
            out_line(out, buf);
        }
    }
    return 1;
}
