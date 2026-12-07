#include "common.hpp"

namespace engine {

using namespace std;

bool is_retired(const Car &car) {
    return car.damage >= DAMAGE_LIMIT;
}

Car build_car(const map<string, string> &args) {
    Car car;
    car.car_id = token_in(args.at("car"), 1, 15);
    car.speed = static_cast<int>(int_in(args.at("speed"), SPEED_MIN, SPEED_MAX));
    car.accel = static_cast<int>(int_in(args.at("accel"), ACCEL_MIN, ACCEL_MAX));
    car.grip = static_cast<int>(int_in(args.at("grip"), GRIP_MIN, GRIP_MAX));
    return car;
}

i64 track_signature(const string &track) {
    i64 sig = 7;
    for (char ch : track) {
        sig = (sig * 31 + static_cast<int>(static_cast<unsigned char>(ch))) % 1000003;
    }
    return sig;
}

RaceResult build_result(const Car &car, const string &track,
                        const string &mode, int &new_damage) {
    if (is_retired(car)) {
        throw Fault("RETIRED");
    }
    int score_bp = 0;
    int tick_penalty = 0;
    int base_damage = 0;
    if (mode == "push") {
        score_bp = 11800;
        tick_penalty = 0;
        base_damage = 16;
    } else if (mode == "steady") {
        score_bp = 10000;
        tick_penalty = 120;
        base_damage = 6;
    } else if (mode == "eco") {
        score_bp = 8800;
        tick_penalty = 350;
        base_damage = 0;
    } else {
        throw Fault("ARG");
    }
    string valid_track = token_in(track, 2, 12);
    i64 sig = track_signature(valid_track);
    i64 track_bp = 9000 + (sig % 21) * 100;
    i64 raw = static_cast<i64>(car.speed) * 2 + car.accel * 3 + car.grip * 4;
    i64 points = ((raw * score_bp) / 10000 * track_bp) / 10000;
    i64 ticks = 2400 + (400 - car.speed) * 2 + (100 - car.accel) * 4
        + (100 - car.grip) * 3 + (sig % 97) * 3 + tick_penalty;
    i64 added = base_damage + sig % 17 - car.grip / 20;
    added = max<i64>(0, added);
    int total_damage = static_cast<int>(min<i64>(DAMAGE_LIMIT, car.damage + added));
    string status = total_damage >= DAMAGE_LIMIT ? "DNF" : "FINISH";
    if (status == "DNF") {
        points = 0;
    }
    RaceResult result;
    result.car_id = car.car_id;
    result.track = valid_track;
    result.mode = mode;
    result.points = static_cast<int>(points);
    result.ticks = static_cast<int>(ticks);
    result.damage = static_cast<int>(added);
    result.status = status;
    new_damage = total_damage;
    return result;
}

void apply_result(Car &car, const RaceResult &result, int new_damage) {
    car.races += 1;
    car.damage = new_damage;
    if (result.status == "DNF") {
        car.dnf += 1;
    }
    car.points += result.points;
    if (result.points > car.best) {
        car.best = result.points;
    }
}

} // namespace engine
