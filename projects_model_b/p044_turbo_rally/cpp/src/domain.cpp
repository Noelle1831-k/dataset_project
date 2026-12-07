#include "common.hpp"
using namespace std;
using namespace engine;

static const vector<string> CLASSES = {"buggy", "truck", "rally"};
static const map<string, int> WEATHER_CODES = {
    {"dry", 0}, {"wet", 1}, {"mud", 2}, {"snow", 3}
};
static const i64 WEATHER_PENALTY[] = {0, 3500, 7000, 11000};
static const map<string, i64> CLASS_PENALTY = {
    {"rally", 0}, {"buggy", 1000}, {"truck", 2500}
};

string engine::normalize_class(const string &text) {
    string value = lower_copy(text);
    if (find(CLASSES.begin(), CLASSES.end(), value) == CLASSES.end()) {
        throw LexError("BAD_CLASS");
    }
    return value;
}

string engine::normalize_weather(const string &text) {
    string value = lower_copy(text);
    if (WEATHER_CODES.count(value) == 0) {
        throw LexError("BAD_WEATHER");
    }
    return value;
}

bool engine::is_class(const string &text) {
    return find(CLASSES.begin(), CLASSES.end(), text) != CLASSES.end();
}

bool engine::is_weather(const string &text) {
    return WEATHER_CODES.count(text) != 0;
}

static i64 ascii_sum(const string &text) {
    i64 total = 0;
    for (char ch : text) {
        total += static_cast<unsigned char>(ch);
    }
    return total;
}

Attempt engine::simulate(const Vehicle &car, int stage, const string &weather, i64 surface) {
    int code = WEATHER_CODES.at(weather);
    i64 wear = surface * 8 + code * 5 + car.mass / 10;
    Attempt row;
    row.id = car.id;
    row.stage = stage;
    row.weather = weather;
    row.wear = wear;
    if (wear > car.durability) {
        row.time_ms = 0;
        row.status = "dnf";
        return row;
    }
    i64 jitter = (ascii_sum(car.id) * 37 + stage * 97 + surface * 53) % 900;
    row.time_ms = 54000 + surface * 2600 + (100 - car.grip) * 150
        + (100 - car.power) * 110 + car.mass * 80
        + WEATHER_PENALTY[code] + CLASS_PENALTY.at(car.klass) + jitter;
    row.status = "finished";
    return row;
}
