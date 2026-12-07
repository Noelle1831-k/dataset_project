#include "common.hpp"

using namespace std;
using namespace engine;

string engine::carName(Car car) {
    switch (car) {
        case Car::Viper: return "VIPER";
        case Car::Phantom: return "PHANTOM";
        case Car::Comet: return "COMET";
        case Car::Titan: return "TITAN";
    }
    return "NONE";
}

string engine::statusName(RacerStatus status) {
    switch (status) {
        case RacerStatus::Ready: return "READY";
        case RacerStatus::Raced: return "RACED";
        case RacerStatus::Penalty: return "PENALTY";
        case RacerStatus::Banned: return "BANNED";
    }
    return "READY";
}

string engine::metricName(Metric metric) {
    switch (metric) {
        case Metric::Net: return "net";
        case Metric::Best: return "best";
        case Metric::Runs: return "runs";
    }
    return "net";
}

bool engine::carFromName(const string &name, Car &car) {
    if (name == "VIPER") { car = Car::Viper; return true; }
    if (name == "PHANTOM") { car = Car::Phantom; return true; }
    if (name == "COMET") { car = Car::Comet; return true; }
    if (name == "TITAN") { car = Car::Titan; return true; }
    return false;
}

bool engine::statusFromName(const string &name, RacerStatus &status) {
    if (name == "READY") { status = RacerStatus::Ready; return true; }
    if (name == "RACED") { status = RacerStatus::Raced; return true; }
    if (name == "PENALTY") { status = RacerStatus::Penalty; return true; }
    if (name == "BANNED") { status = RacerStatus::Banned; return true; }
    return false;
}

bool engine::weatherFromName(const string &name, Weather &weather) {
    if (name == "DRY") { weather = Weather::Dry; return true; }
    if (name == "WET") { weather = Weather::Wet; return true; }
    return false;
}

bool engine::metricFromName(const string &name, Metric &metric) {
    if (name == "NET") { metric = Metric::Net; return true; }
    if (name == "BEST") { metric = Metric::Best; return true; }
    if (name == "RUNS") { metric = Metric::Runs; return true; }
    return false;
}

Racer engine::makeRacer(const string &id, Car car, int pace, int grip) {
    Racer racer;
    racer.id = id;
    racer.car = car;
    racer.pace = pace;
    racer.grip = grip;
    if (!validRacer(racer)) throw OperationError("BAD_ENTITY");
    return racer;
}

bool engine::validRacer(const Racer &racer) {
    return racer.pace >= 0 && racer.pace <= 100 && racer.grip >= 0 && racer.grip <= 100
        && racer.score >= 0 && racer.penalty >= 0 && racer.runs >= 0;
}

i64 engine::netOf(const Racer &racer) {
    return racer.score - racer.penalty;
}

i64 engine::lapMillis(const Racer &racer, int traffic, Weather weather) {
    i64 factor = 0;
    if (racer.car == Car::Phantom) factor = 40;
    if (racer.car == Car::Comet) factor = -25;
    if (racer.car == Car::Titan) factor = 60;
    i64 value = 2000 + traffic * 12 + (100 - racer.pace) * 18;
    value += (100 - racer.grip) * 10 + factor;
    if (weather == Weather::Wet) {
        value += 180 + (100 - racer.grip) * 7 + traffic * 3;
    }
    return value;
}

i64 engine::raceTime(const Racer &racer, int laps, int traffic, Weather weather) {
    return lapMillis(racer, traffic, weather) * laps;
}

i64 engine::awardPoints(i64 totalMs) {
    return max<i64>(0, 1200 - totalMs / 8);
}
