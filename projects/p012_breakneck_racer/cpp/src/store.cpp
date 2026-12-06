#include "app.hpp"

Store::Store() : capacity(64), initialized(false) {
}

void Store::reset(int cap) {
    capacity = cap;
    initialized = true;
    cars.clear();
    tracks.clear();
    races.clear();
}

bool car_put(Store &store, const Car &car) {
    if (store.cars.find(car.cid) == store.cars.end() &&
        static_cast<int>(store.cars.size()) >= store.capacity) {
        return false;
    }
    store.cars[car.cid] = car;
    return true;
}

bool track_put(Store &store, const Track &track) {
    if (store.tracks.find(track.tid) == store.tracks.end() &&
        static_cast<int>(store.tracks.size()) >= store.capacity) {
        return false;
    }
    store.tracks[track.tid] = track;
    return true;
}

bool race_put(Store &store, const Race &race) {
    if (store.races.find(race.rid) == store.races.end() &&
        static_cast<int>(store.races.size()) >= store.capacity) {
        return false;
    }
    store.races[race.rid] = race;
    return true;
}

std::vector<Car> cars_sorted(const Store &store) {
    std::vector<Car> out;
    for (std::map<std::string, Car>::const_iterator it = store.cars.begin();
         it != store.cars.end(); ++it) {
        out.push_back(it->second);
    }
    return out;
}

std::vector<Track> tracks_sorted(const Store &store) {
    std::vector<Track> out;
    for (std::map<std::string, Track>::const_iterator it = store.tracks.begin();
         it != store.tracks.end(); ++it) {
        out.push_back(it->second);
    }
    return out;
}
