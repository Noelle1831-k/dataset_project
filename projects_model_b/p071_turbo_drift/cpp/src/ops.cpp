#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

RegisterResult OperationEngine::register_car(const map<string, string> &fields) {
    require_keys(fields, {"car", "name", "power", "grip", "weight"});
    Car car = build_car(fields);
    if (registry_.has(car.car_id)) throw Fault(Status::Duplicate);
    journal_.capture();
    if (!registry_.add(car)) throw Fault(Status::BadArg);
    return RegisterResult{car.car_id, car.name};
}

TuneResult OperationEngine::tune(const map<string, string> &fields) {
    require_keys(fields, {"car", "power", "grip"});
    string car_id = decode_text(fields.at("car"));
    i64 power_delta = decode_int(fields.at("power"));
    i64 grip_delta = decode_int(fields.at("grip"));
    if (power_delta < -40 || power_delta > 40 || grip_delta < -40 || grip_delta > 40) {
        throw Fault(Status::BadArg);
    }
    Car *car = registry_.get(car_id);
    if (car == nullptr) throw Fault(Status::NotFound);
    journal_.capture();
    apply_tune(*car, power_delta, grip_delta);
    return TuneResult{car_id, car->power, car->grip};
}

RunResult OperationEngine::run(const map<string, string> &fields) {
    require_keys(fields, {"car", "angle", "combo", "speed"});
    string car_id = decode_text(fields.at("car"));
    i64 angle = decode_int(fields.at("angle"));
    i64 combo = decode_int(fields.at("combo"));
    i64 speed = decode_int(fields.at("speed"));
    if (angle < 0 || angle > 90 || combo < 0 || combo > 10 || speed < 0 || speed > 200) {
        throw Fault(Status::BadArg);
    }
    Car *car = registry_.get(car_id);
    if (car == nullptr) throw Fault(Status::NotFound);
    journal_.capture();
    i64 score = drift_score(car->power, car->grip, car->weight, angle, combo, speed);
    record_run(*car, score);
    registry_.note_run();
    return RunResult{car_id, score, car->best, car->runs};
}
