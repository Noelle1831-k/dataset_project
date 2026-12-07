#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine()
    : race_(), registry_(), journal_()
{
}

string OperationEngine::init_race(const string &track, i64 laps)
{
    race_ = Race{};
    race_.initialized = true;
    race_.track = track;
    race_.laps = laps;
    registry_.reset();
    journal_.clear();
    return "OK INIT track=" + track + " laps=" + to_string(laps);
}

string OperationEngine::register_car(const string &car_id, const string &name,
                                     i64 power, i64 grip)
{
    if (!race_.initialized) {
        return "ERR NOT_INIT";
    }
    if (registry_.contains(car_id)) {
        return "ERR DUPLICATE_CAR";
    }
    if (registry_.count() >= static_cast<size_t>(MAX_CARS)) {
        return "ERR GRID_FULL";
    }
    Car car = dom_make_car(car_id, name, power, grip);
    journal_.record(race_, registry_);
    registry_.add(car);
    return "OK REGISTER car=" + car_id;
}

string OperationEngine::grid(const string &car_id, i64 lane)
{
    if (!race_.initialized) {
        return "ERR NOT_INIT";
    }
    Car *car = registry_.find(car_id);
    if (car == nullptr) {
        return "ERR NOT_REGISTERED";
    }
    if (car->gridded) {
        return "ERR ALREADY_GRIDDED";
    }
    journal_.record(race_, registry_);
    car->gridded = true;
    car->lane = lane;
    return "OK GRID car=" + car_id + " lane=" + to_string(lane);
}

string OperationEngine::step(i64 ticks)
{
    if (!race_.initialized) {
        return "ERR NOT_INIT";
    }
    if (registry_.count() == 0) {
        return "ERR NO_CARS";
    }
    if (registry_.gridded_count() != registry_.count()) {
        return "ERR NOT_READY";
    }
    if (registry_.finished_count() == registry_.count()) {
        return "ERR RACE_OVER";
    }
    journal_.record(race_, registry_);
    for (i64 elapsed = 0; elapsed < ticks; ++elapsed) {
        ++race_.tick;
        for (Car *car : registry_.all_cars()) {
            if (dom_apply_tick(*car, race_.tick, race_.laps)) {
                ++race_.finish_count;
                car->finish_seq = race_.finish_count;
            }
        }
    }
    return "OK STEP n=" + to_string(ticks) + " tick=" + to_string(race_.tick) +
           " finished=" + to_string(registry_.finished_count());
}

string OperationEngine::attack(const string &attacker_id,
                               const string &target_id)
{
    if (!race_.initialized) {
        return "ERR NOT_INIT";
    }
    Car *attacker = registry_.find(attacker_id);
    Car *target = registry_.find(target_id);
    if (attacker == nullptr || target == nullptr) {
        return "ERR NOT_REGISTERED";
    }
    if (attacker_id == target_id || !attacker->gridded) {
        return "ERR BAD_TARGET";
    }
    string failure = dom_attack_ready(*attacker, *target);
    if (!failure.empty()) {
        return "ERR " + failure;
    }
    i64 gap = target->dist - attacker->dist;
    journal_.record(race_, registry_);
    attacker->energy -= 15;
    attacker->dist += 250;
    target->dist = max<i64>(0, target->dist - 150);
    i64 line = race_.laps * TRACK_LEN;
    if (attacker->dist >= line && attacker->status == CarStatus::Active) {
        attacker->dist = line;
        attacker->status = CarStatus::Finished;
        attacker->finish_tick = race_.tick;
        ++race_.finish_count;
        attacker->finish_seq = race_.finish_count;
    }
    return "OK ATTACK car=" + attacker_id + " target=" + target_id +
           " gap=" + to_string(gap) + " energy=" + to_string(attacker->energy);
}

string OperationEngine::undo(i64 steps)
{
    if (!journal_.undo(steps, race_, registry_)) {
        return "ERR EMPTY_HISTORY";
    }
    return "OK UNDO n=" + to_string(steps) + " tick=" + to_string(race_.tick) +
           " cars=" + to_string(registry_.count());
}

const Race &OperationEngine::race() const
{
    return race_;
}

Registry &OperationEngine::registry()
{
    return registry_;
}

size_t OperationEngine::history_size() const
{
    return journal_.size();
}
