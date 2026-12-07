#include "app.hpp"

#include <algorithm>

void initStore(Store &store) {
    store.ready = false;
    store.track = 0;
    store.grip = 0;
    store.pos = 0;
    store.score = 0;
    store.combo = 0;
    store.tire = 0;
    store.seq = 0;
    store.active.clear();
    store.cars.clear();
    store.events.clear();
    store.history.clear();
}

void resetStore(Store &store, int track, int grip) {
    store.ready = true;
    store.track = track;
    store.grip = grip;
    store.pos = 0;
    store.score = 0;
    store.combo = 0;
    store.tire = 0;
    store.seq = 0;
    store.active.clear();
    store.cars.clear();
    store.events.clear();
    store.history.clear();
}

Car *findCar(Store &store, const std::string &id) {
    for (std::size_t i = 0; i < store.cars.size(); ++i) {
        if (store.cars[i].id == id) {
            return &store.cars[i];
        }
    }
    return nullptr;
}

const Car *findCar(const Store &store, const std::string &id) {
    for (std::size_t i = 0; i < store.cars.size(); ++i) {
        if (store.cars[i].id == id) {
            return &store.cars[i];
        }
    }
    return nullptr;
}

std::vector<Car> orderedCars(const Store &store) {
    std::vector<Car> result = store.cars;
    std::sort(result.begin(), result.end(), [](const Car &left, const Car &right) {
        return left.id < right.id;
    });
    return result;
}

bool addCar(Store &store, const std::string &id, int power, int grip, bool &created) {
    Car *car = findCar(store, id);
    created = false;
    if (car == nullptr) {
        if (store.cars.size() >= 128) {
            return false;
        }
        Car fresh;
        fresh.id = id;
        fresh.power = power;
        fresh.grip = grip;
        fresh.best = 0;
        fresh.runs = 0;
        store.cars.push_back(fresh);
        created = true;
        return true;
    }
    car->power = power;
    car->grip = grip;
    return true;
}

int removeCar(Store &store, const std::string &id) {
    for (std::size_t i = 0; i < store.cars.size(); ++i) {
        if (store.cars[i].id != id) {
            continue;
        }
        if (store.active == id) {
            return -1;
        }
        store.cars.erase(store.cars.begin() + static_cast<long>(i));
        return 1;
    }
    return 0;
}

Snapshot makeSnapshot(const Store &store, const Car &car) {
    Snapshot snapshot;
    snapshot.pos = store.pos;
    snapshot.score = store.score;
    snapshot.combo = store.combo;
    snapshot.tire = store.tire;
    snapshot.seq = store.seq;
    snapshot.eventCount = static_cast<int>(store.events.size());
    snapshot.carId = car.id;
    snapshot.best = car.best;
    snapshot.runs = car.runs;
    return snapshot;
}

void pushSnapshot(Store &store, const Snapshot &snapshot) {
    if (store.history.size() >= 4096) {
        store.history.erase(store.history.begin());
    }
    store.history.push_back(snapshot);
}

void restoreSnapshot(Store &store, const Snapshot &snapshot) {
    store.pos = snapshot.pos;
    store.score = snapshot.score;
    store.combo = snapshot.combo;
    store.tire = snapshot.tire;
    store.seq = snapshot.seq;
    if (static_cast<int>(store.events.size()) > snapshot.eventCount) {
        store.events.resize(static_cast<std::size_t>(snapshot.eventCount));
    }
    Car *car = findCar(store, snapshot.carId);
    if (car != nullptr) {
        car->best = snapshot.best;
        car->runs = snapshot.runs;
    }
}
