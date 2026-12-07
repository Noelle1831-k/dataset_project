#include "common.h"

const char *dom_car_name(CarKind car) {
    switch (car) {
        case CAR_VIPER: return "VIPER";
        case CAR_PHANTOM: return "PHANTOM";
        case CAR_COMET: return "COMET";
        case CAR_TITAN: return "TITAN";
    }
    return "NONE";
}

const char *dom_status_name(RacerStatus status) {
    switch (status) {
        case RS_READY: return "READY";
        case RS_RACED: return "RACED";
        case RS_PENALTY: return "PENALTY";
        case RS_BANNED: return "BANNED";
    }
    return "READY";
}

const char *dom_metric_name(MetricKind metric) {
    switch (metric) {
        case MET_NET: return "net";
        case MET_BEST: return "best";
        case MET_RUNS: return "runs";
    }
    return "net";
}

bool dom_car_from_text(const char *text, CarKind *out) {
    if (strcmp(text, "VIPER") == 0) { *out = CAR_VIPER; return true; }
    if (strcmp(text, "PHANTOM") == 0) { *out = CAR_PHANTOM; return true; }
    if (strcmp(text, "COMET") == 0) { *out = CAR_COMET; return true; }
    if (strcmp(text, "TITAN") == 0) { *out = CAR_TITAN; return true; }
    return false;
}

bool dom_status_from_text(const char *text, RacerStatus *out) {
    if (strcmp(text, "READY") == 0) { *out = RS_READY; return true; }
    if (strcmp(text, "RACED") == 0) { *out = RS_RACED; return true; }
    if (strcmp(text, "PENALTY") == 0) { *out = RS_PENALTY; return true; }
    if (strcmp(text, "BANNED") == 0) { *out = RS_BANNED; return true; }
    return false;
}

bool dom_weather_from_text(const char *text, WeatherKind *out) {
    if (strcmp(text, "DRY") == 0) { *out = WEATHER_DRY; return true; }
    if (strcmp(text, "WET") == 0) { *out = WEATHER_WET; return true; }
    return false;
}

bool dom_metric_from_text(const char *text, MetricKind *out) {
    if (strcmp(text, "NET") == 0) { *out = MET_NET; return true; }
    if (strcmp(text, "BEST") == 0) { *out = MET_BEST; return true; }
    if (strcmp(text, "RUNS") == 0) { *out = MET_RUNS; return true; }
    return false;
}

bool dom_make_racer(Racer *racer, const char *id, CarKind car, int pace, int grip) {
    memset(racer, 0, sizeof(*racer));
    snprintf(racer->id, sizeof(racer->id), "%s", id);
    racer->car = car;
    racer->pace = pace;
    racer->grip = grip;
    racer->status = RS_READY;
    racer->best_ms = -1;
    return dom_valid(racer);
}

bool dom_valid(const Racer *racer) {
    return racer->pace >= 0 && racer->pace <= 100
        && racer->grip >= 0 && racer->grip <= 100
        && racer->status >= RS_READY && racer->status <= RS_BANNED
        && racer->score >= 0 && racer->penalty >= 0 && racer->runs >= 0;
}

int64_t dom_net(const Racer *racer) {
    return racer->score - racer->penalty;
}

int64_t dom_lap_ms(const Racer *racer, int traffic, WeatherKind weather) {
    int64_t factor = 0;
    int64_t value;
    if (racer->car == CAR_PHANTOM) factor = 40;
    if (racer->car == CAR_COMET) factor = -25;
    if (racer->car == CAR_TITAN) factor = 60;
    value = 2000 + traffic * 12 + (100 - racer->pace) * 18;
    value += (100 - racer->grip) * 10 + factor;
    if (weather == WEATHER_WET) {
        value += 180 + (100 - racer->grip) * 7 + traffic * 3;
    }
    return value;
}

int64_t dom_race_time(const Racer *racer, int laps, int traffic, WeatherKind weather) {
    return dom_lap_ms(racer, traffic, weather) * laps;
}

int64_t dom_award_points(int64_t total_ms) {
    int64_t points = 1200 - total_ms / 8;
    return points < 0 ? 0 : points;
}
