#include "app.hpp"

#include <string>
#include <vector>

using namespace std;

const char *ERR_ARGS = "ERR ARGS";
const char *ERR_CMD = "ERR CMD";
const char *ERR_NUM = "ERR NUM";
const char *ERR_ID = "ERR ID";
const char *ERR_RANGE = "ERR RANGE";
const char *ERR_TIRE = "ERR TIRE";
const char *ERR_STATE = "ERR STATE";
const char *ERR_DUP = "ERR DUP";
const char *ERR_FULL = "ERR FULL";
const char *ERR_NOENT = "ERR NOENT";
const char *ERR_RETIRED = "ERR RETIRED";
const char *ERR_FINISHED = "ERR FINISHED";
const char *ERR_EMPTY = "ERR EMPTY";
const char *ERR_SURFACE = "ERR SURFACE";
const char *ERR_WEATHER = "ERR WEATHER";

static const vector<string> SURFACES = {"tarmac", "gravel", "snow"};
static const vector<string> WEATHERS = {"dry", "wet", "storm"};
static const vector<string> TIRES = {"soft", "medium", "hard"};

static const int GRIP_BASE[] = {95, 78, 65};
static const int GRIP_WEATHER[] = {0, 8, 18};
static const int GRIP_TIRE[] = {6, 0, -5};
static const int SURF_PCT[] = {100, 92, 80};
static const int WX_PCT[] = {100, 90, 78};
static const int TIRE_PCT[] = {104, 100, 96};
static const int SURF_HAZARD[] = {8, 18, 25};
static const int WX_HAZARD[] = {0, 5, 12};

int grip_for(const Store &store, int tire) {
    int value = GRIP_BASE[store.surface] - GRIP_WEATHER[store.weather] + GRIP_TIRE[tire];
    return clamp(value, 20, 100);
}

int hazard_rate(const Store &store) {
    return SURF_HAZARD[store.surface] + WX_HAZARD[store.weather];
}

int lcg_next(int seed) {
    long long value = static_cast<long long>(seed) * 16807 + 11;
    return static_cast<int>(value % 2147483647LL);
}

int segment_seed(const Store &store, const string &vid, int number) {
    long long value = seed_hash(vid) + store.stage_seed();
    value = (value + static_cast<long long>(number) * 7919) % 2147483647LL;
    return static_cast<int>(value);
}

int base_speed(int power, int mass) {
    int value = (power * 100) / mass;
    if (value < 1) {
        return 1;
    }
    return value;
}

vector<string> do_init(Store &store, const vector<string> &tokens, bool &changed) {
    changed = false;
    if (!parse_count(tokens, 4, 4)) {
        return {ERR_ARGS};
    }
    int surface = lookup(SURFACES, tokens[1]);
    if (surface < 0) {
        return {ERR_SURFACE};
    }
    int weather = lookup(WEATHERS, tokens[2]);
    if (weather < 0) {
        return {ERR_WEATHER};
    }
    int length = 0;
    if (!parse_integer(tokens[3], length)) {
        return {ERR_NUM};
    }
    if (!in_range(length, 100, 100000)) {
        return {ERR_RANGE};
    }
    store.reset();
    store.initialized = true;
    store.surface = surface;
    store.weather = weather;
    store.length = length;
    changed = true;
    string line = "OK INIT " + SURFACES[surface] + " " + WEATHERS[weather] + " " + to_string(length);
    return {line};
}

vector<string> do_add(Store &store, const vector<string> &tokens, bool &changed) {
    changed = false;
    if (!parse_count(tokens, 6, 6)) {
        return {ERR_ARGS};
    }
    if (!store.initialized) {
        return {ERR_STATE};
    }
    if (!parse_word(tokens[1], VID_MAX) || !parse_word(tokens[2], VEH_NAME_MAX)) {
        return {ERR_ID};
    }
    int power = 0;
    int mass = 0;
    if (!parse_integer(tokens[3], power) || !parse_integer(tokens[4], mass)) {
        return {ERR_NUM};
    }
    int tire = lookup(TIRES, tokens[5]);
    if (tire < 0) {
        return {ERR_TIRE};
    }
    if (!in_range(power, 50, 900) || !in_range(mass, 500, 2500)) {
        return {ERR_RANGE};
    }
    if (store.find(tokens[1]) >= 0) {
        return {ERR_DUP};
    }
    Vehicle vehicle;
    vehicle.vid = tokens[1];
    vehicle.name = tokens[2];
    vehicle.power = power;
    vehicle.mass = mass;
    vehicle.tire = tire;
    vehicle.status = READY;
    if (!store.add(vehicle)) {
        return {ERR_FULL};
    }
    changed = true;
    return {"OK ADD " + tokens[1]};
}

vector<string> do_del(Store &store, const vector<string> &tokens, bool &changed) {
    changed = false;
    if (!parse_count(tokens, 2, 2)) {
        return {ERR_ARGS};
    }
    if (!store.remove(tokens[1])) {
        return {ERR_NOENT};
    }
    changed = true;
    return {"OK DEL " + tokens[1]};
}

vector<string> do_run(Store &store, const vector<string> &tokens, bool &changed) {
    changed = false;
    if (!parse_count(tokens, 4, 4)) {
        return {ERR_ARGS};
    }
    int throttle = 0;
    int segments = 0;
    if (!parse_integer(tokens[2], throttle) || !parse_integer(tokens[3], segments)) {
        return {ERR_NUM};
    }
    if (!store.initialized) {
        return {ERR_STATE};
    }
    int index = store.find(tokens[1]);
    if (index < 0) {
        return {ERR_NOENT};
    }
    if (!in_range(throttle, 0, 100) || !in_range(segments, 1, 20)) {
        return {ERR_RANGE};
    }
    Vehicle &vehicle = store.vehicles[static_cast<size_t>(index)];
    if (vehicle.status == RETIRED) {
        return {ERR_RETIRED};
    }
    if (vehicle.status == FINISHED) {
        return {ERR_FINISHED};
    }
    int remaining = store.segments_cap() - vehicle.done;
    if (remaining <= 0) {
        return {ERR_FINISHED};
    }
    if (segments > remaining) {
        return {ERR_RANGE};
    }
    int grip = grip_for(store, vehicle.tire);
    int hazard = hazard_rate(store);
    int v_base = base_speed(vehicle.power, vehicle.mass);
    int eff = throttle < grip ? throttle : grip;
    int wheelspin = throttle > grip ? throttle - grip : 0;
    int before_ms = vehicle.total_ms;
    int ran = 0;
    while (ran < segments) {
        int number = vehicle.done + ran + 1;
        int s0 = segment_seed(store, vehicle.vid, number);
        int r0 = lcg_next(s0);
        int vary = 100 - (r0 % 11);
        long long num = static_cast<long long>(v_base) * SURF_PCT[store.surface] * WX_PCT[store.weather];
        num = num * TIRE_PCT[vehicle.tire] * eff * vary;
        int speed = static_cast<int>(num / 10000000000LL);
        if (speed < 1) {
            speed = 1;
        }
        int dt = 100000 / speed;
        int dmg = wheelspin / 8;
        int r1 = lcg_next(r0);
        if (r1 % 100 < hazard) {
            int r2 = lcg_next(r1);
            dt += 200 + (r2 % 1301);
            int r3 = lcg_next(r2);
            dmg += 5 + (r3 % 15);
        }
        vehicle.total_ms += dt;
        vehicle.damage += dmg;
        ran += 1;
        if (vehicle.damage >= 100) {
            vehicle.damage = 100;
            vehicle.status = RETIRED;
            break;
        }
    }
    vehicle.done += ran;
    if (vehicle.status == READY) {
        vehicle.status = RACING;
    }
    changed = true;
    vector<string> lines;
    lines.push_back("OK RUN " + vehicle.vid + " " + to_string(ran) + " " +
                    to_string(vehicle.total_ms - before_ms) + " " +
                    to_string(vehicle.damage) + " " + to_string(vehicle.total_ms));
    if (vehicle.status == RETIRED) {
        lines.push_back("RETIRE " + vehicle.vid + " " + to_string(vehicle.total_ms));
    } else if (vehicle.done >= store.segments_cap()) {
        vehicle.status = FINISHED;
        lines.push_back("FINISH " + vehicle.vid + " " + to_string(vehicle.total_ms));
    }
    return lines;
}
