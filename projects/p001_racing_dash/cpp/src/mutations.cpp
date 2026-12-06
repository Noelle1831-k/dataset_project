#include "app.hpp"

bool validId(const std::string &token) {
    if (token.empty() || token.size() > 24) {
        return false;
    }
    for (std::size_t i = 0; i < token.size(); i += 1) {
        unsigned char ch = static_cast<unsigned char>(token[i]);
        bool ok = std::isalnum(ch) != 0 || ch == '_' || ch == '-';
        if (!ok) {
            return false;
        }
    }
    return true;
}

std::string cmdInit(World &world, const std::vector<std::string> &args) {
    needArgs(args, 1);
    int length = parseRanged(args[0], 1, 100000);
    world.undo.clear();
    pushUndo(world, "INIT");
    world.race = Race();
    world.race.length = length;
    world.has_race = true;
    return "OK INIT " + std::to_string(length);
}

std::string cmdAddCar(World &world, const std::vector<std::string> &args) {
    needArgs(args, 5);
    Race &race = requireRace(world);
    const std::string carId = args[0];
    if (!validId(carId)) {
        throw DashError("ERR SYNTAX");
    }
    if (lookupCar(race, carId) != nullptr) {
        throw DashError("ERR DUP_ID");
    }
    int speed = parseRanged(args[1], 1, 999);
    int boost = parseRanged(args[2], 0, 999);
    int nos = parseRanged(args[3], 0, 999);
    int lane = parseRanged(args[4], 0, 2);
    pushUndo(world, "ADD_CAR");
    Car car;
    car.id = carId;
    car.speed = speed;
    car.boost = boost;
    car.nos = nos;
    car.lane = lane;
    addCar(race, car);
    return "OK ADD_CAR " + carId;
}

std::string cmdStep(World &world, const std::vector<std::string> &args) {
    needArgs(args, 1);
    int count = parseRanged(args[0], 1, 1000);
    Race &race = requireRace(world);
    pushUndo(world, "STEP");
    int moved = 0;
    int tick = 0;
    while (tick < count) {
        tick += 1;
        race.tick += 1;
        std::vector<Car *> cars = allCars(race);
        for (std::size_t i = 0; i < cars.size(); i += 1) {
            Car *car = cars[i];
            if (car->status != "RUNNING") {
                continue;
            }
            int delta = car->speed;
            if (car->nos > 0) {
                delta += car->boost;
                car->nos -= 1;
            }
            int before = car->pos;
            car->pos += delta;
            if (car->pos >= race.length) {
                car->pos = race.length;
                car->status = "FINISHED";
            }
            car->ticks += 1;
            moved += car->pos - before;
        }
    }
    return "OK STEP " + std::to_string(count) + " " + std::to_string(moved);
}

std::string cmdTraffic(World &world, const std::vector<std::string> &args) {
    needArgs(args, 2);
    int lane = parseRanged(args[0], 0, 2);
    int density = parseRanged(args[1], 1, 9);
    Race &race = requireRace(world);
    pushUndo(world, "TRAFFIC");
    int crashed = 0;
    std::vector<Car *> cars = laneCars(race, lane);
    for (std::size_t i = 0; i < cars.size(); i += 1) {
        Car *car = cars[i];
        if (density >= 2) {
            car->status = "CRASHED";
            car->traffic_hits += density;
            crashed += 1;
        } else {
            car->traffic_hits += 1;
        }
    }
    return "OK TRAFFIC " + std::to_string(lane) + " " + std::to_string(crashed);
}

std::string cmdBoost(World &world, const std::vector<std::string> &args) {
    needArgs(args, 2);
    Race &race = requireRace(world);
    const std::string carId = args[0];
    if (!validId(carId)) {
        throw DashError("ERR SYNTAX");
    }
    int amount = parseRanged(args[1], 1, 999);
    Car *car = findCar(race, carId);
    pushUndo(world, "BOOST");
    int raised = car->nos + amount;
    if (raised > 9999) {
        raised = 9999;
    }
    car->nos = raised;
    return "OK BOOST " + carId + " " + std::to_string(car->nos);
}
