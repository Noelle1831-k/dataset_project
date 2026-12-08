#include "common.hpp"
using namespace std;
using namespace engine;

Car engine::clone_car(const Car &car) {
    Car copy = car;
    return copy;
}

i64 engine::clamp_value(i64 value, i64 low, i64 high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

i64 engine::drift_score(i64 power, i64 grip, i64 weight, i64 angle, i64 combo, i64 speed) {
    i64 progress = power * 40 + grip * 35 + speed * 25;
    i64 style = angle * 60 + combo * 300 + (MAX_WEIGHT - weight) * 10;
    return (progress + style) / 10;
}

static i64 range_field(const map<string, string> &fields, const string &key, i64 low, i64 high) {
    i64 value = decode_int(fields.at(key));
    if (value < low || value > high) throw Fault(Status::BadArg);
    return value;
}

Car engine::build_car(const map<string, string> &fields) {
    Car car;
    car.car_id = decode_text(fields.at("car"));
    car.name = decode_text(fields.at("name"));
    car.power = range_field(fields, "power", 0, 100);
    car.grip = range_field(fields, "grip", 0, 100);
    car.weight = range_field(fields, "weight", 50, 100);
    return car;
}

void engine::apply_tune(Car &car, i64 power_delta, i64 grip_delta) {
    car.power = clamp_value(car.power + power_delta, 0, 100);
    car.grip = clamp_value(car.grip + grip_delta, 0, 100);
    car.tunes += 1;
}

void engine::record_run(Car &car, i64 score) {
    car.runs += 1;
    car.total += score;
    if (score > car.best) car.best = score;
    if (score >= ALERT_SCORE) car.alert = true;
}
