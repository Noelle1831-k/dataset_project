#include "common.hpp"

namespace engine {

using namespace std;

string assess(const Car &car) {
    if (car.damage >= DAMAGE_LIMIT) {
        return "retired";
    }
    if (car.damage >= 70) {
        return "critical";
    }
    if (car.speed >= 360) {
        return "overspeed";
    }
    if (car.grip <= 20) {
        return "unstable";
    }
    return "clear";
}

OperationEngine::OperationEngine(Repository &repository, JournalLog &journal)
    : repo_(repository), journal_(journal) {}

vector<string> OperationEngine::register_car(const map<string, string> &args) {
    require_keys(args, {"car", "speed", "accel", "grip"});
    Car car = build_car(args);
    if (repo_.find(car.car_id) != nullptr) {
        throw Fault("DUP");
    }
    repo_.add(car);
    journal_.record("REGISTER", car.car_id, nullptr, 0);
    return {"OK REGISTER car=" + car.car_id};
}

vector<string> OperationEngine::tune(const map<string, string> &args) {
    require_keys(args, {"car"}, {"speed", "grip", "repair"});
    Car &car = repo_.get(args.at("car"));
    if (args.count("speed") == 0 && args.count("grip") == 0 && args.count("repair") == 0) {
        throw Fault("ARG");
    }
    Car old = car;
    int dspeed = args.count("speed") != 0
        ? static_cast<int>(int_in(args.at("speed"), -40, 40)) : 0;
    int dgrip = args.count("grip") != 0
        ? static_cast<int>(int_in(args.at("grip"), -40, 40)) : 0;
    int repair = args.count("repair") != 0
        ? static_cast<int>(int_in(args.at("repair"), 0, 40)) : 0;
    int new_speed = car.speed + dspeed;
    int new_grip = car.grip + dgrip;
    if (new_speed < SPEED_MIN || new_speed > SPEED_MAX) {
        throw Fault("RANGE");
    }
    if (new_grip < GRIP_MIN || new_grip > GRIP_MAX) {
        throw Fault("RANGE");
    }
    if (dspeed == 0 && dgrip == 0 && repair == 0) {
        throw Fault("NOOP");
    }
    car.speed = new_speed;
    car.grip = new_grip;
    car.damage = max(0, car.damage - repair);
    car.tune += 1;
    journal_.record("TUNE", car.car_id, &old, repo_.result_count());
    return {"OK TUNE car=" + car.car_id + " speed=" + to_string(car.speed)
        + " grip=" + to_string(car.grip) + " damage=" + to_string(car.damage)
        + " tune=" + to_string(car.tune) + " alert=" + assess(car)};
}

vector<string> OperationEngine::race(const map<string, string> &args) {
    require_keys(args, {"car", "track", "mode"});
    Car &car = repo_.get(args.at("car"));
    int new_damage = 0;
    RaceResult result = build_result(car, args.at("track"), args.at("mode"), new_damage);
    if (repo_.result_count() >= MAX_RESULTS) {
        throw Fault("LIMIT");
    }
    Car old = car;
    apply_result(car, result, new_damage);
    size_t before = repo_.result_count();
    repo_.append_result(result);
    journal_.record("RACE", car.car_id, &old, before);
    return {"OK RACE car=" + car.car_id + " track=" + result.track
        + " mode=" + result.mode + " points=" + to_string(result.points)
        + " ticks=" + to_string(result.ticks) + " damage=" + to_string(result.damage)
        + " total=" + to_string(car.points) + " status=" + result.status
        + " alert=" + assess(car)};
}

} // namespace engine
