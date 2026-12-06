#include "app.hpp"

Car::Car()
    : id(), speed(0), boost(0), nos(0), lane(0), pos(0),
      status("RUNNING"), traffic_hits(0), ticks(0) {}

Race::Race() : length(0), tick(0), order(), cars() {}

Snapshot::Snapshot() : active(false), length(0), tick(0), order(), cars() {}

World::World() : has_race(false), race(), undo() {}

Race &requireRace(World &world) {
    if (!world.has_race) {
        throw DashError("ERR NO_RACE");
    }
    return world.race;
}

Car *lookupCar(Race &race, const std::string &id) {
    std::map<std::string, Car>::iterator it = race.cars.find(id);
    if (it == race.cars.end()) {
        return nullptr;
    }
    return &it->second;
}

Car *findCar(Race &race, const std::string &id) {
    Car *car = lookupCar(race, id);
    if (car == nullptr) {
        throw DashError("ERR NO_CAR");
    }
    return car;
}

std::vector<Car *> allCars(Race &race) {
    std::vector<Car *> result;
    for (std::size_t i = 0; i < race.order.size(); i += 1) {
        Car *car = lookupCar(race, race.order[i]);
        if (car != nullptr) {
            result.push_back(car);
        }
    }
    return result;
}

std::vector<Car *> laneCars(Race &race, int lane) {
    std::vector<Car *> picked;
    std::vector<Car *> cars = allCars(race);
    for (std::size_t i = 0; i < cars.size(); i += 1) {
        Car *car = cars[i];
        if (car->lane == lane && car->status == "RUNNING") {
            picked.push_back(car);
        }
    }
    return picked;
}

void addCar(Race &race, const Car &car) {
    race.cars[car.id] = car;
    race.order.push_back(car.id);
}
