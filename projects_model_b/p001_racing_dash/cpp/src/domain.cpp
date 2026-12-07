#include "common.hpp"

using namespace std;
using namespace engine;

Car engine::dom_make_car(const string &car_id, const string &name,
                         i64 power, i64 grip)
{
    Car car;
    car.car_id = car_id;
    car.name = name;
    car.power = power;
    car.grip = grip;
    return car;
}

i64 engine::dom_tick_gain(const Car &car, i64 tick)
{
    i64 traffic = ((tick * 13 + car.lane * 7 +
                    static_cast<i64>(car.name.size()) * 3) % 31) * 2;
    i64 fatigue = car.energy >= 40 ? 0 : (40 - car.energy) * 3;
    i64 base = car.power * 6 + car.grip * 3 + (5 - car.lane) * 10 + 35;
    return max<i64>(1, base - traffic - fatigue);
}

i64 engine::dom_energy_cost(const Car &car)
{
    return 1 + (car.power * 2 + car.grip) / 100;
}

bool engine::dom_apply_tick(Car &car, i64 tick, i64 race_laps)
{
    if (car.status != CarStatus::Active) {
        return false;
    }
    car.energy = max<i64>(0, car.energy - dom_energy_cost(car));
    car.dist += dom_tick_gain(car, tick);
    i64 finish_line = race_laps * TRACK_LEN;
    if (car.dist >= finish_line) {
        car.dist = finish_line;
        car.status = CarStatus::Finished;
        car.finish_tick = tick;
        return true;
    }
    return false;
}

string engine::dom_attack_ready(const Car &attacker, const Car &target)
{
    if (attacker.status != CarStatus::Active ||
        target.status != CarStatus::Active) {
        return "BAD_TARGET";
    }
    i64 gap = target.dist - attacker.dist;
    if (gap <= 0) {
        return "BAD_TARGET";
    }
    if (gap > 800) {
        return "TOO_FAR";
    }
    if (attacker.energy < 15) {
        return "LOW_ENERGY";
    }
    return "";
}

string engine::dom_status_name(CarStatus status)
{
    if (status == CarStatus::Finished) {
        return "FINISHED";
    }
    if (status == CarStatus::Retired) {
        return "RETIRED";
    }
    return "ACTIVE";
}
