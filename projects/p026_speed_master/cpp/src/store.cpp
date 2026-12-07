#include "app.hpp"

namespace sm {

Car *Store::findCar(const std::string &cid) {
    for (std::size_t i = 0; i < cars.size(); i += 1) {
        if (cars[i].cid == cid) {
            return &cars[i];
        }
    }
    return NULL;
}

Track *Store::findTrack(const std::string &tid) {
    for (std::size_t i = 0; i < tracks.size(); i += 1) {
        if (tracks[i].tid == tid) {
            return &tracks[i];
        }
    }
    return NULL;
}

int Store::carIndex(const std::string &cid) const {
    for (std::size_t i = 0; i < cars.size(); i += 1) {
        if (cars[i].cid == cid) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

std::string Store::addCar(const Car &car) {
    if (static_cast<int>(cars.size()) >= MAX_CARS) {
        return "ERR CAP";
    }
    if (findCar(car.cid) != NULL) {
        return "ERR DUP_ID";
    }
    cars.push_back(car);
    return "";
}

std::string Store::addTrack(const Track &track) {
    if (static_cast<int>(tracks.size()) >= MAX_TRACKS) {
        return "ERR CAP";
    }
    if (findTrack(track.tid) != NULL) {
        return "ERR DUP_ID";
    }
    tracks.push_back(track);
    return "";
}

std::string Store::addLap(const Lap &lap) {
    if (static_cast<int>(laps.size()) >= MAX_LAPS) {
        return "ERR CAP";
    }
    seq += 1;
    Lap stored = lap;
    stored.seq = seq;
    laps.push_back(stored);
    return "";
}

bool Store::dropCar(const std::string &cid) {
    int idx = carIndex(cid);
    if (idx < 0) {
        return false;
    }
    cars.erase(cars.begin() + idx);
    return true;
}

bool Store::dropTrack(const std::string &tid) {
    for (std::size_t i = 0; i < tracks.size(); i += 1) {
        if (tracks[i].tid == tid) {
            tracks.erase(tracks.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

bool Store::popLap(Lap &out) {
    if (laps.empty()) {
        return false;
    }
    out = laps.back();
    laps.pop_back();
    return true;
}

std::vector<Lap> Store::lapsForVehicle(const std::string &cid) const {
    std::vector<Lap> picked;
    for (std::size_t i = 0; i < laps.size(); i += 1) {
        if (laps[i].cid == cid) {
            picked.push_back(laps[i]);
        }
    }
    return picked;
}

}  // namespace sm
